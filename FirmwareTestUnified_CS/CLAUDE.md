# FirmwareTestUnified_CS

統一測試治具的 Arduino Mega2560 韌體。
合併 FirmwareTest_CS (Main) + FirmwareTestBodyDoor_CS (BodyDoor)。
透過 Serial (115200 baud) 接收文字指令，讀取 ADC 並回傳數值。

## 設計理念

一份韌體同時支援所有指令（Main 版 + BodyDoor 版），不做條件編譯。
Flutter 端根據模式決定發送哪些指令，Arduino 只管接收和回應。
`currentMode` 全域變數僅用於 `o3` 指令分流和 `readall` 輸出範圍。

## 硬體腳位

- GPIO 47/49/51/53: CD4051 多工器控制 (S0/S1/S2/DEN)
- GPIO 29: DS18B20 溫度感測器 (Main 專用)
- GPIO 43: 流量計模擬 (Main 專用)
- ADC0~ADC9: 直接感測器 (Main: SLOT0~9 / BodyDoor: AmbientRL~Leak)
- ADC10: PRESSURECO2 (Main) / WaterPressure (BodyDoor) — 兩板接線不同
- ADC11: PRESSUREWATER (Main) / CO2Pressure (BodyDoor) — 兩板接線不同
- ADC12: WATER (Main) / SpoutUVC (BodyDoor)
- ADC13: MixUVC (BodyDoor)
- ADC14: FlowMeter2 (BodyDoor)
- ADC15: 4051 多工器 (Main: RL/UVC, BodyDoor: BodyPower)

## 通訊協議

- 格式: Flutter 發送指令字串 + `\n`，Arduino 回傳對應數值
- 心跳: `connectmain` → `connectedMain`, `connectbodydoor` → `connectedBodyDoor`
- 相容: `connect` → `connected` (舊版相容)
- 字串解析: `parseCommand()` 分離文字和數字 (例如 `o3` → commandString="o", commandNumber=3)

## 模式與 o3 衝突

`o3` 在兩版行為不同：
- Main 模式: 走 4051 CH4 讀 A15
- BodyDoor 模式: 走直接 ADC A4
- 由 `currentMode` 決定，未設定模式時預設走 BodyDoor (直接 ADC)

## 指令列表

### 心跳

| 指令 | 回傳 |
|------|------|
| connectmain | connectedMain |
| connectbodydoor | connectedBodyDoor |
| connect | connected |

### Main 模式指令

| 指令 | 讀取 | 回傳範例 |
|------|------|----------|
| s0~s9 | A0~A9 | SLOT0 (AD09): 1234 |
| water | A12 | WATER (AD12): 1234 |
| prew | A11 | PRESSUREWATER (AD11): 1234 |
| prec | A10 | PRESSURECO2 (AD10): 1234 |
| srl | A15 CH1 | Sparking (AD15): 1234 |
| crl | A15 CH2 | CoolRL (AD15): 1234 |
| arl | A15 CH3 | AmbientRL (AD15): 1234 |
| o3 | A15 CH4 | O3 (AD15): 1234 |
| u0 | A15 CH6 | SpoutUVC (AD15): 1234 |
| u1 | A15 CH8 | MixUVC (AD15): 1234 |
| u2 | A15 CH5 | MainUVC (AD15): 1234 |
| 51on/51off | - | 4051_ON / 4051_OFF |
| mcutemp | DS18B20 | MCU 溫度: 25.50 °C |
| flowon | - | 流量計開啟... |
| flowoff | - | 最終計數值: 123 pulses |
| flow[N] | - | flowMaterTimer 已設定為: 250 |
| readallmain | 全部 | Main 全通道批次讀取 |

### BodyDoor 模式指令

| 指令 | 讀取 | 回傳範例 |
|------|------|----------|
| ambientrl | A0 | AmbientRL(A0): 1234 |
| coolrl | A1 | CoolRL(A1): 1234 |
| sparklingrl | A2 | SparklingRL(A2): 1234 |
| waterpump | A3 | WaterPump(A3): 1234 |
| o3 | A4 | O3(A4): 1234 |
| mainuvc | A5 | MainUVC(A5): 1234 |
| bibtemp | A6 | BibTemp(A6): 1234 |
| flowmeter | A7 | FlowMeter(A7): 1234 |
| watertemp | A8 | WaterTemp(A8): 1234 |
| leak | A9 | Leak(A9): 1234 |
| waterpressure | A10 | WaterPressure(A10): 1234 |
| co2pressure | A11 | CO2Pressure(A11): 1234 |
| spoutuvc | A12 | SpoutUVC(A12): 1234 |
| mixuvc | A13 | MixUVC(A13): 1234 |
| flowmeter2 | A14 | FlowMeter2(A14): 1234 |
| bp24v | A15 CH5 | BodyPower_24V(A15,CH5): 1234 |
| bp12v | A15 CH7 | BodyPower_12V(A15,CH7): 1234 |
| bpup | A15 CH6 | BodyPower_UpScreen(A15,CH6): 1234 |
| bplow | A15 CH4 | BodyPower_LowScreen(A15,CH4): 1234 |
| readall | 全部 | BodyDoor 全通道批次讀取 |
| mux0~mux7 | A15 | MUX_CH5(A15): 1234 |
| muxon/muxoff | - | 4051 Enabled / Disabled |
| help | - | 印出指令列表 |

## 依賴

- TimerOne 函式庫
- OneWire 函式庫
- DallasTemperature 函式庫

## 撰寫規範

- 所有程式碼註解與修改說明使用**繁體中文**
- commit 訊息使用繁體中文描述修改內容
- 與使用者對話時全程使用**繁體中文**回應，包含技術說明與解釋，避免中途切換成英文（專有名詞、程式碼、變數名稱除外）

## 對應 Flutter 專案

`C:/flutter/Flutter_FarmwareTesterUnified/`（規劃中）
