/*
 * Purpose: This is the header file for Window.cpp
 * The file defines the WindowFormat (BIG and SMALL) for window 1 (the format is different)
 * and other windows. Each window has 8 lines of data, each row has two types of label
 * (static and dynamic) and an ID for each line. The class Window is created for each
 * window. Each window has 8 "rows" of data, a window_id, a window_format (to decide what
 * format will be printed out) and 4 types of printing labels (2 for static, 2 for dynamics)
*/
#pragma once

#include <Adafruit_ST7789.h>

#include "DisplayUpTime.h"
#include "DisplayCustomization.h"

extern Adafruit_ST7789 tft; //define type: Adafruit...

enum class WindowFormat
{
    BIG,
    SMALL,
};

class TextBox
{
    public:
    String static_label;
    String dynamic_label;
    unsigned int id;

};

class Window 
{
    public:
    TextBox rows[8]; // Number start with 1 but when declaring an array start with 0
    unsigned int window_id;   // Each window has its ID
    WindowFormat window_format;
    void print_static_label_big();// Print out the static label for screen 1
    void print_static_label_small();  // Print out the static label from screen 2 to 5
    void print_dynamic_label_big();// Print out the dynamic label for screen 1
    void print_dynamic_label_small();// Print out the dynamic label from screen 2 to 5
};