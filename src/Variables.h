
// REPORTING_PERIOD_MS and recoder variable
#define REPORTING_PERIOD_MS 5000

// DS18B20 wire form variable waterproof
float bodytemp_w = 0.0;

const int numSamples = 250; // Number of samples for temperature and heart rate
int BPM_Av = 0;
int SpO2_Av = 0;
// MAX30100 oxgen and heart rate variables
double BPM, SpO2;
double lBPM, lSpO2;

double sumBPM = 0;
double sumSpO2 = 0;



// Insert your network credentials
#define WIFI_SSID "REPLACE_WITH_YOUR_SSID"
#define WIFI_PASSWORD "REPLACE_WITH_YOUR_PASSWORD"

// Insert Firebase project API Key
#define API_KEY "YOUR_FIREBASE_API_KEY"

// Insert Authorized Email and Corresponding Password
#define USER_EMAIL "YOUR_USER_EMAIL"
#define USER_PASSWORD "YOUR_PASSWORD"

// Insert RTDB URLefine the RTDB URL
#define DATABASE_URL "YOUR_DATABASE_URL"

// Define Firebase objects
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// Variable to save USER UID
String uid;
// Database Strings
String BPM_SpO2 ;

String _BPM ;
String _SpO2 ;
String _Temp ;
// Database main path (to be updated in setup with the user UID)
String databasePath;
// Database child nodes
String tempPath = "/temperature";
String BPMPath = "/BPM";
String Sp02Path = "/SpO2";
String timePath = "/timestamp";

// Timer variables (send new readings every three minutes)
unsigned long sendDataPrevMillis = 0;
unsigned long timerDelay_T = 30000;

// Parent Node (to be updated in every loop)
String parentPath;

int timestamp;
FirebaseJson json;

const char* ntpServer = "pool.ntp.org";

// Screen Preporties
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define OLED_RESET -1    // Reset pin # (or -1 if sharing Arduino reset pin)

// the following variables are unsigned longs because the time, measured in
// milliseconds, will quickly become a bigger number than can be stored in an int.
unsigned long lastTime = 0;
// Timer set to 10 minutes (600000)
// unsigned long timerDelay = 600000;
// Set timer to 5 seconds (5000)
unsigned long timerDelay = 1000;

// address of dalles temp
const uint8_t tempadd[8] = {0x28, 0xCF, 0x4C, 0x80, 0xE3, 0xE1, 0x3C, 0x3B};

/*
************************************************* Codes meaning what at http request

is not established : -1

OK : 200

CREATED : 201

Accepted : 202

Partial Information : 203

No Response : 204

Bad request : 400

Unauthorized : 401

PaymentRequired : 402

Forbidden : 403

Not found : 404

Internal Error : 500

Not implemented : 501

Service temporarily overloaded : 502 (TO BE DISCUSSED)

Gateway timeout : 503 (TO BE DISCUSSED)

Moved : 301

Found : 302

Method : 303

Not Modified : 304

*/