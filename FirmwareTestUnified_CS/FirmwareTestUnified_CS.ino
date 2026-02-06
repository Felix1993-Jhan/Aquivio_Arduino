
// ============================================================================
// FirmwareTestUnified_CS - 統一測試治具韌體
// ============================================================================
// 合併 FirmwareTest_CS (Main) + FirmwareTestBodyDoor_CS (BodyDoor)
// 一份韌體同時支援所有指令，由 Flutter 端決定使用哪些指令
// ============================================================================

// 中斷需要的 include
#include <TimerOne.h>

// DS18B20 溫度感測器 (Main 模式用)
#include <OneWire.h>
#include <DallasTemperature.h>

// =============================== 腳位定義 ===============================

// CD4051 多工器控制腳位 (兩版共用，腳位相同)
#define CD4051_S0    47
#define CD4051_S1    49
#define CD4051_S2    51
#define CD4051_DEN   53   // HIGH=禁用輸出, LOW=啟用輸出

// DS18B20 溫度感測器 (Main 專用)
#define DS18B20_ONEWIRE  29

// 流量計模擬 (Main 專用)
#define FLOWMETER_PIN  43

// ---- BodyDoor 版 ADC 腳位定義 ----
#define ADC_AMBIENT_RL      A0    // AmbientRL
#define ADC_COOL_RL         A1    // CoolRL
#define ADC_SPARKLING_RL    A2    // SparklingRL
#define ADC_WATER_PUMP      A3    // WaterPump
#define ADC_O3              A4    // O3
#define ADC_MAIN_UVC        A5    // MainUVC
#define ADC_BIB_TEMP        A6    // BibTemp
#define ADC_FLOW_METER      A7    // FlowMeter
#define ADC_WATER_TEMP      A8    // WaterTemp
#define ADC_LEAK            A9    // Leak
#define ADC_WATER_PRESSURE  A10   // WaterPressure (BodyDoor 板)
#define ADC_CO2_PRESSURE    A11   // CO2Pressure (BodyDoor 板)
#define ADC_SPOUT_UVC       A12   // SpoutUVC
#define ADC_MIX_UVC         A13   // MixUVC
#define ADC_FLOW_METER2     A14   // FlowMeter2
#define ADC_BODY_POWER      A15   // BodyPower (透過 4051 切換)

// ---- Main 版 ADC 腳位定義 ----
// A0~A9 = SLOT00~SLOT09 (與 BodyDoor 的 A0~A9 物理上相同)
#define SLOT00_ADC  A0
#define SLOT01_ADC  A1
#define SLOT02_ADC  A2
#define SLOT03_ADC  A3
#define SLOT04_ADC  A4
#define SLOT05_ADC  A5
#define SLOT06_ADC  A6
#define SLOT07_ADC  A7
#define SLOT08_ADC  A8
#define SLOT09_ADC  A9
#define WATER_ADC          A12   // WATER (Main 板 A12)
#define PRESSUREWATER_ADC  A11   // PRESSUREWATER (Main 板 A11=水壓)
#define PRESSURECO2_ADC    A10   // PRESSURECO2 (Main 板 A10=CO2)
#define CD4051_ADC         A15   // 4051 多工器輸出 (Main 用)

// BodyPower 4051 通道定義 (BodyDoor 用)
#define BP_CH_LOWSCREEN_PWR   4   // LowScreenPWR  -> 4051 通道 4
#define BP_CH_24V             5   // +24V          -> 4051 通道 5
#define BP_CH_UPSCREEN_PWR    6   // UpScreenPWR   -> 4051 通道 6
#define BP_CH_12V             7   // +12V          -> 4051 通道 7

// =============================== 模式定義 ===============================
#define MODE_NONE      0
#define MODE_MAIN      1
#define MODE_BODYDOOR  2

uint8_t currentMode = MODE_NONE;  // 預設無模式

// =============================== 全域變數 ===============================

// 串口指令解析
String inputString;
String commandString = "";   // 解析出的字串部分
long   commandNumber = 0;    // 解析出的數字部分

