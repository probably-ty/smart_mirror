#include "time_utils.h"

#include <Arduino.h>
#include <time.h>

#include "globals.h"


String formatScheduleTime(String& timeStr)
{
    struct tm event = {};

    sscanf(
        timeStr.c_str(),
        "%d-%d-%dT%d:%d:%d",
        &event.tm_year,
        &event.tm_mon,
        &event.tm_mday,
        &event.tm_hour,
        &event.tm_min,
        &event.tm_sec
    );

    event.tm_year -= 1900;
    event.tm_mon -= 1;

    // Store current timezone
    char oldTZ[50] = {0};

    const char* currentTZ = getenv("TZ");

    if (currentTZ != nullptr)
    {
        strcpy(oldTZ, currentTZ);
    }

    // Temporarily set timezone to UTC
    setenv("TZ", "UTC0", 1);
    tzset();

    // Convert to time_t
    time_t eventTime = mktime(&event);

    // Restore original timezone
    setenv("TZ", oldTZ, 1);
    tzset();

    // Convert to local time
    struct tm local;

    localtime_r(&eventTime, &local);

    // Format HH:MM
    char buffer[6];

    strftime(
        buffer,
        sizeof(buffer),
        "%H:%M",
        &local
    );

    return String(buffer);
}


void syncTime()
{
    configTzTime(
        "CST-8",
        "pool.ntp.org",
        "time.nist.gov"
    );

    Serial.println("Waiting for time synchronization...");

    struct tm t;

    while (!getLocalTime(&t))
    {
        Serial.println("waiting...");
        delay(1000);
    }

    Serial.println("Time synchronized.");

    strftime(
        output,
        50,
        "%Y-%m-%d",
        &t
    );

    Serial.print("Current date: ");
    Serial.println(output);
}