from pyrplidar import PyRPlidar
import time, math
import matplotlib.pyplot as plt
from matplotlib.patches import Circle

# =============================
# 真實方向設定 + 標籤 + 顏色
# =============================
CONFIG = {
    "front": {"angle": 0,   "range": 10, "color": "red",    "label": "F"},
    "right": {"angle": 90,  "range": 10, "color": "green",  "label": "R"},
    "back":  {"angle": 180, "range": 10, "color": "blue",   "label": "B"},
    "left":  {"angle": 270, "range": 10, "color": "orange", "label": "L"},
}

PWM_SPEED = 550
MAX_DISPLAY_DIST = 3.0      # 雷達顯示最大距離
REFRESH_INTERVAL = 0.1      # 更新間隔
NEAR_THRESHOLD = 0.4        # 距離小於這個就閃爍警告（單位：m）
PORT = "/dev/ttyUSB0"


def angle_close(a, target, tol):
    diff = abs(a - target)
    return min(diff, 360 - diff) <= tol


def main():
    lidar = PyRPlidar()
    lidar.connect(port=PORT, baudrate=115200, timeout=3)
    lidar.set_motor_pwm(PWM_SPEED)
    time.sleep(1)

    scan_factory = lidar.start_scan()
    scan_iter = scan_factory()

    # ===== 初始化視覺化 =====
    plt.ion()
    fig, ax = plt.subplots()
    ax.set_aspect("equal", "box")
    ax.set_xlim(-MAX_DISPLAY_DIST, MAX_DISPLAY_DIST)
    ax.set_ylim(-MAX_DISPLAY_DIST, MAX_DISPLAY_DIST)
    ax.set_title("四方向距離視覺化（字母 + 距離 + 雷達圈 + 近距離警告）")
    ax.set_xlabel("左右距離 (m)")
    ax.set_ylabel("前後距離 (m)")

    # 畫雷達同心圓
    for r in [0.5,1.0,1.5,2.0,2.5,3.0]:
        c = Circle((0, 0), r, fill=False, linestyle="--", alpha=0.3)
        ax.add_patch(c)
        ax.text(r, 0, f"{r}m", fontsize=8, alpha=0.5)

    # 中央黑點（機器本體）
    ax.plot(0, 0, 'ko', markersize=8)

    # 用字母表示方向 + 距離文字
    texts = {}
    for name, cfg in CONFIG.items():
        # 先放在原點，之後再更新位置
        txt = ax.text(
            0, 0,
            cfg["label"],
            fontsize=16,
            color=cfg["color"],
            ha='center', va='center',
            fontweight='bold'
        )
        texts[name] = txt

    print("開始顯示四方向距離（Ctrl+C停止）")

    frame = 0  # 用來讓近距離時閃爍

    try:
        while True:
            distances = {k: None for k in CONFIG}

            # 收集雷達資料
            for _ in range(800):
                info = next(scan_iter)
                d = info.distance / 1000.0  # m
                a = info.angle

                if d <= 0:
                    continue

                for key, cfg in CONFIG.items():
                    if angle_close(a, cfg["angle"], cfg["range"]):
                        old = distances[key]
                        if old is None or d < old:
                            distances[key] = d

            # 更新字母位置與內容
            for key, dist in distances.items():
                cfg = CONFIG[key]
                base_color = cfg["color"]

                # 沒測到就當作超出範圍
                if dist is None:
                    dist = MAX_DISPLAY_DIST
                    dist_text = f"{cfg['label']}(> {MAX_DISPLAY_DIST:.1f}m)"
                else:
                    # 顯示一位小數
                    dist_text = f"{cfg['label']}({dist:.1f}m)"

                # 計算位置
                angle_rad = math.radians(cfg["angle"])
                x = dist * math.cos(angle_rad)
                y = dist * math.sin(angle_rad)

                # 更新文字位置與內容
                texts[key].set_position((x, y))
                texts[key].set_text(dist_text)

                # 近距離警告：閃爍紅色
                if dist <= NEAR_THRESHOLD:
                    # 每一幀在原色和紅色之間切換
                    if frame % 2 == 0:
                        texts[key].set_color("red")
                    else:
                        texts[key].set_color(base_color)
                else:
                    # 距離安全 → 用原本顏色
                    texts[key].set_color(base_color)

            frame += 1

            plt.pause(0.001)
            time.sleep(REFRESH_INTERVAL)

    except KeyboardInterrupt:
        print("停止")

    finally:
        lidar.stop()
        lidar.set_motor_pwm(0)
        lidar.disconnect()
        plt.ioff()
        plt.show()
        print("LiDAR 已關閉")


if __name__ == "__main__":
    main()
