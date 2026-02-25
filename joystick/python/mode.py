import pygame
import serial
import time
import sys
import threading
import importlib



# === 基本設定 ===
PORT = '/dev/ttyACM0'
BAUD = 9600
FLUSH_INTERVAL = 5.0


# === 初始化 Serial ===
def init_serial():
    global ser
    try:
        ser = serial.Serial(PORT, BAUD, timeout=1)
        time.sleep(2)
        print(f"[✅ Serial] 已連接到 {PORT} @ {BAUD}bps")
        return True
    except Exception as e:
        print(f"[❌ Serial 連線失敗] {e}")
        return False

def safe_write(msg: bytes):
    global ser
    try:
        ser.write(msg)
        ser.flush()
    except Exception as e:
        print("[⚠️ Serial 發送錯誤，嘗試重連...]", e)
        try:
            ser.close()
        except:
            pass
        if init_serial():
            try:
                ser.write(msg)
                ser.flush()
            except:
                print("[❌ 重連後仍失敗]")
        else:
            print("[❌ Serial 重連失敗，等待 2 秒]")
            time.sleep(2)


# === 初始化搖桿 ===
pygame.init()
pygame.joystick.init()
if pygame.joystick.get_count() == 0:
    print("❌ 沒偵測到搖桿")
    sys.exit(1)

joystick = pygame.joystick.Joystick(0)
joystick.init()
print("🎮 Joystick 已啟動")


# === 初始化 Serial ===
if not init_serial():
    print("⚠️ 等待 Serial 連線...")
    while not init_serial():
        time.sleep(2)


clock = pygame.time.Clock()
mode = 1
last_mode_switch = 0


print("🎛 當前模式：1（遙控模式）")


# === 主迴圈 ===
while True:
    try:
        pygame.event.pump()

        # === 模式切換 (OPTION 鍵) ===
        if joystick.get_button(9):
            if time.time() - last_mode_switch > 0.5:

                # 離開模式時要停止子模組
                if mode == 1:
                    import camera_preview
                    camera_preview.stop_mode()

                if mode == 2:
                    import handtrack_mode
                    handtrack_mode.stop_mode()

                if mode == 3:
                    import cruise_mode
                    cruise_mode.stop_mode(ser)

                mode += 1
                if mode > 3:
                    mode = 1

                print(f"\n🎛 切換到模式 {mode}")
                safe_write(f"mode{mode}\n".encode())
                time.sleep(0.35)
                last_mode_switch = time.time()


        # === 模式分流 ===
        if mode == 1:
            import remote_mode
            remote_mode.handle(joystick, ser)

            import camera_preview
            camera_preview.handle()

        elif mode == 2:
            import handtrack_mode
            handtrack_mode.handle(joystick, ser)

        elif mode == 3:
            import cruise_mode
            cruise_mode.handle(joystick, ser)


        # === 接收 Arduino 回報 ===
        try:
            if ser.in_waiting:
                resp = ser.readline().decode(errors='ignore').strip()
                if resp:
                    print(f"[Arduino] {resp}")
        except Exception as e:
            print("[⚠️ 回應解析錯誤]", e)

        clock.tick(20)

    except KeyboardInterrupt:
        print("🛑 使用者手動中止")
        break

    except Exception as e:
        print("⚠️ 發生錯誤:", e)
        time.sleep(1)
