// Include necessary libraries
#include <Arduino.h>

#include <TFT_eSPI.h>
#include <TJpg_Decoder.h>

#include <WiFi.h>
#include <SD.h>
#include <SPI.h>

#include "globals.h"
#include "display.h"
#include "jpeg.h"
#include "api.h"
#include "network.h"
#include "time_utils.h"

#include "webpage.h"
#include "WebServer.h"

WebServer server(80); // Create a web server object that listens on port 80

void handleRoot() {
  server.send(200, "text/html", webpage); // Send the HTML page to the client
}

void handleUpdate() {
  // Handle update schedule logic here
}

void handleClear() {
  // Handle clear schedule logic here
}

void setup() {
  Serial.begin(115200);

  delay(1000);

  Serial.println(F("\n\nTesting ILI9341 Display and SD Card..."));

  // =========================
  // DISPLAY
  // =========================

  tft.init();

  TJpgDec.setJpgScale(4);
  TJpgDec.setSwapBytes(true);
  TJpgDec.setCallback(tft_output);

  tft.setRotation(1);
  tft.invertDisplay(true);

  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);

  tft.setCursor(0, 0);

  tft.println("Hello World!");
  tft.println("Display OK.");

  Serial.println("Display initialized.");

  

  // =========================
  // SD CARD
  // =========================

    pinMode(SD_CS, OUTPUT);

    digitalWrite(SD_CS, HIGH);

    if (!SD.begin(SD_CS))
    {
        Serial.println("SD card error!");
        return;
    }

    Serial.println("SD card works.");


    // =========================
    // WIFI
    // =========================

    WiFi.begin(ssid,password);

    Serial.print("Connecting to Wi-Fi");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);

        Serial.print(".");
    }

    Serial.println("\nConnected to Wi-Fi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    // =========================
    // WEB SERVER
    // =========================

    server.on("/", handleRoot); // Define the root URL handler

    server.begin(); // Start the web server


    // =========================
    // TIME
    // =========================

    syncTime();    



    // =========================
    // START PROGRAM
    // =========================

    tft.println("Current date: ");
    tft.println(output);

    tft.fillScreen(TFT_BLACK);

    startMillis = millis();

    getScheduleData();

    // Make sure we actually received events
    if (schedInfo.size() > 0)
    {
        displayNewItem(displayedEvent);
    }

    starThirtySecTimer = millis();


}

void loop() {

  server.handleClient(); // Handle incoming client requests

  currentMillis = millis(); // Get the current time
  currenThirtySecTimer = millis();

  //Check the time once every hour
  if (currentMillis - startMillis >= hourDelay) {

    // Restart the timer
    startMillis = currentMillis; // Reset the timer

    //Getting the time
    currentTime = time(NULL);
    localtime_r(&currentTime, &currentTimeInfo);

    if (currentTimeInfo.tm_hour == 1)
    {
      for (int i = 0; i < schedInfo.size(); i++)
      {
        SD.remove(schedInfo.at(i).img.c_str()); // Remove the image file from SD card
      }
      schedInfo.clear(); // Clear the vector
      syncTime(); // Sync the time agains
      getScheduleData();
    }
    
  } 

  if (currenThirtySecTimer - starThirtySecTimer >= thirtySecDelay)
  {
    starThirtySecTimer = currenThirtySecTimer; //restart timer

    if (displayedEvent >= schedInfo.size() - 1)
    {
      displayedEvent = 0;
    }
    else{
      displayedEvent++;
    }
    displayNewItem(displayedEvent);
    
  }
  
}

