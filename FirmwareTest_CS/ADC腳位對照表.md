# ADC 腳位對照表

## 📊 SLOT 指令 ADC 對應

| 指令 | ADC 腳位 | Arduino 腳位 | 說明 |
|------|---------|-------------|------|
| slot00 | AD09 | A9 | SLOT 0 類比輸入 |
| slot01 | AD08 | A8 | SLOT 1 類比輸入 |
| slot02 | AD07 | A7 | SLOT 2 類比輸入 |
| slot03 | AD06 | A6 | SLOT 3 類比輸入 |
| slot04 | AD05 | A5 | SLOT 4 類比輸入 |
| slot05 | AD04 | A4 | SLOT 5 類比輸入 |
| slot06 | AD03 | A3 | SLOT 6 類比輸入 |
| slot07 | AD02 | A2 | SLOT 7 類比輸入 |
| slot08 | AD01 | A1 | SLOT 8 類比輸入 |
| slot09 | AD00 | A0 | SLOT 9 類比輸入 |

## 📊 壓力和水控制 ADC 對應

| 指令 | ADC 腳位 | Arduino 腳位 | 說明 |
|------|---------|-------------|------|
| water | AD12 | A12 | 水感測器類比輸入 |
| pressurewater | AD11 | A11 | 水壓感測器類比輸入 |
| pressureco2 | AD10 | A10 | CO2 壓力感測器類比輸入 |

---

## 🔍 ADC 讀取值說明

### ADC 規格
- **解析度**: 10-bit (0-1023)
- **參考電壓**: 5V
- **輸入範圍**: 0V ~ 5V

### 數值換算
```
ADC 值     電壓
0      →   0.00V
256    →   1.25V
512    →   2.50V
768    →   3.75V
1023   →   5.00V
```

### 電壓計算公式
```cpp
float voltage = (adcValue / 1023.0) * 5.0;
```

---

## 📝 使用範例

### 讀取 SLOT3 的 ADC 值
```
指令: slot3
輸出: SLOT3 (AD06): 512
說明: 讀取 A6 腳位，數值為 512 (約 2.5V)
```

### 讀取水壓感測器
```
指令: pressurewater
輸出: PRESSUREWATER (AD11): 768
說明: 讀取 A11 腳位，數值為 768 (約 3.75V)
```

---

## 🔧 硬體連接說明

### SLOT 感測器
- 將類比感測器連接到對應的 A0-A9 腳位
- 感測器輸出範圍應為 0-5V
- 如需要，可加入分壓電路保護

### 壓力感測器
- WATER: 連接到 A12
- PRESSUREWATER: 連接到 A11
- PRESSURECO2: 連接到 A10
- 確認感測器輸出範圍在 0-5V 之間

---

## ⚠️ 注意事項

1. **電壓範圍**: Arduino Mega2560 的 ADC 輸入電壓不可超過 5V
2. **參考電壓**: 預設使用 5V 作為參考電壓
3. **輸入阻抗**: ADC 輸入阻抗約 10kΩ
4. **採樣時間**: 每次 analogRead() 約需 100μs
5. **多工器**: Arduino 內部使用多工器切換 ADC 通道

---

## 📊 快速測試表格

| 測試項目 | 指令 | 預期範圍 | 實際值 | 備註 |
|---------|------|---------|--------|------|
| SLOT0 | `slot0` | 0-1023 | _____ | |
| SLOT1 | `slot1` | 0-1023 | _____ | |
| SLOT2 | `slot2` | 0-1023 | _____ | |
| SLOT3 | `slot3` | 0-1023 | _____ | |
| SLOT4 | `slot4` | 0-1023 | _____ | |
| SLOT5 | `slot5` | 0-1023 | _____ | |
| SLOT6 | `slot6` | 0-1023 | _____ | |
| SLOT7 | `slot7` | 0-1023 | _____ | |
| SLOT8 | `slot8` | 0-1023 | _____ | |
| SLOT9 | `slot9` | 0-1023 | _____ | |
| WATER | `water` | 0-1023 | _____ | |
| PRESSUREWATER | `pressurewater` | 0-1023 | _____ | |
| PRESSURECO2 | `pressureco2` | 0-1023 | _____ | |

---

## 🔌 Arduino Mega2560 ADC 腳位圖

```
Arduino Mega2560 ADC 腳位配置

A0  (AD00) ← slot09
A1  (AD01) ← slot08
A2  (AD02) ← slot07
A3  (AD03) ← slot06
A4  (AD04) ← slot05
A5  (AD05) ← slot04
A6  (AD06) ← slot03
A7  (AD07) ← slot02
A8  (AD08) ← slot01
A9  (AD09) ← slot00
A10 (AD10) ← pressureco2
A11 (AD11) ← pressurewater
A12 (AD12) ← water
A13 (AD13) ← (保留)
A14 (AD14) ← (保留)
A15 (AD15) ← (保留)
```

---

## 📚 相關文件

- **[指令說明.md](指令說明.md)** - 完整的指令說明
- **[FirmwareTest_CS.ino](FirmwareTest_CS.ino)** - 主程式
- **[README.md](README.md)** - 快速開始指南
