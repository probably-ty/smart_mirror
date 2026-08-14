#include "network.h"

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <SD.h>
#include <TFT_eSPI.h>

#include "globals.h"

void downloadImage(String url, const char* filename)
{
    HTTPClient http;

    Serial.println("Downloading image:");
    Serial.println(url);

    //Show download on the screen
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(2);
    tft.setCursor(20, 80);
    tft.println("Downloading Resources...");

    tft.setCursor(20, 120);
    tft.println("0%");

    http.begin(url);

    int httpCode = http.GET();

    if (httpCode != HTTP_CODE_OK)
    {
        Serial.print("Image download failed: ");
        Serial.println(httpCode);

        http.end();
        return;
    }

    File file = SD.open(filename, FILE_WRITE);

    if (!file)
    {
        Serial.println("Could not open file for writing!");

        http.end();
        return;
    }

    WiFiClient* stream = http.getStreamPtr();

    uint8_t buffer[1024];

    int remaining = http.getSize();

    // keep track of download progress
    int totalSize = remaining;
    int lastPercent = -1;

    while (
        http.connected() &&
        (remaining > 0 || remaining == -1)
    )
    {
        size_t available = stream->available();

        if (available)
        {
            int bytesToRead = available;

            if (bytesToRead > sizeof(buffer))
                bytesToRead = sizeof(buffer);

            int bytesRead = stream->readBytes(buffer, bytesToRead);

            file.write(buffer, bytesRead);

            if (remaining > 0){
                remaining -= bytesRead;

                // Calculate download progress
                int downloaded = totalSize - remaining;
                int percent = (downloaded * 100) / totalSize;


                //Only update the display if the percentage has changed
                if (percent != lastPercent)
                {
                    lastPercent = percent;
                    // Serial.print("Download progress: ");
                    // Serial.print(percent);
                    // Serial.println("%");

                    tft.fillRect(20, 120, 100, 20, TFT_BLACK); // Clear the previous percentage
                    
                    tft.setCursor(20, 120);
                    tft.print(percent);
                    tft.print("%");

                    //Progress bar
                    int barWidth = 200; // Width of the progress bar
                    int progressWidth = (percent * barWidth) / 100; // Calculate the filled

                    tft.drawRect(20, 150, barWidth, 20, TFT_WHITE); // Draw the empty progress bar
                    tft.fillRect(20, 150, progressWidth, 16, TFT_GREEN); // Draw the filled progress bar
                }
            }
        }

        delay(1);
    }

    file.close();
    http.end();

    Serial.println("Image downloaded!");
}