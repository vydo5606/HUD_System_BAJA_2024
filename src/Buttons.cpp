   
/* 
The button's pressing time cannot be detected while being pressed.
The method is measuring the duration = releasing time - pressing time. 
*/
#include <Arduino.h>
#include "Buttons.h"
#include "Window.h"
#include "DisplayCustomization.h"

int flag_1_press;
int flag_2_press;
int flag_3_press;
int flag_4_press;
int flag_5_press;

// Buttons pins
const unsigned int button_1 = 2;
const unsigned int button_2 = 3;
const unsigned int button_3 = 30;
const unsigned int button_4 = 29;
const unsigned int button_5 = 28;

unsigned int debounce_default = 40; // Read the signal after 40ms

unsigned long press_time_short = 180;
unsigned long press_time_long = 250;

unsigned long press_time_1 = 0;
unsigned long release_time_1 = 0;
unsigned long duration_1 = 0;

unsigned long press_time_2 = 0;
unsigned long release_time_2 = 0;
unsigned long duration_2 = 0;

unsigned long press_time_3 = 0;
unsigned long release_time_3 = 0;
unsigned long duration_3 = 0;

unsigned long press_time_4 = 0;
unsigned long release_time_4 = 0;
unsigned long duration_4 = 0;

unsigned long press_time_5 = 0;
unsigned long release_time_5 = 0;
unsigned long duration_5 = 0;

String button_state_1;
String button_state_2;
String button_state_3;
String button_state_4;
String button_state_5;

short int c_button_state_1;
short int c_button_state_2;
short int c_button_state_3;
short int c_button_state_4;
short int c_button_state_5;

short int l_button_state_1 = HIGH; // INPUT_PULLUP so primary state is HIGH
short int l_button_state_2 = HIGH;
short int l_button_state_3 = LOW;
short int l_button_state_4 = LOW;
short int l_button_state_5 = LOW;

bool is_button_pressed_1 = true;
bool is_button_pressed_2 = true;
bool is_button_pressed_3 = true;
bool is_button_pressed_4 = true;
bool is_button_pressed_5 = true;

unsigned long button_d_time_1 = 0;
unsigned long button_d_time_2 = 0;
unsigned long button_d_time_3 = 0;
unsigned long button_d_time_4 = 0;
unsigned long button_d_time_5 = 0;

unsigned long get_button_state_1();
int get_button_state_2();

unsigned long type_press_button_3 ();
unsigned long type_press_button_4 ();
unsigned long type_press_button_5 ();

String command_button_1;
String command_button_2;
String command_button_3;
String command_button_4;
String command_button_5;

int test_1 = 0;

void io_state_buttons()
{
    pinMode(button_1, INPUT_PULLUP);
    pinMode(button_2, INPUT_PULLUP);
    pinMode(button_3, INPUT_PULLUP);
    pinMode(button_4, INPUT_PULLUP);
    pinMode(button_5, INPUT_PULLUP);
}

void debounce_button_1()
{
   c_button_state_1 = digitalRead(button_1);

    unsigned long b1_time = millis();
    if ( (b1_time - button_d_time_1) >= debounce_default)
    { 
        button_d_time_1 = b1_time;

        if (c_button_state_1 != l_button_state_1)
        {
            if(is_button_pressed_1)
            {
                press_time_1 = millis();
                is_button_pressed_1 = false;
            }
            else
            {
                release_time_1 = millis();
                duration_1 = get_button_state_1();
                is_button_pressed_1 = true;
            }
            l_button_state_1 = c_button_state_1;
        }
    }
}

unsigned long get_button_state_1()
{
    duration_1 = release_time_1 - press_time_1;

    if (duration_1 <= press_time_short)
    {
        Serial.println("Short press");
        flag_1_press = 0;
    }
    
    if (duration_1 >= press_time_long)
    {
        Serial.println("Long press");
        flag_1_press = 1;
    }

    return duration_1;
}

void debounce_button_2()
{
    c_button_state_2 = digitalRead(button_2);

    unsigned long b2_time = millis();
    if ( (b2_time - button_d_time_2) >= debounce_default)
    { 
        button_d_time_2 = b2_time;

        if (c_button_state_2 != l_button_state_2)
        {
            if(is_button_pressed_2)
            {
                press_time_2 = millis();
                is_button_pressed_2 = false;
            }
            else
            {
                release_time_2 = millis();
                duration_2 = get_button_state_2();
                is_button_pressed_2 = true;
            }
            l_button_state_2 = c_button_state_2;
        }
    }
}

int get_button_state_2()
{
        duration_2 = release_time_2 - press_time_2;

    if (duration_2 <= press_time_short)
    {
        flag_2_press = 0;
    }
    
    if (duration_2 >= press_time_long)
    {
        flag_2_press = 1;
    }

    return flag_2_press;
}

void debounce_button_3()
{
    c_button_state_3 = digitalRead(button_3);

    unsigned long b3_time = millis();
    if ( (b3_time - button_d_time_3) >= debounce_default)
    { 
        button_d_time_3 = b3_time;

        if (c_button_state_3 != l_button_state_3)
        {
            if(is_button_pressed_3)
            {
                press_time_3 = millis();
                is_button_pressed_3 = false;
            }
            else
            {
                release_time_3 = millis();
                is_button_pressed_3 = true;
            }
            l_button_state_3 = c_button_state_3;
        }
    }
}

unsigned long type_press_button_3()
{
    duration_3 = release_time_3 - press_time_3;
    
    if (duration_3 <= press_time_short)
    {
        flag_3_press = 0;
    }
    
    if (duration_3 >= press_time_long)
    {
        flag_3_press = 1;
    }

    return duration_3;
}

void debounce_button_4()
{
    c_button_state_4 = digitalRead(button_4);

    unsigned long b4_time = millis();
    if ( (b4_time - button_d_time_4) >= debounce_default)
    { 
        button_d_time_4 = b4_time;

        if (c_button_state_4 != l_button_state_4)
        {
            if(is_button_pressed_4)
            {
                press_time_4 = millis();
                is_button_pressed_4 = false;
            }
            else
            {
                release_time_4 = millis();
                is_button_pressed_4 = true;
            }
            l_button_state_4 = c_button_state_4;
        }
    }
}

unsigned long type_press_button_4()
{
    duration_4 = release_time_4 - press_time_4;

    if (duration_4 <= press_time_short)
    {
        flag_4_press = 0;
    }
    
    if (duration_4 >= press_time_long)
    {
        flag_4_press = 1;
    }

    return duration_4;
}

void debounce_button_5()
{
    c_button_state_5 = digitalRead(button_5);

    unsigned long b5_time = millis();
    if ( (b5_time - button_d_time_5) >= debounce_default)
    { 
        button_d_time_5 = b5_time;

        if (c_button_state_5 != l_button_state_5)
        {
            if(is_button_pressed_5)
            {
                press_time_5 = millis();
                is_button_pressed_5 = false;
            }
            else
            {
                release_time_5 = millis();
                is_button_pressed_5 = true;
            }
            l_button_state_5 = c_button_state_5;
        }
    }
}

unsigned long type_press_button_5()
{
    duration_5 = release_time_5 - press_time_5;

    if (duration_5 <= press_time_short)
    {
        flag_5_press = 0;
    }
    
    if (duration_5 >= press_time_long)
    {
        flag_5_press = 1;
    }

    return duration_5;
}

void update_buttons()
{
    debounce_button_1();
    debounce_button_2();
    debounce_button_3();
    debounce_button_4();
    debounce_button_5();
}