// LED 心跳閃爍計時器
uint16_t delay_Time = 0;

// DS18B20 溫度感測器 (Main 專用)
OneWire oneWire(DS18B20_ONEWIRE);
DallasTemperature sensors(&oneWire);
uint16_t ds18b20_Time = 0;
bool mcutempRequested = false;

// 流量計 (Main 專用)
uint16_t flowdelay_Time = 0;
uint32_t flowMaterCnt = 0;
bool flowRequested = false;
uint32_t flowMaterTimer = 125;
uint16_t flow_report_Time = 0;

// =============================== setup ===============================
void setup() {
  Serial.begin(115200);
  Serial.println(F("Mega UART Echo Ready"));

  // Timer1 中斷 (1ms)
  Timer1.initialize(1000);
  Timer1.attachInterrupt(timer1ISR);

  // LED
  pinMode(LED_BUILTIN, OUTPUT);

  // 流量計模擬 (Main 專用)
  pinMode(FLOWMETER_PIN, OUTPUT);

  // 4051 控制腳位
  pinMode(CD4051_DEN, OUTPUT);
  pinMode(CD4051_S0, OUTPUT);
  pinMode(CD4051_S1, OUTPUT);
  pinMode(CD4051_S2, OUTPUT);

  // 4051 常駐啟用 (DEN=LOW)
  digitalWrite(CD4051_DEN, LOW);

  // DS18B20 初始化
  sensors.begin();

  Serial.println(F("Unified Firmware Tester Ready"));
}

// =============================== Timer1 ISR ===============================
void timer1ISR(void) {
  // LED 心跳計時
  if (delay_Time < 65534) delay_Time++;

  // DS18B20 計時 (Main 專用)
  if (mcutempRequested) {
    if (ds18b20_Time < 65534) ds18b20_Time++;
  }

  // 流量計計時 (Main 專用)
  if (flowRequested) {
    if (flowdelay_Time < 65534) flowdelay_Time++;
    if (flow_report_Time < 65534) flow_report_Time++;
  }
}

// =============================== loop ===============================
void loop() {

  // Serial 指令處理
  if (Serial.available()) {
    inputString = Serial.readStringUntil('\n');
    inputString.trim();

    // 心跳指令特殊處理
    if (inputString == "connectmain") {
      currentMode = MODE_MAIN;
      Serial.println(F("connectedMain"));
    }
    else if (inputString == "connectbodydoor") {
      currentMode = MODE_BODYDOOR;
      Serial.println(F("connectedBodyDoor"));
    }
    // 相容舊版 connect 指令
    else if (inputString == "connect") {
      Serial.println(F("connected"));
    }
    else {
      Serial.print(F("CMD: "));
      Serial.println(inputString);

      // 解析字串：分離文字和數字部分
      parseCommand(inputString);
      Serial.println(F("----------"));

      // 呼叫統一指令處理函數
      handleCommand();

      Serial.println(F("=========="));
      Serial.println();
    }
  }

  // LED 心跳閃爍 (1秒週期)
  if (delay_Time < 500) {
    // 流量計運行中不控制 LED（流量計自己會控制）
    if (!flowRequested) digitalWrite(LED_BUILTIN, HIGH);
  } else if (delay_Time < 1000) {
    if (!flowRequested) digitalWrite(LED_BUILTIN, LOW);
  } else {
    delay_Time = 0;
  }

  // 流量計模擬 (Main 專用)
  if (flowRequested) {
    if (flowdelay_Time < (flowMaterTimer >> 1)) {
      uint8_t pinL = PINL;
      bool d43 = pinL & (1 << 6);
      if ((!d43) && (flowMaterCnt < 0xFFFFFFF0)) flowMaterCnt++;
      digitalWrite(LED_BUILTIN, HIGH);
      digitalWrite(FLOWMETER_PIN, HIGH);
    }
    else if (flowdelay_Time < flowMaterTimer) {
      digitalWrite(LED_BUILTIN, LOW);
      digitalWrite(FLOWMETER_PIN, LOW);
    }
    else flowdelay_Time = 0;
  }

  // MCU 溫度讀取處理 (Main 專用，非阻塞)
  if (mcutempRequested && ds18b20_Time >= 1000) {
    float tempC = sensors.getTempCByIndex(0);
    if (tempC != DEVICE_DISCONNECTED_C) {
      Serial.print(F("MCU 溫度: "));
      Serial.print(tempC);
      Serial.println(F(" °C"));
    } else {
      Serial.println(F("錯誤: 無法讀取溫度資料"));
    }
    mcutempRequested = false;
    ds18b20_Time = 0;
  }

  // 流量計每 2 秒回報 (Main 專用)
  if (flowRequested && flow_report_Time >= 2000) {
    Serial.print(F("流量計數值: "));
    Serial.print(flowMaterCnt);
    Serial.println(F(" pulses"));
    flow_report_Time = 0;
  }
}

