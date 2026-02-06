# FirmwareTestBodyDoor_CS

BodyDoor 測試治具的 Arduino Mega2560 韌體。
透過 Serial (115200 baud) 接收文字指令，讀取 ADC 並回傳數值。

## 硬體腳位

- GPIO 47/49/51/53: CD4051 多工器控制 (S0/S1/S2/DEN)
- ADC0~ADC14: 直接感測器 (AmbientRL, CoolRL, SparklingRL, WaterPump, O3, MainUVC, BibTemp, FlowMeter, WaterTemp, Leak, WaterPressure, CO2Pressure, SpoutUVC, MixUVC, FlowMeter2)
- ADC15: BodyPower (透過 4051 切換讀取 +24V/+12V/UpScreenPWR/LowScreenPWR)

## 通訊協議

- 格式: Flutter 發送指令字串 + `\n`，Arduino 回傳 `名稱(腳位): 數值`
- 心跳: Flutter 發 `connect`，Arduino 回 `connected`
- 字串解析: `parseCommand()` 會分離文字和數字 (例如 `o3` -> commandString="o", commandNumber=3)

## 指令列表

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
| bp24v | A15 (4051 CH5) | BodyPower_24V(A15,CH5): 1234 |
| bp12v | A15 (4051 CH7) | BodyPower_12V(A15,CH7): 1234 |
| bpup | A15 (4051 CH6) | BodyPower_UpScreen(A15,CH6): 1234 |
| bplow | A15 (4051 CH4) | BodyPower_LowScreen(A15,CH4): 1234 |
| readall | 全部 | 逐行輸出所有通道 |
| mux0~mux7 | A15 手動通道 | MUX_CH5(A15): 1234 |
| muxon/muxoff | 4051 啟用/禁用 | 4051 Enabled / 4051 Disabled |
| help | - | 印出指令列表 |

## 依賴

- TimerOne 函式庫

## 撰寫規範

- 所有程式碼註解與修改說明使用**繁體中文**
- commit 訊息使用繁體中文描述修改內容
- 與使用者對話時全程使用**繁體中文**回應，包含技術說明與解釋，避免中途切換成英文（專有名詞、程式碼、變數名稱除外）

## 對應 Flutter 專案

`C:/flutter/Flutter_FarmwareTestBodyDoorV01/`
