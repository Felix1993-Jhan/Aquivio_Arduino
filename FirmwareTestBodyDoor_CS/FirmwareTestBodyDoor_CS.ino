
//中斷 需要的 include
#include <TimerOne.h>

//腳位的定義
//////////////////////////////////////// DEFINE ////////////////////////////////////////
// CD4051 多工器控制腳位
#define CD4051_S0    47
#define CD4051_S1    49
#define CD4051_S2    51
#define CD4051_DEN   53   // HIGH=禁用輸出, LOW=啟用輸出

// ADC 腳位定義
#define ADC_AMBIENT_RL      A0    // ADC0  - AmbientRL
#define ADC_COOL_RL         A1    // ADC1  - CoolRL
#define ADC_SPARKLING_RL    A2    // ADC2  - SparklingRL
#define ADC_WATER_PUMP      A3    // ADC3  - WaterPump
#define ADC_O3              A4    // ADC4  - O3
#define ADC_MAIN_UVC        A5    // ADC5  - MainUVC
#define ADC_BIB_TEMP        A6    // ADC6  - BibTemp
#define ADC_FLOW_METER      A7    // ADC7  - FlowMeter
#define ADC_WATER_TEMP      A8    // ADC8  - WaterTemp
#define ADC_LEAK            A9    // ADC9  - Leak
#define ADC_WATER_PRESSURE  A10   // ADC10 - WaterPressure
#define ADC_CO2_PRESSURE    A11   // ADC11 - CO2Pressure
#define ADC_SPOUT_UVC       A12   // ADC12 - SpoutUVC
#define ADC_MIX_UVC         A13   // ADC13 - MixUVC
#define ADC_FLOW_METER2     A14   // ADC14 - FlowMeter2
#define ADC_BODY_POWER      A15   // ADC15 - BodyPower (透過 4051 切換)

// BodyPower 4051 通道定義
#define BP_CH_LOWSCREEN_PWR   4   // LowScreenPWR  -> 4051 通道 4
#define BP_CH_24V             5   // +24V          -> 4051 通道 5
#define BP_CH_UPSCREEN_PWR    6   // UpScreenPWR   -> 4051 通道 6
#define BP_CH_12V             7   // +12V          -> 4051 通道 7
//////////////////////////////////////// DEFINE ////////////////////////////////////////

//與PC連線的 字串解析
//////////////////////////////////////// Var ////////////////////////////////////////
String inputString;
String commandString = "";   // 解析出的字串部分
long   commandNumber = 0;    // 解析出的數字部分

// LED 心跳閃爍計時器
uint16_t delay_Time = 0;
//////////////////////////////////////// Var ////////////////////////////////////////

//////////////////////////////////////// setup ////////////////////////////////////////
void setup() {
  Serial.begin(115200);
  Serial.println("Mega UART Echo Ready");
  Timer1.initialize(1000);  // 1ms 中斷
  Timer1.attachInterrupt(timer1ISR);
  pinMode(LED_BUILTIN, OUTPUT);

  // 4051 控制腳位
  pinMode(CD4051_DEN, OUTPUT);
  pinMode(CD4051_S0, OUTPUT);
  pinMode(CD4051_S1, OUTPUT);
  pinMode(CD4051_S2, OUTPUT);

  // 預設禁用 4051 (DEN=HIGH 禁用，避免干擾 ADC 讀取)
  digitalWrite(CD4051_DEN, HIGH);

  Serial.println("BodyDoor Firmware Tester Ready");
}
//////////////////////////////////////// setup ////////////////////////////////////////

void timer1ISR(void) // 1ms
{
  if(delay_Time < 65534) delay_Time++;
}

// the loop function runs over and over again forever
void loop() {

  // Serial 指令處理
  if (Serial.available()) {
    inputString = Serial.readStringUntil('\n');
    inputString.trim();

    // connect 指令特殊處理：只回傳 connected
    if (inputString == "connect") {
      Serial.println("connectedBodyDoor");
    } else {
      Serial.print("CMD: ");
      Serial.println(inputString);

      // 解析字串：分離文字和數字部分
      parseCommand(inputString);
      Serial.println("----------");

      // 呼叫指令處理函數
      handleCommand();

      Serial.println("==========");
      Serial.println();
    }
  }

  // LED 心跳閃爍 (1秒週期)
  if (delay_Time < 500) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else if (delay_Time < 1000) {
    digitalWrite(LED_BUILTIN, LOW);
  } else {
    delay_Time = 0;
  }
}

// 解析指令字串，分離文字部分和數字部分
void parseCommand(String cmd) {
  commandString = "";
  commandNumber = 0;

  String strPart = "";
  String numPart = "";

  // 遍歷整個字串，分離文字和數字
  for (int i = 0; i < cmd.length(); i++) {
    char c = cmd.charAt(i);

    // 如果是數字、負號或小數點
    if (isDigit(c) || c == '-' || c == '.') {
      numPart += c;
    }
    // 如果是文字或其他字元
    else if (c != ' ') {  // 忽略空格
      strPart += c;
    }
  }

  // 儲存解析結果
  commandString = strPart;
  commandString.toLowerCase();
  if (numPart.length() > 0) {
    commandNumber = numPart.toInt();
  }
}

// 讀取直接 ADC 通道
void readDirectADC(uint8_t pin, const char* name) {
  int adcValue = analogRead(pin);
  Serial.print(name);
  Serial.print(": ");
  Serial.println(adcValue);
}

// 切換 4051 通道後讀取 BodyPower (A15)
void readBodyPower(uint8_t channel, const char* name) {
  digitalWrite(CD4051_DEN, LOW);      // 啟用 4051
  mode4051function(channel);           // 切換通道
  delay(1);                            // 等待信號穩定
  int adcValue = analogRead(ADC_BODY_POWER);
  digitalWrite(CD4051_DEN, HIGH);     // 讀完後禁用 4051
  Serial.print(name);
  Serial.print(": ");
  Serial.println(adcValue);
}

