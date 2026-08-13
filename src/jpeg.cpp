#include "jpeg.h"

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <TJpg_Decoder.h>
#include <SD.h>

#include "globals.h"


bool tft_output(
    int16_t x,
    int16_t y,
    uint16_t w,
    uint16_t h,
    uint16_t* bitmap
)
{
    // Stop drawing if the image goes off the screen
    if (y >= tft.height())
        return 0;

    tft.pushImage(x, y, w, h, bitmap);

    return 1;
}


void displayJPEG(const char* filename)
{
    File jpegFile = SD.open(filename, FILE_READ);

    if (!jpegFile)
    {
        Serial.println("Failed to open JPEG!");
        return;
    }

    Serial.print("File size: ");
    Serial.println(jpegFile.size());

    jpegFile.close();

    Serial.println("Drawing JPEG...");

    uint16_t rc = TJpgDec.drawSdJpg(0, 50, filename); // Draw the JPEG image at coordinates (0, 50)

    if (rc == 0)
    {
        Serial.println("JPEG displayed!");
    }
    else
    {
        Serial.print("JPEG draw failed. Error code: ");
        Serial.println(rc);
    }
}