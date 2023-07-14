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
    void print_static_label();  //print out the static label from screen 2 to 5
    void print_static_label_1();//print out the static label for screen 1
    void print_dynamic_label();//print out the dynamic label from screen 2 to 5
    void print_dynamic_label_1();//print out the dynamic label for screen 1
    
};

void setup_windows();  /*combine the set up of the 5 windows(window id, static labels,
                        dynamic labels, rows' id info*/
                        




