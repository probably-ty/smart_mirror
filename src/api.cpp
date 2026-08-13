#include "api.h"

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SD.h>
#include <vector>

#include "globals.h"
#include "time_utils.h"
#include "network.h"


void getScheduleData()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi not connected.");
        return;
    }

    HTTPClient http;

    endpoint = BaseUrl + output;

    Serial.print("Requesting URL: ");
    Serial.println(endpoint);

    http.begin(endpoint);

    int httpResponseCode = http.GET();

    if (httpResponseCode > 0)
    {
        // Get JSON
        String jsonData = http.getString();

        Serial.println(jsonData);

        // Parse JSON
        JsonDocument doc;

        DeserializationError error =
            deserializeJson(doc, jsonData);

        if (error)
        {
            Serial.print("JSON parsing failed: ");
            Serial.println(error.c_str());

            http.end();
            return;
        }

        JsonArray events =
            doc["events"].as<JsonArray>();

        // Extract schedule data
        for (size_t i = 0; i < events.size(); i++)
        {
            JsonObject event = events[i];

            scheduleInformation temp;

            temp.event =
                event["strEvent"].as<String>();

            temp.league =
                event["strLeague"].as<String>();

            String eventTimeStr =
                event["strTimestamp"].as<String>();

            temp.time =
                formatScheduleTime(eventTimeStr);

            temp.imageUrl =
                event["strThumb"].as<String>();

            // Download image
            String imageFilename =
                "/event_" + String(i) + ".jpg";

            downloadImage(
                temp.imageUrl,
                imageFilename.c_str()
            );

            temp.img = imageFilename;

            schedInfo.push_back(temp);
        }

        // Print events
        for (size_t i = 0; i < schedInfo.size(); i++)
        {
            Serial.println(
                schedInfo.at(i).event
            );
        }
    }
    else
    {
        Serial.print("Error on HTTP request: ");
        Serial.println(httpResponseCode);
    }

    http.end();
}