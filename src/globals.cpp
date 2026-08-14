#include "globals.h"
#include "secrets.h"

// WiFi
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// TFT
TFT_eSPI tft = TFT_eSPI();

// API
String BaseUrl =
    "https://www.thesportsdb.com/api/v1/json/123/eventsday.php?d=";

String endpoint = BaseUrl;

// Time
time_t currentTime;
struct tm currentTimeInfo;
char ReadableCurrentTime[50];
char output[50];

// Timers
unsigned long startMillis = 0;
unsigned long currentMillis = 0;

unsigned long starThirtySecTimer = 0;
unsigned long currenThirtySecTimer = 0;

unsigned long thirtySecDelay = 30000;
unsigned long hourDelay = 3600000; //1 hour in milliseconds

// Display
int displayedEvent = 0;

// Schedule
vector<scheduleInformation> schedInfo;