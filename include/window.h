#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>    
#include <Adafruit_ST7789.h> 
#include "Adafruit_ST77xx.h"

#include "displayUpTime.h"
#include "SPI_transfer.h"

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
    TextBox rows[8]; //number start with 1 but when declaring an array start with 0
    unsigned int window_id;   //each window has its ID
    WindowFormat window_format;
    
    void print_static_label_big();// Print out the static label for screen 1
    void print_static_label_small();  // Print out the static label from screen 2 to 5
    void print_dynamic_label_big();// Print out the dynamic label for screen 1
    void print_dynamic_label_small();// Print out the dynamic label from screen 2 to 5
    
};

// void setup_windows(Window window);  /*Combine the set up of the 5 windows(window id, static labels,
                            // dynamic labels, rows' id info*/
void setup_window_1(Window& window);
void setup_window_2(Window& window);
void setup_window_3(Window& window);
void setup_window_4(Window& window);
void setup_window_5(Window& window);




                        




