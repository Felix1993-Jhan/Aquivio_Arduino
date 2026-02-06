# Arduino Mega2560 開發環境

## 🚀 快速開始（3 步驟）

### 1️⃣ 檢查連接
連接 Arduino 到電腦，執行：
```bash
.\check-port-arduino.bat
```
記下 COM 埠號（如果不是 COM3，需要修改腳本）

### 2️⃣ 編譯和上傳
```bash
.\all-arduino.bat
```

### 3️⃣ 測試程式
```bash
.\putty-serial.bat
```

---

## 📁 檔案結構

```
FirmwareTest_CS/
├── FirmwareTest_CS.ino        ← 主程式
├── arduino-cli.exe            ← Arduino 工具
├── putty.exe                  ← 序列埠監控
│
├── all-arduino.bat            ⭐ 編譯+上傳（最常用）
├── putty-serial.bat           ⭐ 序列埠監控（最常用）
│
├── build-arduino.bat          → 只編譯
├── upload-arduino.bat         → 只上傳
├── monitor-arduino.bat        → CLI 監控
├── check-port-arduino.bat     → 檢查 COM 埠
│
├── README.md                  ← 本檔案
└── 使用說明.md                ← 詳細說明
```

---

## 💻 日常使用

### 修改程式後上傳
```bash
.\all-arduino.bat
```

### 開啟序列埠測試
```bash
.\putty-serial.bat
```

### 測試指令範例
在 PuTTY 中輸入：
- `LED500` → 設定 LED 閃爍週期
- `CH3` → 選擇通道 3
- `MODE1000` → 模式設定

---

## 🔧 修改 COM 埠（如果需要）

如果你的 Arduino 不是 COM3，編輯以下檔案的第 7 行：
- **all-arduino.bat**
- **upload-arduino.bat**
- **putty-serial.bat**

將 `set COMPORT=COM3` 改成你的 COM 埠。

---

## 📖 詳細說明

查看 **[使用說明.md](使用說明.md)** 獲取完整的使用指南。

---

## ✅ 就是這麼簡單！

```
修改程式 → .\all-arduino.bat → .\putty-serial.bat → 測試
```
