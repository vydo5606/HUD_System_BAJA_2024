#pragma once
#include "SPI_transfer.h"
#include <Adafruit_ST7789.h> 
const uint16_t  NAVY               = 0x000F;
const uint16_t  COLOR_BLACK        = 0x0000;
const uint16_t  COLOR_BLUE         = 0x001F;
const uint16_t  COLOR_RED          = 0xF800;
const uint16_t  COLOR_GREEN        = 0x07E0;
const uint16_t  COLOR_CYAN         = 0x07FF;
const uint16_t  COLOR_MAGENTA      = 0xF81F;
const uint16_t  COLOR_YELLOW       = 0xFFE0;
const uint16_t  COLOR_WHITE        = 0xFFFF; //uint: unsigned integer 16 bit (no negative)

extern uint16_t        Display_Text_Color;         
extern uint16_t        Display_Backround_Color;

extern Adafruit_ST7789 tft; //define type: Adafruit...

void displayUpTime();//display the time that the screen is on
