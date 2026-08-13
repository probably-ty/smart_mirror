//this files contains the function to download an image from a URL and save it to the SPIFFS file system

#ifndef NETWORK_H
#define NETWORK_H

#include <Arduino.h>

void downloadImage(String url, const char* filename);

#endif // NETWORK_H