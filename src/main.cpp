#include <Arduino.h>
#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <FirebaseESP32.h>
#include <WiFi.h>
#include "FS.h"
#include <LittleFS.h>
#include "time.h"
#include "Pins.h"
#include "Variables.h"
#include "Functions.h"

// Provide the token generation process info.
#include <addons/TokenHelper.h>

// Provide the RTDB payload printing info and other helper functions.
#include <addons/RTDBHelper.h>

// class for max30100
PulseOximeter pox;
// waterproof DS18B20 class
OneWire oneWire(DS18B20_N);
DallasTemperature sensors(&oneWire);
// OLED 128*64 class
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void onBeatDetected()
{
  Serial.println("Beat Detected!");
}

void setup()
{

  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  // begin DS18B20 waterproof sensor
  sensors.begin();

  // Starting OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }
  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  // Initializing max30100
  Serial.print("Initializing Pulse Oximeter..");
  if (!pox.begin())
  {
    Serial.println("FAILED");
    for (;;)
      delay(50);
  }
  else
  {
    Serial.println("SUCCESS");
    pox.setOnBeatDetectedCallback(onBeatDetected);
  }
  pox.setIRLedCurrent(MAX30100_LED_CURR_24MA);

  initWiFi();
  configTime(0, 0, ntpServer);

  // Assign the api key (required)
  config.api_key = API_KEY;

  // Assign the user sign in credentials
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  // Assign the RTDB URL (required)
  config.database_url = DATABASE_URL;

  Firebase.reconnectWiFi(true);
  fbdo.setResponseSize(4096);

  // Assign the callback function for the long running token generation task */
  config.token_status_callback = tokenStatusCallback; //see addons/TokenHelper.h

  // Assign the maximum retry of token generation
  config.max_token_generation_retry = 5;

  // Initialize the library with the Firebase authen and config
  Firebase.begin(&config, &auth);

  // Getting the user UID might take a few seconds
  Serial.println("Getting User UID");
  while ((auth.token.uid) == "") {
    Serial.print('.');
    delay(1000);
  }
  // Print user UID
  uid = auth.token.uid.c_str();
  Serial.print("User UID: ");
  Serial.println(uid);

  // Update database path
  databasePath = "/UsersData/";
  databasePath += uid;
  databasePath += "/readings";


}

void loop()
{                               // Heart rate sampling
  Wire.beginTransmission(0x57); // Address of MAX30100 sensor
  Wire.write(0x00);             // Register to read sensor data
  Wire.endTransmission(false);  // Keep the connection alive
  Wire.requestFrom(0x57, 16);	  // Request 6 bytes of data
	if (Wire.available() == 16)
	{
		for (int i = 0; i < numSamples; i++) {
			pox.update();
			lBPM = pox.getHeartRate();
			lSpO2 = pox.getSpO2();
			if (lBPM != 0 && lBPM <= 100){
				sumBPM += lBPM;
        BPM_Av ++;
        }
			if (lSpO2 != 0 && lSpO2 <= 100){
				sumSpO2 += lSpO2;
        SpO2_Av ++;
        }
		}
    if (BPM_Av != 0)
    {
		BPM = sumBPM / BPM_Av;
    BPM_Av = 0;
    }
    if (SpO2_Av != 0)
    {
      /* code */
		SpO2 = sumSpO2 / SpO2_Av;
    SpO2_Av = 0;
    }
		sumBPM = 0;
		sumSpO2 = 0;
    BPM_SpO2 =String(BPM);
    BPM_SpO2 += " " ;
    BPM_SpO2 +=String(SpO2);
    
    Serial.println(BPM_SpO2);
	}
  sensors.setWaitForConversion(false);
  sensors.requestTemperatures();
  sensors.setWaitForConversion(true);
  bodytemp_w = sensors.getTempC(tempadd);

  _BPM = "Heart rate: ";
  _BPM += String(BPM);
  _BPM += " bpm";
  _SpO2 = "SpO2: " ;
  _SpO2 += String(SpO2);
  _SpO2 += " %";

  _Temp = "Temp: " ;
  _Temp += String(bodytemp_w);
  _Temp += " C";
  
  if ((millis() - lastTime) > REPORTING_PERIOD_MS)
	{
		display.clearDisplay();
		display.setTextSize(1);
		display.setTextColor(SSD1306_WHITE);
		display.setCursor(0, 0);
		display.println(_BPM);
		display.setCursor(0, 8);
		display.println(_SpO2);
		display.setCursor(0, 16);
		display.println(_Temp);
		display.display();
    lastTime = millis();
	}
  
  if (Firebase.ready() && (millis() - sendDataPrevMillis > timerDelay_T || sendDataPrevMillis == 0)){
    sendDataPrevMillis = millis();

    //Get current timestamp
    timestamp = getTime();
    Serial.print ("time: ");
    Serial.println (timestamp);

    parentPath= databasePath;
    parentPath+= "/" ;
    parentPath+= String(timestamp);

    json.set(tempPath.c_str(), String(bodytemp_w));
    json.set(BPMPath.c_str(), String(BPM));
    json.set(Sp02Path.c_str(), String(SpO2));
    json.set(timePath, String(timestamp));
    Serial.printf("Set json... %s\n", Firebase.set(fbdo, parentPath.c_str(), json) ? "ok" : fbdo.errorReason().c_str());
  }

}