# ESP32-C3 六键蓝牙控制器（ESP32 Six-Key BLE Controller）

基于 **ESP32-C3 Super Mini** 的六键 BLE HID 蓝牙多媒体/车控按键控制器开源仓库，包含固件源码、必需的第三方库补丁、**V6.2.2 无字版** 3D 打印外壳（`.3mf` / `.stl` / `.blend`）及接线与装配文档。

![ESP32-C3 六键蓝牙控制器成品渲染图](docs/images/controller-hero.jpg)

![ESP32-C3 六键蓝牙控制器爆炸结构图](docs/images/controller-exploded.jpg)

## 核心特性

- **即插即用 BLE HID（Consumer Control）**：基于 `NimBLE-Arduino 1.4.3` + 已打补丁的 `ESP32-BLE-Keyboard 0.3.2`，关闭 MITM 启用免密 Just Works 配对，避免 Windows / 安卓配对死循环与看门狗复位。
- **开箱兼容多平台**：可直接作为安卓 / Windows 蓝牙多媒体遥控器（播放暂停、音量增减、上下曲、静音）；也可配合 [Hubery BYD Auto](https://github.com/hubery-code/hubery-byd-auto) 在比亚迪 DiLink 车机端自定义映射车控操作。
- **V6.2.2 防晃大按键外壳**：
  - 整机尺寸：**118 × 30 × 18.8 mm**（含按键高约 21 mm，V6.2.2 上盖无 Logo 凸字，顶面贴床**免支撑**打印）。
  - **11 × 16 mm** 圆角矩形导向大键帽 + **4.15 mm** 长导向 + 可拆弹性防脱压板。
  - 已包含 **V6.2.1** 按键行程修正（扣紧公差吸收量 0.15 → 0.75 mm）与 **V6.2.2** 上盖卡扣竖筋加固。

## 仓库目录

```text
esp32-six-key-ble/
├── README.md
├── LICENSE                                         # 双协议：代码 MIT / 模型 CC BY-NC-SA 4.0
├── docs/
│   ├── wiring.md                                   # 接线表、键位映射与调试说明
│   └── images/
│       ├── controller-hero.jpg                     # 成品渲染图
│       └── controller-exploded.jpg                 # 爆炸结构图
├── firmware/
│   ├── README.md                                   # 依赖版本、库补丁与烧录说明
│   ├── esp32ble/
│   │   └── esp32ble.ino                            # Arduino 固件源码（已配置化）
│   └── patches/
│       └── ESP32_BLE_Keyboard_0.3.2_nimble143.patch  # 3 处必打底层补丁
└── enclosure/                                      # V6.2.2 无字版 3D 打印外壳
    ├── V6p2_全套打印件.3mf                          # 一键分盘切片包（推荐）
    ├── ESP32_SIX_V6p2.blend                        # Blender 可编辑源文件
    ├── stl/
    │   ├── 01_base_unchanged.stl                   # 下壳 ×1
    │   ├── 02_lid.stl                              # 上盖 ×1（V6.2.2 加强卡扣）
    │   ├── 03_retainer_unchanged.stl               # 防脱压板 ×1
    │   ├── 04_keys_1to6.stl                        # 1–6 按键整套排版
    │   └── single_keys/
    │       └── key_1.stl ... key_6.stl             # 单按键 STL（用于补打）
    └── docs/
        ├── 打印说明.md                              # V6.2 / V6.2.1 / V6.2.2 版本与打印指南
        ├── 打印参数_PETG.md                         # Bambu SuperTack / PETG 推荐参数
        └── V6_结构与装配说明.md                     # 结构尺寸、公差与装配步骤
```

## BOM 物料清单

| 物料 | 数量 | 备注 |
| --- | --- | --- |
| ESP32-C3 Super Mini 开发板 | 1 | 板载蓝灯位于 GPIO 8，Type-C 接口 |
| 6×6 轻触微动开关 | 6 | 飞线直焊（外壳模型执行器顶面基准 Z = 11.712 mm，建议打样后核对高度与键程） |
| 细硅胶飞线（28~30 AWG） | 若干 | 用于连接 GPIO、公共 GND 与开关 |
| USB Type-C 供电/数据线 | 1 | 刷机及车载/桌面供电 |
| PETG 3D 打印耗材 | 约数十克 | 推荐 PETG + 0.4 mm 喷嘴，以保证卡扣韧性 |

## 快速开始

### 1. 接线

所有按键采用内部上拉 `INPUT_PULLUP`，一端接 GPIO，另一端共接 `GND`。默认引脚映射（`GPIO 5 / 1 / 0 / 6 / 7 / 10`）与修改方法见 [docs/wiring.md](docs/wiring.md)。

### 2. 编译与烧录固件

固件依赖 **`NimBLE-Arduino 1.4.3`** 和已打补丁的 **`ESP32-BLE-Keyboard 0.3.2`**（**切勿直接安装 NimBLE 2.x 或跳过补丁**）。完整步骤与 3 处补丁原理见 [firmware/README.md](firmware/README.md)。

### 3. 外壳 3D 打印与装配

1. 直接使用切片软件打开 [enclosure/V6p2_全套打印件.3mf](enclosure/V6p2_全套打印件.3mf)（已按 3 盘摆放好：下壳+压板、免支撑上盖、需要局部树状支撑的 1–6 按键），或单独导入 `enclosure/stl/` 下的 STL（单位 mm，100% 缩放）。
2. 打印建议与版本说明见：
   - [enclosure/docs/打印说明.md](enclosure/docs/打印说明.md)
   - [enclosure/docs/打印参数_PETG.md](enclosure/docs/打印参数_PETG.md)
   - [enclosure/docs/V6_结构与装配说明.md](enclosure/docs/V6_结构与装配说明.md)

### 4. 与 Hubery BYD Auto 车机配对（可选）

1. 在比亚迪 DiLink 车机系统蓝牙设置中搜索并配对 `Hubery_BLE_6Key`（或你自定义的名称）。
2. 打开 [Hubery BYD Auto](https://github.com/hubery-code/hubery-byd-auto) 的 **按键与蓝牙** 设置页。
3. 车机会将其识别为 `Consumer Control` 外接蓝牙按键设备，逐个按下 1~6 键即可绑定自定义车控动作。

## 致谢

- [T-vK/ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard)
- [h2zero/NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)

## 开源协议

本仓库采用**双协议**发布（详见 [LICENSE](LICENSE)）：

- **固件代码与文档**（`firmware/`、`docs/`、`README.md`、`enclosure/docs/`）：[MIT License](LICENSE)
- **3D 打印外壳模型**（`enclosure/*.3mf`、`enclosure/*.blend`、`enclosure/stl/**`）：[CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)（署名-非商业性使用-相同方式共享）
