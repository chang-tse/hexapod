# cruise_mode.py
# Mode3：巡航 + 物體辨識事件（可停止，含穩定時間 + 發送節流）

import time
import pyrealsense2 as rs
import numpy as np
import cv2
from ultralytics import YOLO

# ====== 可辨識物體 ======
TARGET_OBJECTS = {
    "box",
    "bottle",
    "hand",
    "concrete_block",
    "clay_brick",
    "pipe",
}

CONF_THRESHOLD = 0.70           # 最低信心值
LEFT_RIGHT_CUTOFF = 320         # 左右半邊分界
TRIGGER_STABLE_TIME = 1.0       # 需要連續看到同一位置至少 0.5 秒才觸發
TRIGGER_MIN_INTERVAL = 10.0      # 兩次觸發之間至少間隔 1 秒
POS_TOLERANCE = 40              # 位置誤差容許（像素）

# ====== 全域狀態 ======
_initialized = False
_pipeline = None
_model = None
_started = False
_stop_requested = False
_last_status_print = 0

# 「目前正在觀察的目標」狀態
current_label = None
current_cx = None
current_start_time = 0.0
current_triggered = False

# 全域觸發節流
last_trigger_time = 0.0


# =========================================
# ⭐ Mode2 風格停止
# =========================================
def stop_mode(ser=None):
    global _initialized, _pipeline, _stop_requested, _started
    global current_label, current_cx, current_start_time, current_triggered
    global last_trigger_time

    print("[Mode3] 🛑 stop_mode(): 正在關閉辨識與 RealSense")

    _stop_requested = True
    _started = False

    # 停止 Arduino 動作
    if ser:
        try:
            ser.write(b"x\n"); ser.flush()
            time.sleep(0.1)
            ser.write(b"s\n"); ser.flush()
        except:
            pass

    if _pipeline:
        try:
            _pipeline.stop()
        except:
            pass

    cv2.destroyAllWindows()

    # 清掉追蹤狀態
    current_label = None
    current_cx = None
    current_start_time = 0.0
    current_triggered = False
    last_trigger_time = 0.0

    _initialized = False
    print("[Mode3] 已完全停止")


# =========================================
# ⭐ 初始化
# =========================================
def init_system():
    global _initialized, _pipeline, _model, _stop_requested

    # 第二輪要重新啟動 → 解鎖
    _stop_requested = False

    if _initialized:
        return

    print("[Mode3] ⏳ 初始化 RealSense + YOLO ...")

    # RealSense
    _pipeline = rs.pipeline()
    cfg = rs.config()
    cfg.enable_stream(rs.stream.color, 640, 480, rs.format.bgr8, 30)
    _pipeline.start(cfg)
    for _ in range(6):
        _pipeline.wait_for_frames()

    # YOLO
    MODEL_PATH = r"/home/chang-tse/joystick_arduino/best.pt"
    _model = YOLO(MODEL_PATH)

    _initialized = True
    print("[Mode3] ✅ Ready")


# =========================================
# ⭐ 傳字串到 Arduino
# =========================================
def send(ser, text):
    try:
        ser.write(text.encode())
        ser.flush()
        print(f"[Mode3→Arduino] {text.strip()}")
    except:
        print("[Mode3] Serial 發送錯誤")


# =========================================
# ⭐ 主 handle()
# =========================================
def handle(joystick, ser):
    global _last_status_print, _started, _stop_requested
    global current_label, current_cx, current_start_time, current_triggered
    global last_trigger_time

    if _stop_requested:
        return

    init_system()

    now = time.time()

    # 狀態顯示
    if now - _last_status_print > 1.0:
        print("[Mode3] 巡航 + 物體辨識")
        _last_status_print = now

    # ===== 巡航按鍵 =====
    if joystick.get_button(3) and not _started:
        _started = True
        send(ser, "AUTO:START\n")

    if joystick.get_button(0) and _started:
        _started = False
        send(ser, "AUTO:STOP\n")

    # ===== 拿 RealSense 畫面 =====
    try:
        frames = _pipeline.wait_for_frames()
    except:
        return

    color_frame = frames.get_color_frame()
    if not color_frame:
        return

    img = np.asanyarray(color_frame.get_data())

    # ===== YOLO 推論 =====
    results = _model(img, stream=True)
    detected_label = None
    cx = None

    for r in results:
        for box in r.boxes:
            label = _model.names[int(box.cls[0])]
            conf = float(box.conf[0])

            # 信心值不夠 → 略過
            if conf < CONF_THRESHOLD:
                continue

            if label in TARGET_OBJECTS:
                x1, y1, x2, y2 = map(int, box.xyxy[0])
                cx = (x1 + x2) // 2
                detected_label = label

                cv2.rectangle(img, (x1, y1), (x2, y2), (0,255,0), 2)
                cv2.putText(img, f"{label} {conf:.2f}",
                            (x1, y1 - 6),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0,255,0), 2)
                break
        if detected_label:
            break

    # ===== 穩定物體判斷 + 觸發邏輯 =====
    if detected_label is not None and cx is not None:
        # 如果目前追蹤的是同一個 label 且位置差不多
        if (current_label == detected_label and
                current_cx is not None and
                abs(cx - current_cx) <= POS_TOLERANCE):
            # 已經在追蹤同一個物體
            # 檢查是否已經穩定足夠時間 && 有發送間隔
            stable_time = now - current_start_time
            interval_ok = (now - last_trigger_time) >= TRIGGER_MIN_INTERVAL

            if (not current_triggered) and stable_time >= TRIGGER_STABLE_TIME and interval_ok:
                # 這時才真正觸發一次動作
                if detected_label in ("box", "bottle"):
                    if cx < LEFT_RIGHT_CUTOFF:
                        send(ser, "P\n")   # 左推
                    else:
                        send(ser, "k\n")   # 右推
                else:
                    send(ser, f"OBJ:{detected_label}\n")

                current_triggered = True
                last_trigger_time = now
        else:
            # 進入新的目標（或位置差太多，視為新物體）
            current_label = detected_label
            current_cx = cx
            current_start_time = now
            current_triggered = False
    else:
        # 這一幀沒偵測到有效物體 → 清空狀態
        current_label = None
        current_cx = None
        current_start_time = 0.0
        current_triggered = False

    # ===== 顯示畫面 =====
    cv2.imshow("Mode3 Detect", img)
    cv2.waitKey(1)
