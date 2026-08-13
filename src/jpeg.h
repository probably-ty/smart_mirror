#ifndef JPEG_H
#define JPEG_H

#include <Arduino.h>

bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap);

void displayJPEG(const char *filename);

#endif // JPEG_H