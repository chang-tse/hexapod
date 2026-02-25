# remote_mode.py
# Mode 1：遙控模式邏輯（供 joystick.py 呼叫）
import time

# 這裡獨立定義 SCALE，避免依賴主程式常數
SCALE = 255

# 記錄上次送出的搖桿值（只在變化時送）
_last_wt = 999
_last_ws = 999
_last_tt = 999
_last_ts = 999

def _safe_write(ser, msg: bytes):
    try:
        ser.write(msg)
        ser.flush()
    except Exception as e:
        # 在模組層只回報，不負責重連（重連由主控 joystick.py 處理）
        print("[⚠️ remote_mode Serial 發送錯誤]", e)

def handle(joystick, ser):
    """
    由 joystick.py 每輪呼叫。
    - 解析搖桿按鍵 / 方向鍵 / 兩個搖桿軸
    - 產出對 Arduino 的指令（含 M: 序列）
    """
    global _last_wt, _last_ws, _last_tt, _last_ts

    # === 按鍵指令 ===
    if joystick.get_button(2):  # △
        print("變形 (t)")
        _safe_write(ser, b"t\r\n")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass

    if joystick.get_button(3):  # □
        print("站立 (s)")
        _safe_write(ser, b"s\r\n")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass

    if joystick.get_button(0):  # ×
        print("中止 (x)")
        _safe_write(ser, b"x\r\n")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass

    if joystick.get_button(1):  # ○
        print("高度變形 (h)")
        _safe_write(ser, b"h\r\n")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass

    if joystick.get_button(4):  # L1
        print("撥開障礙物 (P)")
        _safe_write(ser, b"P\r\n")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass

    if joystick.get_button(5):  # R1
        print("R1 (k)")
        _safe_write(ser, b"k\r\n")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass

    if joystick.get_button(6):  # L2
        print("L2 (q)")
        _safe_write(ser, b"q\r\n")
        time.sleep(0.2)

    if joystick.get_button(7):  # R2
        print("R2 (w)")
        _safe_write(ser, b"w\r\n")
        time.sleep(0.2)

    # === 方向鍵（Hat）===
    hat = joystick.get_hat(0)
    if hat == (0, 1):   # ⬆️
        _safe_write(ser, b"F\r\n"); print("🚶 Forward")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass
    elif hat == (0, -1):  # ⬇️
        _safe_write(ser, b"B\r\n"); print("⬇️ Backward")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass
    elif hat == (-1, 0):  # ⬅️
        _safe_write(ser, b"L\r\n"); print("↩️ Left")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass
    elif hat == (1, 0):   # ➡️
        _safe_write(ser, b"R\r\n"); print("↪️ Right")
        time.sleep(0.2)
        try: ser.reset_output_buffer()
        except: pass

    # === 搖桿值（僅在變化時送出） ===
    walk_throttle = -joystick.get_axis(1)  # 左搖桿上下
    walk_steer    =  joystick.get_axis(0)  # 左搖桿左右
    track_throttle= -joystick.get_axis(4)  # 右搖桿上下
    track_steer   =  joystick.get_axis(3)  # 右搖桿左右

    wt_val = int(walk_throttle * SCALE)
    ws_val = int(walk_steer    * SCALE)
    tt_val = int(track_throttle* SCALE)
    ts_val = int(track_steer   * SCALE)

    if (wt_val != _last_wt) or (ws_val != _last_ws) or (tt_val != _last_tt) or (ts_val != _last_ts):
        msg = f"M:{wt_val},{ws_val},{tt_val},{ts_val}\r\n".encode("utf-8")
        _safe_write(ser, msg)
        print("送出:", msg.decode().strip())
        _last_wt, _last_ws, _last_tt, _last_ts = wt_val, ws_val, tt_val, ts_val