// =============================== 指令解析 ===============================
void parseCommand(String cmd) {
  commandString = "";
  commandNumber = 0;

  String strPart = "";
  String numPart = "";

  for (int i = 0; i < cmd.length(); i++) {
    char c = cmd.charAt(i);
    if (isDigit(c) || c == '-' || c == '.') {
      numPart += c;
    }
    else if (c != ' ') {
      strPart += c;
    }
  }

  commandString = strPart;
  commandString.toLowerCase();
  if (numPart.length() > 0) {
    commandNumber = numPart.toInt();
  }
}

// =============================== 輔助函數 ===============================

// 讀取直接 ADC 通道 (BodyDoor 用)
void readDirectADC(uint8_t pin, const char* name) {
  int adcValue = analogRead(pin);
  Serial.print(name);
  Serial.print(F(": "));
  Serial.println(adcValue);
}

// 切換 4051 通道後讀取 BodyPower A15 (BodyDoor 用)
void readBodyPower(uint8_t channel, const char* name) {
  mode4051function(channel);
  delay(1);
  int adcValue = analogRead(ADC_BODY_POWER);
  Serial.print(name);
  Serial.print(F(": "));
  Serial.println(adcValue);
}

// 4051 通道選擇 - 位元運算版 (BodyDoor 用)
void mode4051function(uint8_t channel) {
  digitalWrite(CD4051_S0, (channel & 0x01) ? HIGH : LOW);
  digitalWrite(CD4051_S1, (channel & 0x02) ? HIGH : LOW);
  digitalWrite(CD4051_S2, (channel & 0x04) ? HIGH : LOW);
}

// 4051 通道選擇 - switch-case 版 (Main 用，保留原始邏輯)
void mode4051funntion(uint16_t mode4051) {
  switch (mode4051) {
    case 1:
      digitalWrite(CD4051_S0, LOW);
      digitalWrite(CD4051_S1, LOW);
      digitalWrite(CD4051_S2, LOW);
      break;
    case 2:
      digitalWrite(CD4051_S0, HIGH);
      digitalWrite(CD4051_S1, LOW);
      digitalWrite(CD4051_S2, LOW);
      break;
    case 3:
      digitalWrite(CD4051_S0, LOW);
      digitalWrite(CD4051_S1, HIGH);
      digitalWrite(CD4051_S2, LOW);
      break;
    case 4:
      digitalWrite(CD4051_S0, HIGH);
      digitalWrite(CD4051_S1, HIGH);
      digitalWrite(CD4051_S2, LOW);
      break;
    case 5:
      digitalWrite(CD4051_S0, LOW);
      digitalWrite(CD4051_S1, LOW);
      digitalWrite(CD4051_S2, HIGH);
      break;
    case 6:
      digitalWrite(CD4051_S0, HIGH);
      digitalWrite(CD4051_S1, LOW);
      digitalWrite(CD4051_S2, HIGH);
      break;
    case 7:
      digitalWrite(CD4051_S0, LOW);
      digitalWrite(CD4051_S1, HIGH);
      digitalWrite(CD4051_S2, HIGH);
      break;
    case 8:
      digitalWrite(CD4051_S0, HIGH);
      digitalWrite(CD4051_S1, HIGH);
      digitalWrite(CD4051_S2, HIGH);
      break;
    // case 9/10 已移除：DEN 常駐 LOW，不再切換
  }
}

