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
  // TEST SD FILE
  // =========================

    File file = SD.open("/test/testfile.txt");

    if (!file)
    {
        Serial.println("Failed to open test.txt");
    }
    else
    {
      Serial.println("Contents of test.txt:");

      while (file.available())
      {
        Serial.write(file.read());
      }

      file.close();

      Serial.println("\nDone reading file.");
    }



    // =========================
    // TEST JPEG
    // =========================

    displayJPEG("/test/test.jpg");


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


    // =========================
    // TIME
    // =========================

    syncTime();    


    // =========================
    // TEST IMAGE DOWNLOAD
    // =========================

    String imageURL ="https://www.thesportsdb.com/images/media/event/thumb/g1wdfv1784759802.jpg";

    downloadImage(imageURL,"/event.jpg");

    displayJPEG("/event.jpg");

    SD.remove("/event.jpg");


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

