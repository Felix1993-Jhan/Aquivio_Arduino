# FirmwareTest_CS - Arduino Mega2560 Firmware Tester

## Project Overview

This is a firmware test tool for Arduino Mega2560_R3, used to verify hardware functionality through USB serial commands. It supports ADC reading, CD4051 multiplexer control, DS18B20 temperature sensing, and flowmeter simulation.

- **Board**: Arduino Mega2560 R3
- **Baud Rate**: 115200
- **Timer Interrupt**: 1ms (TimerOne library)
- **Language**: Arduino C++ (.ino)
- **Build Tool**: Arduino CLI (arduino-cli.exe)

---

## Project Structure

```
FirmwareTest_CS/
├── FirmwareTest_CS.ino      # Main firmware source code
├── arduino-cli.exe           # Arduino CLI compiler/uploader
├── all-arduino.bat           # One-click: compile + upload + monitor
├── build-arduino.bat         # Compile only
├── upload-arduino.bat        # Upload only
├── monitor-arduino.bat       # Serial monitor only
├── check-port-arduino.bat    # Check COM port
├── putty.exe                 # PuTTY serial terminal
├── putty-serial.bat          # Launch PuTTY with serial settings
├── serial-monitor.py         # Python serial monitor (alternative)
├── serial-monitor.bat        # Launch Python serial monitor
├── install-all.bat           # Install Arduino CLI dependencies
└── .vscode/
    ├── arduino.json           # Arduino board config
    └── c_cpp_properties.json  # IntelliSense config
```

---

## Build & Upload

### Quick Start (PowerShell)

```powershell
.\all-arduino.bat
```

### Individual Steps

```powershell
.\build-arduino.bat          # Compile only
.\upload-arduino.bat         # Upload to board (COM3)
.\monitor-arduino.bat        # Open serial monitor
```

### Change COM Port

Edit `all-arduino.bat` line 10:
```bat
set COMPORT=COM3    ← Change to your actual port
```

### Arduino CLI Commands (Direct)

```powershell
.\arduino-cli.exe compile --fqbn arduino:avr:mega:cpu=atmega2560 .
.\arduino-cli.exe upload -p COM3 --fqbn arduino:avr:mega:cpu=atmega2560 .
.\arduino-cli.exe monitor -p COM3 -c baudrate=115200
```

---

## Hardware Pin Mapping

### ADC Pins

| Define             | Pin  | ADC Channel | Command  |
|--------------------|------|-------------|----------|
| SLOT00_ADC         | A0   | AD00        | s0       |
| SLOT01_ADC         | A1   | AD01        | s1       |
| SLOT02_ADC         | A2   | AD02        | s2       |
| SLOT03_ADC         | A3   | AD03        | s3       |
| SLOT04_ADC         | A4   | AD04        | s4       |
| SLOT05_ADC         | A5   | AD05        | s5       |
| SLOT06_ADC         | A6   | AD06        | s6       |
| SLOT07_ADC         | A7   | AD07        | s7       |
| SLOT08_ADC         | A8   | AD08        | s8       |
| SLOT09_ADC         | A9   | AD09        | s9       |
| PRESSURECO2_ADC    | A10  | AD10        | prec     |
| PRESSUREWATER_ADC  | A11  | AD11        | prew     |
| WATER_ADC          | A12  | AD12        | water    |
| CD4051_ADC         | A15  | AD15        | srl/crl/arl/o3/u0/u1/u2 |

### Digital Pins

| Define       | Pin  | Function            |
|--------------|------|---------------------|
| DS18B20_ONEWIRE | 29 | DS18B20 temperature sensor (OneWire) |
| FLOWMETER    | 43   | Flowmeter output (PL6) |
| CD4051S0     | 47   | CD4051 channel select S0 |
| CD4051S1     | 49   | CD4051 channel select S1 |
| CD4051S2     | 51   | CD4051 channel select S2 |
| CD4051DEN    | 53   | CD4051 enable (active LOW) |

---

## Serial Command Reference

All commands are sent via USB serial (115200 baud, newline terminated).

### Connection Test

| Command    | Response    | Description              |
|------------|-------------|--------------------------|
| `connect`  | `connected` | Connection check (no extra output) |

### ADC Reading

| Command | Function              | ADC Pin | Response Example           |
|---------|-----------------------|---------|----------------------------|
| `s0`    | Read SLOT00           | A0      | `SLOT0 (AD09): 512`       |
| `s1`    | Read SLOT01           | A1      | `SLOT1 (AD08): 340`       |
| ...     | s0 ~ s9               | A0~A9   | 10-bit ADC value (0-1023) |
| `s9`    | Read SLOT09           | A9      | `SLOT9 (AD00): 100`       |
| `water` | Read Water sensor     | A12     | `WATER (AD12): 678`       |
| `prew`  | Read Pressure Water   | A11     | `PRESSUREWATER (AD11): 455` |
| `prec`  | Read Pressure CO2     | A10     | `PRESSURECO2 (AD10): 230` |

### CD4051 Multiplexer (Read via AD15)

