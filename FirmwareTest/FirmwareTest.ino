
//中斷 需要的 include
#include <TimerOne.h> 

//ds18b20 需要的 include
#include <OneWire.h>
#include <DallasTemperature.h>

//腳位的定義
//////////////////////////////////////// DEFINE ////////////////////////////////////////
#define DS18B20_ONEWIRE  29

#define FLOWMETER  43

#define CD4051DEN  23
#define CD4051S0   47
#define CD4051S1   49
#define CD4051S2   51
//////////////////////////////////////// DEFINE ////////////////////////////////////////

//與PC連線的 字串測試
//////////////////////////////////////// Var ////////////////////////////////////////
String inputString;
int inputString1;
uint16_t usbValue = 1000; //閃爍週期 1000ms

//timer10us -> 1ms
uint16_t timer10us_1ms = 0;

//讀取ADC的測試 有VR 壓力計 電容式液體感測器
uint16_t delay_Time = 0;
uint16_t analogRead_Time,analogRead_Data0,analogRead_Data1,analogRead_Data2;
uint16_t analogRead_Data3;

//讀取ds18b20的測試
OneWire oneWire(DS18B20_ONEWIRE);
// Pass our oneWire reference to Dallas Temperature.
DallasTemperature sensors(&oneWire);
uint16_t ds18b20_Time = 0;

//4051通道選擇
uint16_t mode4051 = 0;

//流量計測試
uint32_t flowMaterCnt = 0;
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
  if(delay_Time < 65534) delay_Time++;
  if(analogRead_Time < 65534) analogRead_Time++;
  if(ds18b20_Time < 65534) ds18b20_Time++;
}
// 
// the loop function runs over and over again forever
void loop() {

  if (Serial.available()) {
    inputString = Serial.readStringUntil('\n'); // 讀取直到換行
    inputString.trim(); // 移除前後空白
    Serial.print("您輸入了: ");
    Serial.println(inputString);
    inputString1 = inputString.toInt();
    if(inputString1 == 0){
      Serial.println("您輸入的值為0,或請直接輸入小於65535的數字");
    }else{
      Serial.println(inputString1);
      if(inputString1 < 11){
        if(inputString1 == 9){
          Serial.println("關閉所有通道,指令:");
        }else if(inputString1 == 10){
          Serial.println("打開所有通道,指令:");
        }else{
          Serial.println("所選的通道:");
        }
        mode4051 = inputString1;
      } else if(inputString1 < 65535){
        Serial.print("LED閃爍時序T:");
        usbValue = inputString1;
      }
      Serial.println(inputString1);
    }
  }
  if(analogRead_Time > 1000){
      analogRead_Data0 = analogRead(PIN_A0);
      Serial.print("A0:");
      Serial.println(analogRead_Data0);
      
      analogRead_Data1 = analogRead(PIN_A1);
      Serial.print("A1:");
      Serial.println(analogRead_Data1);

      analogRead_Data2 = analogRead(PIN_A2);
      // float weight = ((float)analogRead_Data2/1023)*5;
      Serial.print("A2:");
      // Serial.print("Pressure_ADC2:");
      Serial.println(analogRead_Data2);
      // Serial.print("       ");
      // Serial.print("Weight:");
      // Serial.println(weight);

      //       analogRead_Data3 = analogRead(PIN_A3);
      // Serial.print(",A3:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A4);
      // Serial.print(",A4:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A5);
      // Serial.print(",A5:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A6);
      // Serial.print(",A6:");
      // Serial.print(analogRead_Data3);
            analogRead_Data3 = analogRead(PIN_A7);
      Serial.print(",A7:");
      Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A8);
      // Serial.print(",A8:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A9);
      // Serial.print(",A9:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A10);
      // Serial.print(",A10:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A11);
      // Serial.print(",A11:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A12);
      // Serial.print(",A12:");
      // Serial.print(analogRead_Data3);
            analogRead_Data3 = analogRead(PIN_A13);
      Serial.print(",A13:");
      Serial.println(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A14);
      // Serial.print(",A14:");
      // Serial.print(analogRead_Data3);
      //       analogRead_Data3 = analogRead(PIN_A15);
      // Serial.print(",A15:");
      // Serial.println(analogRead_Data3);
      analogRead_Time = 0;
  }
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

  if(ds18b20_Time < 10){
      sensors.requestTemperatures(); // Send the command to get temperatures
      ds18b20_Time = 10;
  }else if(ds18b20_Time > 1010){
    float tempC = sensors.getTempCByIndex(0);
    if (tempC != DEVICE_DISCONNECTED_C)
    {
      Serial.print("Temperature is: ");
      Serial.println(tempC);
    }
    else
    {
      Serial.println("Error: Could not read temperature data");
    }
    ds18b20_Time = 0;
  }

  // turn the ledPin on 
  // 流量計測試
  if( delay_Time < (usbValue >> 1)){
    digitalWrite(LED_BUILTIN, HIGH);
    digitalWrite(FLOWMETER, HIGH);
    if(flowMaterCnt < 0xFFFFFFF0) flowMaterCnt++;
  } 
  else if( delay_Time < usbValue){
    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(FLOWMETER, LOW);
  }
  else delay_Time = 0;

}

void testModeSwitch (){

}
