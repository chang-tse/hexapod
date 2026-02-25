# Mode 2：九宮格 + 有限狀態機（先對準再動作）＋大字狀態提示
import time
import pyrealsense2 as rs
import numpy as np
import cv2
from ultralytics import YOLO
from collections import deque

# ===== 你的模型與邊界 =====
MODEL_PATH = r"/home/chang-tse/joystick_arduino/best.pt"
LABEL_TARGET = "hand"
CONF_THRESHOLD = 0.75

# 視窗中心/容差（九宮格）
CENTER_X, X_TOL = 320, 140
CENTER_Y, Y_TOL = 240, 50

# 深度目標
TARGET_Z, Z_TOL = 0.40, 0.10  # 60cm ±10cm

# ===== 穩定性參數 =====
SMOOTH_WINDOW = 5            # 平滑窗口
LOST_LIMIT = 15              # 丟失幀數後 x+s
DEPTH_ROI = 9                # 深度ROI邊長(像素, 奇數)
DEPTH_MIN, DEPTH_MAX = 0.15, 2.5
Z_DELTA_MIN = 0.05           # 距離偏差小於此值不做前後(公尺)

# ===== 動作節拍 =====
TURN_DURATION = 0.6          # 轉向持續秒數，之後自動 x
MOVE_DURATION = 0.7          # 前/後持續秒數，之後自動 x
CAM_COOLDOWN  = 0.16         # 相機微調脈衝間隔
DWELL_TIME    = 0.30         # 狀態最小停留時間，避免卡卡

# ===== 搖桿按鍵 =====
EMERGENCY_KEY = 0  # × -> x
STAND_KEY     = 3  # □ -> s

# ===== 內部狀態 =====
_initialized = False
_stop_requested = False
_pipeline = None
_align = None
_model = None

# 平滑緩衝
cx_buf, cy_buf, z_buf = deque(maxlen=SMOOTH_WINDOW), deque(maxlen=SMOOTH_WINDOW), deque(maxlen=SMOOTH_WINDOW)

# FSM 狀態
state = {"name": "IDLE", "ts": 0.0, "end_ts": 0.0}

