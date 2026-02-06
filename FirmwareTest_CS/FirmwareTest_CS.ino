
//中斷 需要的 include
#include <TimerOne.h> 

//ds18b20 需要的 include
#include <OneWire.h>
#include <DallasTemperature.h>

//腳位的定義
//////////////////////////////////////// DEFINE ////////////////////////////////////////
#define DS18B20_ONEWIRE  29

#define FLOWMETER  43

#define CD4051DEN  53
#define CD4051S0   47
#define CD4051S1   49
#define CD4051S2   51

// ADC 腳位定義 (用於讀取類比數值)
#define SLOT00_ADC  A0   // AD00
#define SLOT01_ADC  A1   // AD01
#define SLOT02_ADC  A2   // AD02
#define SLOT03_ADC  A3   // AD03
#define SLOT04_ADC  A4   // AD04
#define SLOT05_ADC  A5   // AD05
#define SLOT06_ADC  A6   // AD06
#define SLOT07_ADC  A7   // AD07
#define SLOT08_ADC  A8   // AD08
#define SLOT09_ADC  A9   // AD09
#define WATER_ADC   A12  // AD12
#define PRESSUREWATER_ADC  A11  // AD11
#define PRESSURECO2_ADC    A10  // AD10
#define CD4051_ADC  A15  // AD15 (4051 多工器輸出)
//////////////////////////////////////// DEFINE ////////////////////////////////////////

//與PC連線的 字串測試
//////////////////////////////////////// Var ////////////////////////////////////////
String inputString;
String commandString = "";  // 儲存解析出的字串部分
long commandNumber = 0;      // 儲存解析出的數字部分
int inputString1;

//timer10us -> 1ms
uint16_t timer10us_1ms = 0;

//讀取ds18b20的測試
OneWire oneWire(DS18B20_ONEWIRE);
// Pass our oneWire reference to Dallas Temperature.
DallasTemperature sensors(&oneWire);
uint16_t ds18b20_Time = 0;
bool mcutempRequested = false;  // 記錄是否需要讀取 MCU 溫度

//4051通道選擇
uint16_t mode4051 = 0;

//流量計測試
uint16_t flowdelay_Time = 0;
uint32_t flowMaterCnt = 0;
bool flowRequested = false;  // 記錄是否需要運行 flow模擬 平率約8hz
uint32_t flowMaterTimer = 125;
uint16_t flow_report_Time = 0;  // 每秒回報計時器
//////////////////////////////////////// Var ////////////////////////////////////////

//////////////////////////////////////// setup ////////////////////////////////////////
// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  Serial.begin(115200);     // USB debug
  Serial.println("Mega UART Echo Ready");
  Timer1.initialize(1000);// 1us中斷 * 1000 = 1mS
  Timer1.attachInterrupt(timer1ISR); // 設置中斷呼叫的副程式
  pinMode(LED_BUILTIN, OUTPUT);

  //流量計模擬 
  pinMode(FLOWMETER, OUTPUT);
  //4051控制
  pinMode(CD4051DEN, OUTPUT);
  pinMode(CD4051S0, OUTPUT);
  pinMode(CD4051S1, OUTPUT);
  pinMode(CD4051S2, OUTPUT);
  // Start up the library //讀取ds18b20的測試

  sensors.begin();
  Serial.println("Mega Farmware Tester Ready");
}
//////////////////////////////////////// setup ////////////////////////////////////////

