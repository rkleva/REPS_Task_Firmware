#ifndef HUB755_H
#define HUB755_H

// Your header file content goes here
#define PANEL_RES_X 64      // Number of pixels wide of each INDIVIDUAL panel module. 
#define PANEL_RES_Y 32     // Number of pixels tall of each INDIVIDUAL panel module.
#define PANEL_CHAIN 1      // Total number of panels chained one to another

#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>





void formatEnergy(char* buf, size_t len, uint64_t wh);
#endif // HUB755_H