# ===== 視覺提示樣式 =====
STATE_COLORS = {
    "IDLE":        (255, 255, 255),
    "ALIGN_Y":     (0,   200, 255),
    "TURN_LEFT":   (0,   220, 0),
    "TURN_RIGHT":  (0,   220, 0),
    "FORWARD":     (255, 150, 0),
    "BACKWARD":    (255, 150, 0),
}
def put_huge_text(img, text, y=50, color=(255,255,255)):
    # 置中大字＋半透明底
    scale, thick = 1.4, 3
    (tw, th), _ = cv2.getTextSize(text, cv2.FONT_HERSHEY_SIMPLEX, scale, thick)
    H, W = img.shape[:2]
    x = (W - tw) // 2
    # 半透明底條
    pad = 12
    overlay = img.copy()
    cv2.rectangle(overlay, (x - pad, y - th - pad//2), (x + tw + pad, y + pad//2), (0,0,0), -1)
    alpha = 0.35
    cv2.addWeighted(overlay, alpha, img, 1 - alpha, 0, img)
    # 白邊文字
    cv2.putText(img, text, (x, y), cv2.FONT_HERSHEY_SIMPLEX, scale, (0,0,0), thick+3, cv2.LINE_AA)
    cv2.putText(img, text, (x, y), cv2.FONT_HERSHEY_SIMPLEX, scale, color, thick, cv2.LINE_AA)

def _send(ser, msg: bytes):
    ser.write(msg); ser.flush()
    print(f"[Mode2→Arduino] {msg.decode().strip()}")

def robust_depth(depth_frame, cx, cy):
    w, h = depth_frame.get_width(), depth_frame.get_height()
    r = DEPTH_ROI // 2
    vals = []
    for u in range(max(cx - r, 0), min(cx + r + 1, w)):
        for v in range(max(cy - r, 0), min(cy + r + 1, h)):
            d = depth_frame.get_distance(u, v)
            if DEPTH_MIN < d < DEPTH_MAX and d > 0:
                vals.append(d)
    if len(vals) < 10:
        return None
    return float(np.median(vals))

def enter_state(name, duration=0.0):
    state["name"] = name
    state["ts"] = time.time()
    state["end_ts"] = state["ts"] + duration if duration > 0 else 0.0
    print(f"[FSM] -> {name} (dur={duration:.2f}s)")

def state_elapsed(min_sec):
    return (time.time() - state["ts"]) >= min_sec

def state_timeup():
    return (state["end_ts"] > 0) and (time.time() >= state["end_ts"])

def _init_realsense():
    global _pipeline, _align
    _pipeline = rs.pipeline()
    cfg = rs.config()
    cfg.enable_stream(rs.stream.depth, 640, 480, rs.format.z16, 30)
    cfg.enable_stream(rs.stream.color, 640, 480, rs.format.bgr8, 30)
    _pipeline.start(cfg)
    _align = rs.align(rs.stream.color)
    for _ in range(8):
        _pipeline.wait_for_frames()

def _init_model():
    global _model
    _model = YOLO(MODEL_PATH)
    print("[Mode2] ✅ YOLO 模型載入完成")

def _ensure_init(ser):
    global _initialized
    if _initialized: return
    _init_model()
    _init_realsense()
    _initialized = True
    _send(ser, b"s\n")      # 初始站立
    enter_state("IDLE")

def handle(joystick, ser):
    global _initialized, _stop_requested
    if _stop_requested: return
    _ensure_init(ser)

    # ---- 手動鍵 ----
    if joystick.get_button(EMERGENCY_KEY):
        _send(ser, b"x\n"); enter_state("IDLE"); time.sleep(0.25); return
    if joystick.get_button(STAND_KEY):
        _send(ser, b"s\n"); enter_state("IDLE"); time.sleep(0.25); return

    # ---- 拿一幀 ----
    frames = _pipeline.wait_for_frames()
    aligned = _align.process(frames)
    depth_frame = aligned.get_depth_frame()
    color_frame = aligned.get_color_frame()
    if not depth_frame or not color_frame: return

    color = np.asanyarray(color_frame.get_data())
    results = _model(color, stream=True)

    # ---- YOLO hand ----
    cx = cy = None
    for r in results:
        for box in r.boxes:
            cls = int(box.cls[0]); label = _model.names[cls]
            c = float(box.conf[0])
            if label == LABEL_TARGET and c > CONF_THRESHOLD:
                x1,y1,x2,y2 = map(int, box.xyxy[0])
                cx, cy = (x1+x2)//2, (y1+y2)//2
                cv2.rectangle(color,(x1,y1),(x2,y2),(0,255,0),2)
                break
        if cx is not None: break

    # ---- 丟失手：累積計數，超限 x+s ----
    lost = getattr(handle, "lost_cnt", 0)
    if cx is None or cy is None:
        lost += 1
        handle.lost_cnt = lost
        if lost > LOST_LIMIT:
            print("[Mode2] ⚠️ 手丟失 → x+s")
            _send(ser, b"x\n"); time.sleep(0.25); _send(ser, b"s\n")
            enter_state("IDLE"); handle.lost_cnt = 0
        # 畫狀態提示
        put_huge_text(color, "NO HAND", y=60, color=(50,50,50))
        cv2.imshow("Mode2: 9-Grid FSM", color)
        if cv2.waitKey(1) & 0xFF == ord('q'): stop_mode(ser)
        return
    else:
        handle.lost_cnt = 0

    # ---- 深度 (ROI 中位數) ----
    z = robust_depth(depth_frame, cx, cy)
    if z is None:
        z = TARGET_Z  # 沒深度就先不做前後

    # ---- 平滑 ----
    cx_buf.append(cx); cy_buf.append(cy); z_buf.append(z)
    cx_s, cy_s, z_s = float(np.mean(cx_buf)), float(np.mean(cy_buf)), float(np.mean(z_buf))

    # 畫中心、追蹤點、框、狀態
    cv2.circle(color, (int(cx_s), int(cy_s)), 8, (0,0,255), -1)
    cv2.rectangle(color, (CENTER_X-X_TOL, CENTER_Y-Y_TOL), (CENTER_X+X_TOL, CENTER_Y+Y_TOL), (255,255,0), 2)

    # ---- 狀態到時自動停下 ----
    if state_timeup():
        _send(ser, b"x\n")
        enter_state("IDLE")

    # ---- 狀態最小停留時間（避免卡）----
    if state["name"] != "IDLE" and not state_elapsed(DWELL_TIME):
        put_huge_text(color, state["name"], y=60, color=STATE_COLORS.get(state["name"], (255,255,255)))
        cv2.imshow("Mode2: 9-Grid FSM", color)
        if cv2.waitKey(1) & 0xFF == ord('q'): stop_mode(ser)
        return

    # ===================== 九宮格決策 =====================
    # ===================== 九宮格判斷 + 狀態觸發 =====================
    in_center_x = abs(cx_s - CENTER_X) <= X_TOL
    in_center_y = abs(cy_s - CENTER_Y) <= Y_TOL
    in_center_z = abs(z_s - TARGET_Z) <= Z_TOL

    # 若進入中心 (XYZ 全部在容許範圍)
    if in_center_x and in_center_y and in_center_z:
        if state["name"] != "IDLE":
            print("[FSM] ✅ 已到中心 → x+s 停止動作")
            _send(ser, b"x\n")
            time.sleep(0.25)
            _send(ser, b"s\n")
            enter_state("IDLE")
        else:
            enter_state("IDLE")

    # ---- 垂直方向 (相機微調) ----
    elif not in_center_y:
        if cy_s < CENTER_Y - Y_TOL:
            if state["name"] != "ALIGN_Y_DOWN":
                _send(ser, b"M:80,0,0,0\n")   # 手太高，相機往下
                enter_state("ALIGN_Y_DOWN")
        elif cy_s > CENTER_Y + Y_TOL:
            if state["name"] != "ALIGN_Y_UP":
                _send(ser, b"M:-80,0,0,0\n")  # 手太低，相機往上
                enter_state("ALIGN_Y_UP")

    # ---- 水平方向 (轉向) ----
    elif not in_center_x:
        if cx_s < CENTER_X - X_TOL:
            if state["name"] != "TURN_LEFT":
                _send(ser, b"L\n")
                enter_state("TURN_LEFT")
        elif cx_s > CENTER_X + X_TOL:
            if state["name"] != "TURN_RIGHT":
                _send(ser, b"R\n")
                enter_state("TURN_RIGHT")

    # ---- 深度方向 (前後移動) ----
    elif not in_center_z:
        if z_s > TARGET_Z + Z_TOL:
            if state["name"] != "FORWARD":
                _send(ser, b"F\n")
                enter_state("FORWARD")
        elif z_s < TARGET_Z - Z_TOL:
            if state["name"] != "BACKWARD":
                _send(ser, b"B\n")
                enter_state("BACKWARD")

    # ---- 未滿足任何條件（安全） ----
    else:
        enter_state("IDLE")

    # ---- 畫大字狀態提示 ----
    put_huge_text(color, state["name"], y=60, color=STATE_COLORS.get(state["name"], (255,255,255)))
    cv2.putText(color, f"z={z_s:.2f}m", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (255,0,0), 2)
    cv2.imshow("Mode2: 9-Grid FSM", color)
    if cv2.waitKey(1) & 0xFF == ord('q'): stop_mode(ser)

def stop_mode(ser=None):
    global _initialized, _pipeline, _stop_requested
    if not _initialized: return
    print("[Mode2] 🧹 stop_mode")
    _stop_requested = True
    try:
        if ser: _send(ser, b"x\n"); time.sleep(0.2); _send(ser, b"s\n")
    except: pass
    try:
        _pipeline.stop()
    except: pass
    cv2.destroyAllWindows()
    _initialized = False
    _stop_requested = False
