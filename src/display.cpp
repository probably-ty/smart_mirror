#include "display.h"
#include "globals.h"
#include "jpeg.h"

void displayItem(int eventNumber)
{
    tft.fillScreen(TFT_BLACK);

    // Time
    tft.setTextSize(2);
    tft.setCursor(0, 20);
    tft.println(schedInfo.at(eventNumber).time);

    // League name
    tft.setTextSize(3);
    tft.setCursor(0, 70);
    tft.println(schedInfo.at(eventNumber).league);

    // Event name
    tft.setTextSize(2);
    tft.setCursor(0, 150);
    tft.println(schedInfo.at(eventNumber).event);
}


void displayNewItem(int eventNumber)
{
    tft.fillScreen(TFT_BLACK);

    // Time
    tft.setTextSize(2);
    tft.setCursor(0, 20);
    tft.println(schedInfo.at(eventNumber).time);

    displayJPEG(schedInfo.at(eventNumber).img.c_str());
}


void displayText(String value)
{
    tft.println(value);
}