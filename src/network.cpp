#include "network.h"

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <SD.h>

void downloadImage(String url, const char* filename)
{
    HTTPClient http;

    Serial.println("Downloading image:");
    Serial.println(url);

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

            int bytesRead =
                stream->readBytes(buffer, bytesToRead);

            file.write(buffer, bytesRead);

            if (remaining > 0)
                remaining -= bytesRead;
        }

        delay(1);
    }

    file.close();
    http.end();

    Serial.println("Image downloaded!");
}