// 4051 通道選擇 (位元運算: channel 0~7)
void mode4051function(uint8_t channel) {
  digitalWrite(CD4051_S0, (channel & 0x01) ? HIGH : LOW);
  digitalWrite(CD4051_S1, (channel & 0x02) ? HIGH : LOW);
  digitalWrite(CD4051_S2, (channel & 0x04) ? HIGH : LOW);
}

// 處理所有指令的函數
void handleCommand() {

  // ========== 直接 ADC 感測器 (ADC0~ADC14) ==========

  // flowmeter / flowmeter2 判斷 (flowmeter2 解析為 commandString="flowmeter", commandNumber=2)
  if (commandString == "flowmeter") {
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

  // o3 -> parseCommand 解析成 commandString="o", commandNumber=3
  else if (commandString == "o" && commandNumber == 3) {
    readDirectADC(ADC_O3, "O3(A4)");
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

  // co2pressure -> parseCommand 解析成 commandString="copressure", commandNumber=2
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

  // bp24v -> parseCommand 解析成 commandString="bpv", commandNumber=24
  // bp12v -> parseCommand 解析成 commandString="bpv", commandNumber=12
  else if (commandString == "bpv") {
    if (commandNumber == 24) {
      readBodyPower(BP_CH_24V, "BodyPower_24V(A15,CH5)");
    } else if (commandNumber == 12) {
      readBodyPower(BP_CH_12V, "BodyPower_12V(A15,CH7)");
    } else {
      Serial.println("BodyPower: bp24v or bp12v");
    }
  }

  else if (commandString == "bpup") {
    readBodyPower(BP_CH_UPSCREEN_PWR, "BodyPower_UpScreen(A15,CH6)");
  }

  else if (commandString == "bplow") {
    readBodyPower(BP_CH_LOWSCREEN_PWR, "BodyPower_LowScreen(A15,CH4)");
  }

  // ========== 批次讀取 ==========
  else if (commandString == "readall") {
    readAllADC();
  }

  // ========== 4051 手動控制 ==========
  // mux0~mux7 -> parseCommand 解析成 commandString="mux", commandNumber=0~7
  else if (commandString == "mux") {
    if (commandNumber >= 0 && commandNumber <= 7) {
      digitalWrite(CD4051_DEN, LOW);
      mode4051function(commandNumber);
      delay(1);
      int val = analogRead(ADC_BODY_POWER);
      digitalWrite(CD4051_DEN, HIGH);
      Serial.print("MUX_CH");
      Serial.print(commandNumber);
      Serial.print("(A15): ");
      Serial.println(val);
    } else {
      Serial.println("MUX: 0~7");
    }
  }

  else if (commandString == "muxon") {
    digitalWrite(CD4051_DEN, LOW);
    Serial.println("4051 Enabled");
  }

  else if (commandString == "muxoff") {
    digitalWrite(CD4051_DEN, HIGH);
    Serial.println("4051 Disabled");
  }

  // ========== 說明 ==========
  else if (commandString == "help") {
    printHelp();
  }

  // ========== 未知指令 ==========
  else {
    Serial.print("Unknown: ");
    Serial.println(commandString);
    printHelp();
  }
}

// 讀取全部 ADC 通道
void readAllADC() {
  Serial.println("--- All ADC Readings ---");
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

  Serial.println("--- BodyPower (4051) ---");
  readBodyPower(BP_CH_24V,            "BodyPower_24V(A15,CH5)");
  readBodyPower(BP_CH_12V,            "BodyPower_12V(A15,CH7)");
  readBodyPower(BP_CH_UPSCREEN_PWR,   "BodyPower_UpScreen(A15,CH6)");
  readBodyPower(BP_CH_LOWSCREEN_PWR,  "BodyPower_LowScreen(A15,CH4)");
  Serial.println("--- End ---");
}

// 印出所有可用指令
void printHelp() {
  Serial.println("=== BodyDoor Tester Commands ===");
  Serial.println("  connect        - Connection check");
  Serial.println("  ambientrl      - AmbientRL (A0)");
  Serial.println("  coolrl         - CoolRL (A1)");
  Serial.println("  sparklingrl    - SparklingRL (A2)");
  Serial.println("  waterpump      - WaterPump (A3)");
  Serial.println("  o3             - O3 (A4)");
  Serial.println("  mainuvc        - MainUVC (A5)");
  Serial.println("  bibtemp        - BibTemp (A6)");
  Serial.println("  flowmeter      - FlowMeter (A7)");
  Serial.println("  watertemp      - WaterTemp (A8)");
  Serial.println("  leak           - Leak (A9)");
  Serial.println("  waterpressure  - WaterPressure (A10)");
  Serial.println("  co2pressure    - CO2Pressure (A11)");
  Serial.println("  spoutuvc       - SpoutUVC (A12)");
  Serial.println("  mixuvc         - MixUVC (A13)");
  Serial.println("  flowmeter2     - FlowMeter2 (A14)");
  Serial.println("  bp24v          - BodyPower +24V (A15,CH5)");
  Serial.println("  bp12v          - BodyPower +12V (A15,CH7)");
  Serial.println("  bpup           - BodyPower UpScreen (A15,CH6)");
  Serial.println("  bplow          - BodyPower LowScreen (A15,CH4)");
  Serial.println("  readall        - Read all channels");
  Serial.println("  mux0~mux7      - Manual 4051 channel select");
  Serial.println("  muxon/muxoff   - Enable/Disable 4051");
  Serial.println("  help           - Show this help");
}
