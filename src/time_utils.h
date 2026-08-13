#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <Arduino.h>

String formatScheduleTime(String& timeStr);

void syncTime();

#endif // TIME_UTILS_H