| Command | Function      | mode4051 | S2 S1 S0 | Response Example          |
|---------|---------------|----------|----------|---------------------------|
| `srl`   | Sparkling     | 1        | 0  0  0  | `Sparking (AD15): 512`   |
| `crl`   | CoolRL        | 2        | 0  0  1  | `CoolRL (AD15): 340`     |
| `arl`   | AmbientRL     | 3        | 0  1  0  | `AmbientRL (AD15): 200`  |
| `o3`    | O3            | 4        | 0  1  1  | `O3 (AD15): 150`         |
| `u0`    | SpoutUVC      | 6        | 1  0  1  | `SpoutUVC (AD15): 800`   |
| `u1`    | MixUVC        | 8        | 1  1  1  | `MixUVC (AD15): 600`     |
| `u2`    | MainUVC       | 5        | 1  0  0  | `MainUVC (AD15): 700`    |
| `51off` | Disable 4051  | 9        | DEN=HIGH | `4051_OFF`               |
| `51on`  | Enable 4051   | 10       | DEN=LOW  | `4051_ON`                |

### Temperature

| Command    | Description                | Response Example       |
|------------|----------------------------|------------------------|
| `mcutemp`  | Read DS18B20 temperature   | `MCU 溫度: 25.50 °C`  |

Non-blocking: uses `mcutempRequested` flag + 1000ms timer interrupt.

### Flowmeter

| Command      | Description                        | Response Example                       |
|--------------|------------------------------------|----------------------------------------|
| `flowon`     | Start flowmeter monitoring         | `流量計開啟，開始監控...`               |
| `flowoff`    | Stop monitoring, show final count  | `最終計數值: 123 pulses`               |
| `flowXXXX`   | Set flowMaterTimer (125-5000 ms)   | `flowMaterTimer 已設定為: 250`         |

- `flowon` enables periodic reporting (every 2 seconds)
- `flowoff` stops monitoring, clears counters, and resets GPIO LOW
- `flowXXXX` sets the timer period (e.g., `flow250` = 250ms, ~4Hz)

---

## Architecture

### Command Parsing Flow

```
Serial Input → readStringUntil('\n') → trim()
  ├─ "connect" → directly print "connected" (skip all other output)
  └─ other     → print header → parseCommand() → handleCommand() → print footer
```

### parseCommand(String cmd)

Separates input string into:
- `commandString` (text characters)
- `commandNumber` (numeric characters → long)

Example: `"flow250"` → commandString=`"flow"`, commandNumber=`250`

### Non-blocking Pattern

Used for `mcutemp` and `flowmeter`:

```
1. Command sets requestFlag = true, resets timer = 0
2. timer1ISR (1ms interrupt) increments timer when flag is true
3. loop() checks: if (flag && timer >= threshold) → execute action
4. Reset flag or timer after action
```

### Timer Interrupt (1ms)

```cpp
void timer1ISR(void) {
  // mcutemp: ds18b20_Time++ (when mcutempRequested)
  // flow:    flowdelay_Time++ and flow_report_Time++ (when flowRequested)
}
```

---

## Key Variables

| Variable          | Type     | Description                                  |
|-------------------|----------|----------------------------------------------|
| commandString     | String   | Parsed text part of command                  |
| commandNumber     | long     | Parsed numeric part of command               |
| mcutempRequested  | bool     | DS18B20 read request flag                    |
| ds18b20_Time      | uint16_t | DS18B20 delay counter (ms)                   |
| flowRequested     | bool     | Flowmeter monitoring active flag             |
| flowdelay_Time    | uint16_t | Flowmeter PWM cycle counter (ms)            |
| flowMaterCnt      | uint32_t | Flowmeter pulse count                        |
| flowMaterTimer    | uint32_t | Flowmeter cycle period (default: 125ms)      |
| flow_report_Time  | uint16_t | Flowmeter report interval counter (ms)       |
| mode4051          | uint16_t | CD4051 channel selection mode                |

---

## Libraries Required

| Library            | Purpose                    | Install Command                                   |
|--------------------|----------------------------|----------------------------------------------------|
| TimerOne           | 1ms timer interrupt        | `arduino-cli.exe lib install "TimerOne"`           |
| OneWire            | DS18B20 communication      | `arduino-cli.exe lib install "OneWire"`            |
| DallasTemperature  | DS18B20 temperature read   | `arduino-cli.exe lib install "DallasTemperature"`  |

---

## Development Notes

- ADC resolution: 10-bit (0-1023), voltage = ADC * 5.0 / 1023
- `commandString` is only cleared inside `parseCommand()`, not automatically after `handleCommand()`
- `connect` command bypasses all parsing/header/footer logic for clean response
- Flowmeter reads PINL register directly (PL6 = D43) for faster GPIO access
- CD4051 DEN pin is active LOW (51on → DEN=LOW, 51off → DEN=HIGH)

## 撰寫規範

- 所有程式碼註解與修改說明使用**繁體中文**
- commit 訊息使用繁體中文描述修改內容
- 與使用者對話時全程使用**繁體中文**回應，包含技術說明與解釋，避免中途切換成英文（專有名詞、程式碼、變數名稱除外）

## 對應 Flutter 專案

`C:/flutter/Flutter_FarmwareTesterV01/`