// =============================== 統一指令處理 ===============================
void handleCommand() {

  // ============================================================
  // Main 模式指令 (來自 FirmwareTest_CS)
  // ============================================================

  // ========== SLOT 指令 (s0 ~ s9) ==========
  if (commandString == "s") {
    if (commandNumber >= 0 && commandNumber <= 9) {
      Serial.print(F("SLOT"));
      Serial.print(commandNumber);
      Serial.print(F(" (AD0"));
      Serial.print(9 - commandNumber);
      Serial.print(F("): "));

      int adcValue = 0;
      switch (commandNumber) {
        case 0: adcValue = analogRead(SLOT00_ADC); break;
        case 1: adcValue = analogRead(SLOT01_ADC); break;
        case 2: adcValue = analogRead(SLOT02_ADC); break;
        case 3: adcValue = analogRead(SLOT03_ADC); break;
        case 4: adcValue = analogRead(SLOT04_ADC); break;
        case 5: adcValue = analogRead(SLOT05_ADC); break;
        case 6: adcValue = analogRead(SLOT06_ADC); break;
        case 7: adcValue = analogRead(SLOT07_ADC); break;
        case 8: adcValue = analogRead(SLOT08_ADC); break;
        case 9: adcValue = analogRead(SLOT09_ADC); break;
      }
      Serial.println(adcValue);
    } else {
      Serial.println(F("錯誤: SLOT 編號必須在 0-9 之間"));
    }
  }

  // ========== WATER 指令 (Main) ==========
  else if (commandString == "water") {
    Serial.print(F("WATER (AD12): "));
    int adcValue = analogRead(WATER_ADC);
    Serial.println(adcValue);
  }

  // ========== PRESSUREWATER 指令 prew (Main) ==========
  else if (commandString == "prew") {
    Serial.print(F("PRESSUREWATER (AD11): "));
    int adcValue = analogRead(PRESSUREWATER_ADC);
    Serial.println(adcValue);
  }

  // ========== PRESSURECO2 指令 prec (Main) ==========
  else if (commandString == "prec") {
    Serial.print(F("PRESSURECO2 (AD10): "));
    int adcValue = analogRead(PRESSURECO2_ADC);
    Serial.println(adcValue);
  }

  // ========== MCUTEMP 指令 (Main) ==========
  else if (commandString == "mcutemp") {
    Serial.println(F("讀取 MCU 溫度中，請稍候..."));
    sensors.requestTemperatures();
    ds18b20_Time = 0;
    mcutempRequested = true;
  }

  // ========== FLOWON 指令 (Main) ==========
  else if (commandString == "flowon") {
    Serial.println(F("流量計開啟，開始監控..."));
    flowRequested = true;
    flowdelay_Time = 0;
    flow_report_Time = 0;
  }

  // ========== FLOWOFF 指令 (Main) ==========
  else if (commandString == "flowoff") {
    Serial.println(F("流量計關閉"));
    Serial.print(F("最終計數值: "));
    Serial.print(flowMaterCnt);
    Serial.println(F(" pulses"));
    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(FLOWMETER_PIN, LOW);
    flowMaterCnt = 0;
    flowRequested = false;
    flowdelay_Time = 0;
    flow_report_Time = 0;
  }

  // ========== FLOW 指令 (Main, 設定 flowMaterTimer) ==========
  else if (commandString == "flow") {
    if (commandNumber >= 125 && commandNumber <= 5000) {
      flowMaterTimer = commandNumber;
      Serial.print(F("flowMaterTimer 已設定為: "));
      Serial.println(flowMaterTimer);
      Serial.print(F("頻率約: "));
      Serial.print(1000.0 / flowMaterTimer);
      Serial.println(F(" Hz"));
    } else {
      Serial.println(F("錯誤: flowMaterTimer 必須在 125-5000 之間"));
      Serial.print(F("目前值: "));
      Serial.println(flowMaterTimer);
    }
  }

  // ========== CD4051 控制指令 - Main 版 (讀取 ADC15) ==========

  // Sparkling (srl)
  else if (commandString == "srl") {
    Serial.print(F("Sparking (AD15): "));
    mode4051funntion(1);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // CoolRL (crl)
  else if (commandString == "crl") {
    Serial.print(F("CoolRL (AD15): "));
    mode4051funntion(2);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // AmbientRL (arl)
  else if (commandString == "arl") {
    Serial.print(F("AmbientRL (AD15): "));
    mode4051funntion(3);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // ========== o3 指令 - 根據模式分流 ==========
  // Main: o3 → 4051 CH4 讀 A15
  // BodyDoor: o3 → 直接 ADC A4
  else if (commandString == "o" && commandNumber == 3) {
    if (currentMode == MODE_MAIN) {
      // Main 模式：走 4051 CH4 讀 A15
      Serial.print(F("O3 (AD15): "));
      mode4051funntion(4);
      int adcValue = analogRead(CD4051_ADC);
      Serial.println(adcValue);
    } else {
      // BodyDoor 模式（或未設定模式）：走直接 ADC A4
      readDirectADC(ADC_O3, "O3(A4)");
    }
  }

  // SpoutUVC (u0) - Main
  else if (commandString == "u" && commandNumber == 0) {
    Serial.print(F("SpoutUVC (AD15): "));
    mode4051funntion(6);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // MixUVC (u1) - Main
  else if (commandString == "u" && commandNumber == 1) {
    Serial.print(F("MixUVC (AD15): "));
    mode4051funntion(8);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // MainUVC (u2) - Main
  else if (commandString == "u" && commandNumber == 2) {
    Serial.print(F("MainUVC (AD15): "));
    mode4051funntion(5);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // 4051_OFF (51off) - DEN 常駐 LOW，僅回傳相容訊息
  else if (commandString == "off") {
    Serial.println(F("4051 Always Enabled (DEN=LOW)"));
  }

  // 4051_ON (51on) - DEN 常駐 LOW，僅回傳相容訊息
  else if (commandString == "on") {
    Serial.println(F("4051 Always Enabled (DEN=LOW)"));
  }

  // ============================================================
  // BodyDoor 模式指令 (來自 FirmwareTestBodyDoor_CS)
  // ============================================================

  // ========== 直接 ADC 感測器 (BodyDoor) ==========

  // flowmeter / flowmeter2
  else if (commandString == "flowmeter") {
    if (commandNumber == 2) {
      readDirectADC(ADC_FLOW_METER2, "FlowMeter2(A14)");
    } else {
      readDirectADC(ADC_FLOW_METER, "FlowMeter(A7)");
    }
  }

  else if (commandString == "ambientrl") {
    readDirectADC(ADC_AMBIENT_RL, "AmbientRL(A0)");
  }

  else if (commandString == "coolrl") {
    readDirectADC(ADC_COOL_RL, "CoolRL(A1)");
  }

  else if (commandString == "sparklingrl") {
    readDirectADC(ADC_SPARKLING_RL, "SparklingRL(A2)");
  }

  else if (commandString == "waterpump") {
    readDirectADC(ADC_WATER_PUMP, "WaterPump(A3)");
  }

  else if (commandString == "mainuvc") {
    readDirectADC(ADC_MAIN_UVC, "MainUVC(A5)");
  }

  else if (commandString == "bibtemp") {
    readDirectADC(ADC_BIB_TEMP, "BibTemp(A6)");
  }

  else if (commandString == "watertemp") {
    readDirectADC(ADC_WATER_TEMP, "WaterTemp(A8)");
  }

  else if (commandString == "leak") {
    readDirectADC(ADC_LEAK, "Leak(A9)");
  }

  else if (commandString == "waterpressure") {
    readDirectADC(ADC_WATER_PRESSURE, "WaterPressure(A10)");
  }

  // co2pressure → parseCommand 解析成 commandString="copressure", commandNumber=2
  else if (commandString == "copressure" && commandNumber == 2) {
    readDirectADC(ADC_CO2_PRESSURE, "CO2Pressure(A11)");
  }

  else if (commandString == "spoutuvc") {
    readDirectADC(ADC_SPOUT_UVC, "SpoutUVC(A12)");
  }

  else if (commandString == "mixuvc") {
    readDirectADC(ADC_MIX_UVC, "MixUVC(A13)");
  }

  // ========== BodyPower (4051 切換讀取 A15) ==========

  // bp24v / bp12v → parseCommand 解析成 commandString="bpv", commandNumber=24/12
  else if (commandString == "bpv") {
    if (commandNumber == 24) {
      readBodyPower(BP_CH_24V, "BodyPower_24V(A15,CH5)");
    } else if (commandNumber == 12) {
      readBodyPower(BP_CH_12V, "BodyPower_12V(A15,CH7)");
    } else {
      Serial.println(F("BodyPower: bp24v or bp12v"));
    }
  }

  else if (commandString == "bpup") {
    readBodyPower(BP_CH_UPSCREEN_PWR, "BodyPower_UpScreen(A15,CH6)");
  }

  else if (commandString == "bplow") {
    readBodyPower(BP_CH_LOWSCREEN_PWR, "BodyPower_LowScreen(A15,CH4)");
  }

  // ========== 4051 手動控制 (BodyDoor) ==========
  // mux0~mux7 → parseCommand 解析成 commandString="mux", commandNumber=0~7
  else if (commandString == "mux") {
    if (commandNumber >= 0 && commandNumber <= 7) {
      mode4051function(commandNumber);
      delay(1);
      int val = analogRead(ADC_BODY_POWER);
      Serial.print(F("MUX_CH"));
      Serial.print(commandNumber);
      Serial.print(F("(A15): "));
      Serial.println(val);
    } else {
      Serial.println(F("MUX: 0~7"));
    }
  }

  else if (commandString == "muxon") {
    Serial.println(F("4051 Always Enabled (DEN=LOW)"));
  }

  else if (commandString == "muxoff") {
    Serial.println(F("4051 Always Enabled (DEN=LOW)"));
  }

  // ============================================================
  // 批次讀取指令
  // ============================================================

  else if (commandString == "readallmain") {
    readAllMain();
  }

  else if (commandString == "readallbodydoor") {
    readAllBodyDoor();
  }

  else if (commandString == "readall") {
    readAllBodyDoor();
  }

  // ============================================================
  // 共用指令
  // ============================================================

  else if (commandString == "help") {
    printHelp();
  }

  // ========== 未知指令 ==========
  else {
    Serial.print(F("Unknown: "));
    Serial.println(commandString);
    printHelp();
  }
}

// =============================== readAllMain ===============================
// Main 版批次讀取：s0~s9 + prec + prew + water + 7 個 4051 通道
void readAllMain() {
  Serial.println(F("--- Main All ADC Readings ---"));

  // SLOT0~SLOT9 (A0~A9)
  for (int i = 0; i <= 9; i++) {
    Serial.print(F("SLOT"));
    Serial.print(i);
    Serial.print(F(" (AD0"));
    Serial.print(9 - i);
    Serial.print(F("): "));
    int adcValue = 0;
    switch (i) {
      case 0: adcValue = analogRead(SLOT00_ADC); break;
      case 1: adcValue = analogRead(SLOT01_ADC); break;
      case 2: adcValue = analogRead(SLOT02_ADC); break;
      case 3: adcValue = analogRead(SLOT03_ADC); break;
      case 4: adcValue = analogRead(SLOT04_ADC); break;
      case 5: adcValue = analogRead(SLOT05_ADC); break;
      case 6: adcValue = analogRead(SLOT06_ADC); break;
      case 7: adcValue = analogRead(SLOT07_ADC); break;
      case 8: adcValue = analogRead(SLOT08_ADC); break;
      case 9: adcValue = analogRead(SLOT09_ADC); break;
    }
    Serial.println(adcValue);
  }

  // PRESSURECO2 (A10)
  Serial.print(F("PRESSURECO2 (AD10): "));
  Serial.println(analogRead(PRESSURECO2_ADC));

  // PRESSUREWATER (A11)
  Serial.print(F("PRESSUREWATER (AD11): "));
  Serial.println(analogRead(PRESSUREWATER_ADC));

  // WATER (A12)
  Serial.print(F("WATER (AD12): "));
  Serial.println(analogRead(WATER_ADC));

  // 4051 通道 (Main 版映射)
  Serial.println(F("--- 4051 Channels ---"));

  Serial.print(F("Sparking (AD15): "));
  mode4051funntion(1);
  Serial.println(analogRead(CD4051_ADC));

  Serial.print(F("CoolRL (AD15): "));
  mode4051funntion(2);
  Serial.println(analogRead(CD4051_ADC));

  Serial.print(F("AmbientRL (AD15): "));
  mode4051funntion(3);
  Serial.println(analogRead(CD4051_ADC));

  Serial.print(F("O3 (AD15): "));
  mode4051funntion(4);
  Serial.println(analogRead(CD4051_ADC));

  Serial.print(F("MainUVC (AD15): "));
  mode4051funntion(5);
  Serial.println(analogRead(CD4051_ADC));

  Serial.print(F("SpoutUVC (AD15): "));
  mode4051funntion(6);
  Serial.println(analogRead(CD4051_ADC));

  Serial.print(F("MixUVC (AD15): "));
  mode4051funntion(8);
  Serial.println(analogRead(CD4051_ADC));

  Serial.println(F("--- End ---"));
}

// =============================== readAllBodyDoor ===============================
// BodyDoor 版批次讀取：A0~A14 + 4 個 BodyPower
void readAllBodyDoor() {
  Serial.println(F("--- BodyDoor All ADC Readings ---"));
  readDirectADC(ADC_AMBIENT_RL,     "AmbientRL(A0)");
  readDirectADC(ADC_COOL_RL,        "CoolRL(A1)");
  readDirectADC(ADC_SPARKLING_RL,   "SparklingRL(A2)");
  readDirectADC(ADC_WATER_PUMP,     "WaterPump(A3)");
  readDirectADC(ADC_O3,             "O3(A4)");
  readDirectADC(ADC_MAIN_UVC,       "MainUVC(A5)");
  readDirectADC(ADC_BIB_TEMP,       "BibTemp(A6)");
  readDirectADC(ADC_FLOW_METER,     "FlowMeter(A7)");
  readDirectADC(ADC_WATER_TEMP,     "WaterTemp(A8)");
  readDirectADC(ADC_LEAK,           "Leak(A9)");
  readDirectADC(ADC_WATER_PRESSURE, "WaterPressure(A10)");
  readDirectADC(ADC_CO2_PRESSURE,   "CO2Pressure(A11)");
  readDirectADC(ADC_SPOUT_UVC,      "SpoutUVC(A12)");
  readDirectADC(ADC_MIX_UVC,        "MixUVC(A13)");
  readDirectADC(ADC_FLOW_METER2,    "FlowMeter2(A14)");

  Serial.println(F("--- BodyPower (4051) ---"));
  readBodyPower(BP_CH_24V,            "BodyPower_24V(A15,CH5)");
  readBodyPower(BP_CH_12V,            "BodyPower_12V(A15,CH7)");
  readBodyPower(BP_CH_UPSCREEN_PWR,   "BodyPower_UpScreen(A15,CH6)");
  readBodyPower(BP_CH_LOWSCREEN_PWR,  "BodyPower_LowScreen(A15,CH4)");
  Serial.println(F("--- End ---"));
}

// =============================== printHelp ===============================
void printHelp() {
  Serial.println(F("=== Unified Tester Commands ==="));
  Serial.println();
  Serial.print(F("Current Mode: "));
  if (currentMode == MODE_MAIN) Serial.println(F("Main"));
  else if (currentMode == MODE_BODYDOOR) Serial.println(F("BodyDoor"));
  else Serial.println(F("None"));
  Serial.println();

  Serial.println(F("--- Heartbeat ---"));
  Serial.println(F("  connectmain      - Main mode heartbeat"));
  Serial.println(F("  connectbodydoor  - BodyDoor mode heartbeat"));
  Serial.println(F("  connect          - Legacy heartbeat"));
  Serial.println();

  Serial.println(F("--- Main Mode Commands ---"));
  Serial.println(F("  s0~s9      - SLOT ADC (A0~A9)"));
  Serial.println(F("  water      - WATER (A12)"));
  Serial.println(F("  prew       - PRESSUREWATER (A11)"));
  Serial.println(F("  prec       - PRESSURECO2 (A10)"));
  Serial.println(F("  srl        - Sparkling via 4051 (A15)"));
  Serial.println(F("  crl        - CoolRL via 4051 (A15)"));
  Serial.println(F("  arl        - AmbientRL via 4051 (A15)"));
  Serial.println(F("  o3         - O3 (Main:4051/BodyDoor:A4)"));
  Serial.println(F("  u0         - SpoutUVC via 4051 (A15)"));
  Serial.println(F("  u1         - MixUVC via 4051 (A15)"));
  Serial.println(F("  u2         - MainUVC via 4051 (A15)"));
  Serial.println(F("  51on/51off - 4051 Enable/Disable"));
  Serial.println(F("  mcutemp    - DS18B20 Temperature"));
  Serial.println(F("  flowon     - Start flow meter"));
  Serial.println(F("  flowoff    - Stop flow meter"));
  Serial.println(F("  flow[N]    - Set flow timer (125-5000)"));
  Serial.println(F("  readallmain - Read all Main channels"));
  Serial.println();

  Serial.println(F("--- BodyDoor Mode Commands ---"));
  Serial.println(F("  ambientrl     - AmbientRL (A0)"));
  Serial.println(F("  coolrl        - CoolRL (A1)"));
  Serial.println(F("  sparklingrl   - SparklingRL (A2)"));
  Serial.println(F("  waterpump     - WaterPump (A3)"));
  Serial.println(F("  mainuvc       - MainUVC (A5)"));
  Serial.println(F("  bibtemp       - BibTemp (A6)"));
  Serial.println(F("  flowmeter     - FlowMeter (A7)"));
  Serial.println(F("  watertemp     - WaterTemp (A8)"));
  Serial.println(F("  leak          - Leak (A9)"));
  Serial.println(F("  waterpressure - WaterPressure (A10)"));
  Serial.println(F("  co2pressure   - CO2Pressure (A11)"));
  Serial.println(F("  spoutuvc      - SpoutUVC (A12)"));
  Serial.println(F("  mixuvc        - MixUVC (A13)"));
  Serial.println(F("  flowmeter2    - FlowMeter2 (A14)"));
  Serial.println(F("  bp24v         - BodyPower +24V (A15,CH5)"));
  Serial.println(F("  bp12v         - BodyPower +12V (A15,CH7)"));
  Serial.println(F("  bpup          - BodyPower UpScreen (A15,CH6)"));
  Serial.println(F("  bplow         - BodyPower LowScreen (A15,CH4)"));
  Serial.println(F("  readall       - Read all BodyDoor channels"));
  Serial.println(F("  mux0~mux7     - Manual 4051 channel"));
  Serial.println(F("  muxon/muxoff  - Enable/Disable 4051"));
  Serial.println();

  Serial.println(F("  help        - Show this help"));
}
