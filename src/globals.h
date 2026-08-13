#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <vector>
#include <time.h>

using namespace std;

#define SD_CS 15

// WiFi
extern const char* ssid;
extern const char* password;

// TFT
extern TFT_eSPI tft;

// API
extern String BaseUrl;
extern String endpoint;

// Time
extern time_t currentTime;
extern struct tm currentTimeInfo;
extern char ReadableCurrentTime[50];
extern char output[50];

// Timers
extern unsigned long startMillis;
extern unsigned long currentMillis;

extern unsigned long starThirtySecTimer;
extern unsigned long currenThirtySecTimer;

extern unsigned long thirtySecDelay;
extern unsigned long hourDelay;

// Display
extern int displayedEvent;

// Schedule structure
struct scheduleInformation
{
    String event;
    String time;
    String league;
    String imageUrl;
    String img;
};

extern vector<scheduleInformation> schedInfo;

#endif