void timer1ISR(void)//1ms
{
 
  if(mcutempRequested){
    if(ds18b20_Time < 65534) ds18b20_Time++;
  }
  if(flowRequested){
    if(flowdelay_Time < 65534) flowdelay_Time++;
    if(flow_report_Time < 65534) flow_report_Time++;
  }
}
// 
// the loop function runs over and over again forever
void loop() {

  if (Serial.available()) {
    inputString = Serial.readStringUntil('\n'); // 讀取直到換行
    inputString.trim(); // 移除前後空白

    // connect 指令特殊處理：只回傳 connected
    if (inputString == "connect") {
      Serial.println("connectedMain");
    } else {
      Serial.print("監測指令: ");
      Serial.println(inputString);

      // 解析字串：分離文字和數字部分
      parseCommand(inputString);

      // 顯示解析結果
      // Serial.print("字串部分: ");
      // Serial.println(commandString);
      // Serial.print("數字部分: ");
      // Serial.println(commandNumber);
      Serial.println("----------");

      // 呼叫新的指令處理函數
      handleCommand();

      Serial.println("==========");
      Serial.println();
    }
  }

  // turn the ledPin on
  // 流量計測試（只有在 flowRequested 為 true 時才運行）
  if(flowRequested){
    if( flowdelay_Time < (flowMaterTimer >> 1)){
      uint8_t pinL = PINL;         // 讀整個 PORTL
      bool d43 = pinL & (1 << 6);  // 取 PL6 (D43)
      if((!d43) && (flowMaterCnt < 0xFFFFFFF0)) flowMaterCnt++;
      digitalWrite(LED_BUILTIN, HIGH);
      digitalWrite(FLOWMETER, HIGH);
    }
    else if( flowdelay_Time < flowMaterTimer){
      digitalWrite(LED_BUILTIN, LOW);
      digitalWrite(FLOWMETER, LOW);
    }
    else flowdelay_Time = 0;
  }

  // MCU 溫度讀取處理（使用非阻塞方式）
  if(mcutempRequested && ds18b20_Time >= 1000){
    float tempC = sensors.getTempCByIndex(0);
    if (tempC != DEVICE_DISCONNECTED_C) {
      Serial.print("MCU 溫度: ");
      Serial.print(tempC);
      Serial.println(" °C");
    } else {
      Serial.println("錯誤: 無法讀取溫度資料");
    }
    mcutempRequested = false;  // 清除讀取標記
    ds18b20_Time = 0;  // 重置計時器
  }

  // 流量計每秒回報（使用非阻塞方式）
  if(flowRequested && flow_report_Time >= 2000){
    Serial.print("流量計數值: ");
    Serial.print(flowMaterCnt);
    Serial.println(" pulses");
    flow_report_Time = 0;  // 重置計時器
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
  if (numPart.length() > 0) {
    commandNumber = numPart.toInt();  // 轉換為整數
    // 如果需要浮點數，可以用: commandNumber = numPart.toFloat();
  }
}


// 處理所有指令的函數
void handleCommand() {
  // 將指令字串轉為小寫以便比較（可選）
  commandString.toLowerCase();

  // ========== SLOT 指令 (s00 ~ s09) ==========
  if (commandString == "s") {
    if (commandNumber >= 0 && commandNumber <= 9) {
      Serial.print("SLOT");
      Serial.print(commandNumber);
      Serial.print(" (AD0");
      Serial.print(9 - commandNumber);
      Serial.print("): ");

      // 讀取對應的 ADC 數值
      int adcValue = 0;
      switch(commandNumber) {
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
      Serial.println("錯誤: SLOT 編號必須在 0-9 之間");
    }
  }

  // ========== WATER 指令 ==========
  else if (commandString == "water") {
    Serial.print("WATER (AD12): ");
    int adcValue = analogRead(WATER_ADC);
    Serial.println(adcValue);
  }

  // ========== PRESSUREWATER 指令 (prew) ==========
  else if (commandString == "prew") {
    Serial.print("PRESSUREWATER (AD11): ");
    int adcValue = analogRead(PRESSUREWATER_ADC);
    Serial.println(adcValue);
  }

  // ========== PRESSURECO2 指令 (prec) ==========
  else if (commandString == "prec") {
    Serial.print("PRESSURECO2 (AD10): ");
    int adcValue = analogRead(PRESSURECO2_ADC);
    Serial.println(adcValue);
  }


  // ========== MCUTEMP 指令 ==========
  else if (commandString == "mcutemp") {
    Serial.println("讀取 MCU 溫度中，請稍候...");
    sensors.requestTemperatures(); // 發送讀取溫度指令
    ds18b20_Time = 0;  // 重置計時器
    mcutempRequested = true;  // 標記需要讀取溫度
  }

  // ========== FLOWON 指令 ==========
  else if (commandString == "flowon") {
    Serial.println("流量計開啟，開始監控...");
    flowRequested = true;  // 啟用流量計監控
    flowdelay_Time = 0;  // 清除 flowdelay_Time
    flow_report_Time = 0;  // 重置回報計時器
  }

  // ========== FLOWOFF 指令 ==========
  else if (commandString == "flowoff") {
    Serial.println("流量計關閉");
    Serial.print("最終計數值: ");
    Serial.print(flowMaterCnt);
    Serial.println(" pulses");
    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(FLOWMETER, LOW);
    flowMaterCnt = 0;
    flowRequested = false;  // 停止流量計監控
    flowdelay_Time = 0;  // 清除 flowdelay_Time
    flow_report_Time = 0;  // 清除回報計時器
  }

  // ========== FLOW 指令（設定 flowMaterTimer）==========
  else if (commandString == "flow") {
    if (commandNumber >= 125 && commandNumber <= 5000) {
      flowMaterTimer = commandNumber;
      Serial.print("flowMaterTimer 已設定為: ");
      Serial.println(flowMaterTimer);
      Serial.print("頻率約: ");
      Serial.print(1000.0 / flowMaterTimer);
      Serial.println(" Hz");
    } else {
      Serial.println("錯誤: flowMaterTimer 必須在 125-5000 之間");
      Serial.print("目前值: ");
      Serial.println(flowMaterTimer);
    }
  }

  // ========== CD4051 控制指令 (讀取 ADC15) ==========
  // Sparkling
  else if (commandString == "srl") {
    Serial.print("Sparking (AD15): ");
    mode4051funntion(1);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // CoolRL
  else if (commandString == "crl") {
    Serial.print("CoolRL (AD15): ");
    mode4051funntion(2);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // AmbientRL
  else if (commandString == "arl") {
    Serial.print("AmbientRL (AD15): ");
    mode4051funntion(3);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // O3 (使用 o3 指令)
  else if (commandString == "o" && commandNumber == 3) {
    Serial.print("O3 (AD15): ");
    mode4051funntion(4);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // SpoutUVC (使用 u0 指令)
  else if (commandString == "u" && commandNumber == 0) {
    Serial.print("SpoutUVC (AD15): ");
    mode4051funntion(6);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // MixUVC (使用 u1 指令)
  else if (commandString == "u" && commandNumber == 1) {
    Serial.print("MixUVC (AD15): ");
    mode4051funntion(8);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // MainUVC (使用 u2 指令)
  else if (commandString == "u" && commandNumber == 2) {
    Serial.print("MainUVC (AD15): ");
    mode4051funntion(5);
    int adcValue = analogRead(CD4051_ADC);
    Serial.println(adcValue);
  }

  // 4051_OFF (使用 51off 指令)
  else if (commandString == "off") {
    Serial.println("4051_OFF");
    mode4051funntion(9);
  }

  // 4051_ON (使用 51on 指令)
  else if (commandString == "on") {
    Serial.println("4051_ON");
    mode4051funntion(10);
  }

  // ========== 未知指令 ==========
  else {
    Serial.print("未知指令: ");
    Serial.println(commandString);
    Serial.println("支援的指令:");
    Serial.println("  s00~s09   - 讀取 SLOT ADC (例如: s3)");
    Serial.println("  water     - 讀取 WATER ADC (例如: water)");
    Serial.println("  prew      - 讀取 PRESSUREWATER ADC (例如: prew)");
    Serial.println("  prec      - 讀取 PRESSURECO2 ADC (例如: prec)");
    Serial.println("  srl       - Sparkling + 讀取 AD15 (例如: srl)");
    Serial.println("  crl       - CoolRL + 讀取 AD15 (例如: crl)");
    Serial.println("  arl       - AmbientRL + 讀取 AD15 (例如: arl)");
    Serial.println("  o3        - O3 + 讀取 AD15 (例如: o3)");
    Serial.println("  u0        - SpoutUVC + 讀取 AD15 (例如: u0)");
    Serial.println("  u1        - MixUVC + 讀取 AD15 (例如: u1)");
    Serial.println("  u2        - MainUVC + 讀取 AD15 (例如: u2)");
    Serial.println("  51off     - 4051_OFF (例如: 51off)");
    Serial.println("  51on      - 4051_ON (例如: 51on)");
    Serial.println("  mcutemp   - MCU 溫度 (例如: mcutemp)");
    Serial.println("  flowon    - 開啟流量計監控 (例如: flowon)");
    Serial.println("  flowoff   - 關閉流量計監控 (例如: flowoff)");
    Serial.println("  flowXXXX  - 設定流量計計時器 (125-5000, 例如: flow250)");
  }
}

void mode4051funntion(uint16_t mode4051){
switch (mode4051){
    case 1:
      digitalWrite(CD4051S0, LOW);
      digitalWrite(CD4051S1, LOW);
      digitalWrite(CD4051S2, LOW);
      break;
    case 2:
      digitalWrite(CD4051S0, HIGH);
      digitalWrite(CD4051S1, LOW);
      digitalWrite(CD4051S2, LOW);
      break;
    case 3:
      digitalWrite(CD4051S0, LOW);
      digitalWrite(CD4051S1, HIGH);
      digitalWrite(CD4051S2, LOW);
      break;
    case 4:
      digitalWrite(CD4051S0, HIGH);
      digitalWrite(CD4051S1, HIGH);
      digitalWrite(CD4051S2, LOW);
      break;
    case 5:
      digitalWrite(CD4051S0, LOW);
      digitalWrite(CD4051S1, LOW);
      digitalWrite(CD4051S2, HIGH);
      break;
    case 6:
      digitalWrite(CD4051S0, HIGH);
      digitalWrite(CD4051S1, LOW);
      digitalWrite(CD4051S2, HIGH);
      break;
    case 7:
      digitalWrite(CD4051S0, LOW);
      digitalWrite(CD4051S1, HIGH);
      digitalWrite(CD4051S2, HIGH);
      break;
    case 8:
      digitalWrite(CD4051S0, HIGH);
      digitalWrite(CD4051S1, HIGH);
      digitalWrite(CD4051S2, HIGH);
      break;
    case 9:
      digitalWrite(CD4051DEN, HIGH);
      break;
    case 10:
      digitalWrite(CD4051DEN, LOW);
      break;
  }
}