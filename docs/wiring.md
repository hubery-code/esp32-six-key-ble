# 接线与键位映射说明

本控制器使用 ESP32-C3 Super Mini 的内部上拉电阻（`INPUT_PULLUP`），**无需外接上拉电阻**。每个轻触开关只需接两根线：一端接对应 GPIO，另一端统一接到 `GND`。

## 1. 引脚与默认 HID 媒体键对照表

| 按钮 | GPIO | 开关另一端 | 默认 BLE 媒体键宏 | 默认功能 |
| --- | --- | --- | --- | --- |
| 按键 1 | `GPIO 5` | `GND` | `KEY_MEDIA_PLAY_PAUSE` | 播放 / 暂停 |
| 按键 2 | `GPIO 1` | `GND` | `KEY_MEDIA_VOLUME_DOWN` | 音量减小 |
| 按键 3 | `GPIO 0` | `GND` | `KEY_MEDIA_VOLUME_UP` | 音量增加 |
| 按键 4 | `GPIO 6` | `GND` | `KEY_MEDIA_PREVIOUS_TRACK` | 上一曲 |
| 按键 5 | `GPIO 7` | `GND` | `KEY_MEDIA_NEXT_TRACK` | 下一曲 |
| 按键 6 | `GPIO 10` | `GND` | `KEY_MEDIA_MUTE` | 静音 |

### 状态指示灯

| 元件 | GPIO | 电平逻辑 | 用途 |
| --- | --- | --- | --- |
| 板载蓝灯 | `GPIO 8` | 低电平点亮（`LOW` = 亮，`HIGH` = 灭） | 任意按键按下时亮灯，用于直测开关与焊接是否正常 |

> 提示：如果使用四脚轻触开关，请先用万用表确认哪两脚按下时导通、平时断开；所有开关的公共端可串联飞线后统一焊到 ESP32-C3 Super Mini 的 `GND`。

## 2. 接线与外壳装配注意事项

- V6.2.2 外壳内部空间紧凑（118 × 30 × 18.8 mm），建议使用较细的硅胶软线（如 28~30 AWG），避免飞线过硬或过粗顶住压板与微动开关。
- 飞线尽量贴底壳底部走线，不要跨在微动开关执行器与防脱压板之间。
- `GPIO 0`、`GPIO 1`、`GPIO 5`、`GPIO 6`、`GPIO 7`、`GPIO 10` 默认均为上拉输入，未按下时为 `HIGH`，按下接地后为 `LOW`。

## 3. 如何自定义按键功能与蓝牙名称

打开 [`../firmware/esp32ble/esp32ble.ino`](../firmware/esp32ble/esp32ble.ino)：

1. **修改蓝牙广播名称 / 厂商名 / 时序参数**（文件顶部）：
   ```cpp
   #define BLE_DEVICE_NAME   "Hubery_BLE_6Key"
   #define BLE_MANUFACTURER  "Hubery"
   #define LED_PIN           8
   #define KEY_HOLD_MS       150
   #define KEY_DEBOUNCE_MS   200
   ```
   > 若配合 [Hubery BYD Auto](https://github.com/hubery-code/hubery-byd-auto) 使用，蓝牙系统会将其识别为 `Consumer Control` 外设，更改设备名不影响车机端按键重映射。

2. **修改每个按键对应的 HID 按键**：
   在 `buttons[]` 数组中调整引脚与 `KEY_MEDIA_*` 宏（也可按实际装壳顺序调换引脚，无需拆焊重接）。

3. **接线验证**：
   - 未配对蓝牙时，逐个按压 6 个按键，板载蓝灯（`GPIO 8`）应一一对应亮起。
   - 蓝牙连接手机/电脑/车机后，打开 Arduino 串口监视器（波特率 `115200`，需开启 `USB CDC On Boot`），按下按键应输出对应的中文按键名并触发系统媒体响应。
