// 必须使用 NimBLE，否则 ESP32-C3 底层无法正常发送 BLE HID 键盘信号。
// 依赖要求：
//   1. NimBLE-Arduino == 1.4.3（不要安装 2.x）
//   2. ESP32-BLE-Keyboard == 0.3.2，并应用补丁：
//      firmware/patches/ESP32_BLE_Keyboard_0.3.2_nimble143.patch
//      （说明见 firmware/README.md）
#define USE_NIMBLE
#include <BleKeyboard.h>

// ---------------- 用户可自定义配置 ----------------
#define BLE_DEVICE_NAME   "Hubery_BLE_6Key" // 蓝牙广播名称，可按需修改
#define BLE_MANUFACTURER  "Hubery"          // 蓝牙厂商名称
#define LED_PIN           8                 // ESP32-C3 Super Mini 内置蓝灯（低电平点亮）
#define KEY_HOLD_MS       150               // 按下保持时长（毫秒），避免安卓过滤短按
#define KEY_DEBOUNCE_MS   200               // 软件防抖延时（毫秒）
// --------------------------------------------------

BleKeyboard bleKeyboard((std::string)BLE_DEVICE_NAME, (std::string)BLE_MANUFACTURER, 100);

// 按键结构体：统一管理引脚、上次状态、HID 媒体键与串口调试名称
struct Button {
  const int pin;           // GPIO 引脚号
  int lastState;           // 上一次采样电平
  const uint8_t* mediaKey; // 使用指针存储按键宏（避免数组初始化报错）
  const char* name;        // 调试打印名称
};

// 默认 6 个物理按键映射（内部上拉 INPUT_PULLUP，低电平触发）
// 如需更换功能，直接替换下方 KEY_MEDIA_* 宏即可。
Button buttons[] = {
  {5,  HIGH, KEY_MEDIA_PLAY_PAUSE,     "播放/暂停 (GPIO 5)"},
  {1,  HIGH, KEY_MEDIA_VOLUME_DOWN,    "音量减小 (GPIO 1)"},
  {0,  HIGH, KEY_MEDIA_VOLUME_UP,      "音量增加 (GPIO 0)"},
  {6,  HIGH, KEY_MEDIA_PREVIOUS_TRACK, "上一曲 (GPIO 6)"},
  {7,  HIGH, KEY_MEDIA_NEXT_TRACK,     "下一曲 (GPIO 7)"},
  {10, HIGH, KEY_MEDIA_MUTE,           "静音 (GPIO 10)"}
};

const int numButtons = sizeof(buttons) / sizeof(Button);

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // 默认灭灯（低电平有效）

  // 所有按键引脚开启内部上拉，开关另一端接 GND 即可
  for (int i = 0; i < numButtons; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
  }

  bleKeyboard.begin();
}

void loop() {
  // 1. 硬件直测：任意按键按下时点亮板载蓝灯
  bool anyPressed = false;
  for (int i = 0; i < numButtons; i++) {
    if (digitalRead(buttons[i].pin) == LOW) {
      anyPressed = true;
      break;
    }
  }
  digitalWrite(LED_PIN, anyPressed ? LOW : HIGH);

  // 2. BLE 已连接时检测下降沿并发送媒体按键
  if (bleKeyboard.isConnected()) {
    for (int i = 0; i < numButtons; i++) {
      int currentState = digitalRead(buttons[i].pin);

      if (buttons[i].lastState == HIGH && currentState == LOW) {
        Serial.print("按下按键: ");
        Serial.println(buttons[i].name);

        // 按压保持后再松开，防止部分安卓系统/车机过滤过短的 HID 事件
        bleKeyboard.press(buttons[i].mediaKey);
        delay(KEY_HOLD_MS);
        bleKeyboard.releaseAll();

        delay(KEY_DEBOUNCE_MS);
      }

      buttons[i].lastState = currentState;
    }
  }

  delay(10);
}
