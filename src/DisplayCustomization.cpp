/*
 * Purpose: This file defines the tft object for the LCD and default text 
 * and backround color 
*/
#include <Adafruit_ST7789.h> 

#include "TransferSPI.h"
#include "DisplayCustomization.h"

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CHIP_SELECT, TFT_DATA_COMMAND, TFT_RESET);

uint16_t        Display_Text_Color         = COLOR_BLUE;
uint16_t        Display_Backround_Color    = COLOR_BLACK;