# 固件烧录与依赖说明

本目录包含 ESP32-C3 Super Mini 六键 BLE HID 控制器的 Arduino 固件源码及必需的第三方库补丁。

## 1. 硬件与开发环境

- **主控板**：ESP32-C3 Super Mini
- **IDE**：Arduino IDE 2.x（或 1.8.19）
- **开发板支持包**：Espressif Systems 的 `esp32` Arduino Core

## 2. 必需依赖与版本锁定

| 库名称 | 必需版本 | 来源 | 说明 |
| --- | --- | --- | --- |
| `NimBLE-Arduino` | **1.4.3**（务必锁定） | Arduino 库管理器搜索安装（h2zero） | **不要安装 2.x**，`ESP32-BLE-Keyboard 0.3.2` 与 NimBLE 2.x API 不兼容，会导致编译报错 |
| `ESP32-BLE-Keyboard` | **0.3.2** | [T-vK/ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard) | **安装后必须应用本目录补丁**（见第 3 节） |

## 3. 应用 `ESP32-BLE-Keyboard` 补丁（关键）

直接从上游下载的 `ESP32-BLE-Keyboard 0.3.2` 在 ESP32-C3 上直接编译会出现无法发键、配对弹窗死循环或看门狗复位等问题。本仓库提供了已验证的补丁文件：

- [`patches/ESP32_BLE_Keyboard_0.3.2_nimble143.patch`](patches/ESP32_BLE_Keyboard_0.3.2_nimble143.patch)

### 方式一：使用 `git apply`（推荐）

进入你的 Arduino `libraries/ESP32_BLE_Keyboard` 目录后执行（请将 `<repo>` 替换为本仓库路径）：

```bash
cd <Arduino_libraries>/ESP32_BLE_Keyboard
git apply <repo>/firmware/patches/ESP32_BLE_Keyboard_0.3.2_nimble143.patch
```

### 方式二：手动修改 3 处代码

如果你不方便使用 `git apply`，可以按以下清单直接修改库目录里的 `BleKeyboard.h` 与 `BleKeyboard.cpp`：

1. **`BleKeyboard.h`（开启 NimBLE 后端）**
   将第 2 行的注释取消：
   ```cpp
   #define USE_NIMBLE
   ```
   > 原因：只把 `#define USE_NIMBLE` 写在 `.ino` 里对单独编译的 `BleKeyboard.cpp` 不生效，ESP32-C3 必须使用 NimBLE 后端才能稳定发送 HID 按键。

2. **`BleKeyboard.cpp`（关闭 MITM，启用 Just Works 免密配对）**
   在 `#if defined(USE_NIMBLE)` 分支下，将 `BLEDevice::setSecurityAuth(true, true, true);` 改为：
   ```cpp
   BLEDevice::setSecurityAuth(true, false, true);
   BLEDevice::setSecurityIOCap(BLE_HS_IO_NO_INPUT_OUTPUT);
   ```
   > 原因：无屏幕/无键盘的按键控制器无法完成 PIN 码校验；MITM 设为 `true` 会导致 Windows 或部分安卓设备在配对时死循环。

3. **`BleKeyboard.cpp`（在 `delay_ms()` 循环内让出 CPU）**
   在 `delay_ms()` 函数的两个忙等 `while` 循环体内加上 `vTaskDelay(1);`：
   ```cpp
   if(m > e){ //overflow
       while(esp_timer_get_time() > e) { vTaskDelay(1); }
   }
   while(esp_timer_get_time() < e) { vTaskDelay(1); }
   ```
   > 原因：避免 ESP32-C3 在发送 HID 报告延时期间饿死空闲任务并触发看门狗复位。

## 4. Arduino IDE 编译与烧录设置

1. 打开 [`esp32ble/esp32ble.ino`](esp32ble/esp32ble.ino)。
2. 菜单 **工具 (Tools)** 推荐配置：
   - **开发板 (Board)**：`ESP32C3 Dev Module`
   - **USB CDC On Boot**：`Enabled`（需要通过 USB 串口监视器查看按键日志时务必开启）
   - **Flash Mode**：`DIO`（如板子启动异常可试 `QIO`）
   - **端口 (Port)**：选择连接 ESP32-C3 Super Mini 的 COM / tty 端口
3. 按需修改文件顶部的自定义宏（`BLE_DEVICE_NAME`、`BLE_MANUFACTURER`、`KEY_HOLD_MS`、`KEY_DEBOUNCE_MS`）或 `buttons[]` 键位映射。
4. 点击 **上传 (Upload)**。如遇无法自动进入下载模式，可按住板载 `BOOT` 键、点按一次 `RST` 键后再松开 `BOOT` 键重试。

## 5. 验证与排查

- **硬件自检**：上电后未连接蓝牙时，任意按下 6 个微动开关，板载蓝灯（GPIO 8）应立即点亮，松开熄灭。
- **串口日志**：打开串口监视器，波特率设为 `115200`；蓝牙配对连接后，按键应打印类似 `按下按键: 播放/暂停 (GPIO 5)`。
- **修改代码后手机/车机不生效**：在系统蓝牙设置中先“忽略/取消配对”旧设备，再重新配对。
