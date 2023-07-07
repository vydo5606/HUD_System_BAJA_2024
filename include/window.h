#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>    
#include <Adafruit_ST7789.h> 
#include "Adafruit_ST77xx.h"

#include "displayUpTime.h"
#include "SPI_transfer.h"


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
    int window_id;   //each window has its ID
    void print_static_label();
    void print_static_label_1();
    void print_dynamic_label();
    void print_dynamic_label_1();
    
};
void setup_windows();




