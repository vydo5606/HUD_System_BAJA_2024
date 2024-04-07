   
/* 
The button's pressing time cannot be detected while being pressed.
The method is measuring the duration = releasing time - pressing time. 
*/
#include <Arduino.h>
#include "Buttons.h"
#include "Window.h"
#include "DisplayCustomization.h"

// Buttons pins
const unsigned int button_1 = 2;
const unsigned int button_2 = 3;
const unsigned int button_3 = 30;
const unsigned int button_4 = 29;
const unsigned int button_5 = 28;

unsigned int flag_press[5] = {0};
unsigned int debounce_default = 40; // Read the signal after 40ms
unsigned int c_button_state[5];
unsigned int l_button_state[5] = {HIGH}; // INPUT_PULLUP so primary state is HIGH

unsigned long press_time_short = 180;
unsigned long press_time_long = 250;
unsigned long press_time[5] = {0};
unsigned long release_time[5] = {0};
unsigned long duration[5] = {0};
unsigned long button_d_time[5] = {0};

bool is_button_pressed[5] = {true};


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
   c_button_state[0] = digitalRead(button_1);

    unsigned long b1_time = millis();
    if ( (b1_time - button_d_time[0]) >= debounce_default)
    { 
        button_d_time[0] = b1_time;

        if (c_button_state[0] != l_button_state[0])
        {
            if(is_button_pressed[0])
            {
                press_time[0] = millis();
                is_button_pressed[0] = false;
            }
            else
            {
                release_time[0] = millis();
                get_button_state_1();
                is_button_pressed[0] = true;
            }
            l_button_state[0] = c_button_state[0];
        }
    }
}

void get_button_state_1()
{
    duration[0] = release_time[0] - press_time[0];

    if (duration[0] <= press_time_short)
    {
        flag_press[0] = 0;
    }
    
    if (duration[0] >= press_time_long)
    {
        flag_press[0] = 1;
    }
}

void debounce_button_2()
{
    c_button_state[1] = digitalRead(button_2);

    unsigned long b2_time = millis();
    if ( (b2_time - button_d_time[1]) >= debounce_default)
    { 
        button_d_time[1] = b2_time;

        if (c_button_state[1] != l_button_state[1])
        {
            if(is_button_pressed[1])
            {
                press_time[1] = millis();
                is_button_pressed[1] = false;
            }
            else
            {
                release_time[1] = millis();
                get_button_state_2();
                is_button_pressed[1] = true;
            }
            l_button_state[1] = c_button_state[1];
        }
    }
}

void get_button_state_2()
{
    duration[1] = release_time[1] - press_time[1];

    if (duration[1] <= press_time_short)
    {
        flag_press[1] = 0;
    }
    
    if (duration[1] >= press_time_long)
    {
        flag_press[1] = 1;
    }
}

void debounce_button_3()
{
    c_button_state[2] = digitalRead(button_3);

    unsigned long b3_time = millis();
    if ( (b3_time - button_d_time[2]) >= debounce_default)
    { 
        button_d_time[2] = b3_time;

        if (c_button_state[2] != l_button_state[2])
        {
            if(is_button_pressed[2])
            {
                press_time[2] = millis();
                is_button_pressed[2] = false;
            }
            else
            {
                release_time[2] = millis();
                get_button_state_3();
                is_button_pressed[2] = true;
            }
            l_button_state[2] = c_button_state[2];
        }
    }
}

void get_button_state_3()
{
    duration[2] = release_time[2] - press_time[2];
    
    if (duration[2] <= press_time_short)
    {
        flag_press[2] = 0;
    }
    
    if (duration[2] >= press_time_long)
    {
        flag_press[2] = 1;
    }
}

void debounce_button_4()
{
    c_button_state[3] = digitalRead(button_4);

    unsigned long b4_time = millis();
    if ( (b4_time - button_d_time[3]) >= debounce_default)
    { 
        button_d_time[3] = b4_time;

        if (c_button_state[3] != l_button_state[3])
        {
            if(is_button_pressed[3])
            {
                press_time[3] = millis();
                is_button_pressed[3] = false;
            }
            else
            {
                release_time[3] = millis();
                get_button_state_4();
                is_button_pressed[3] = true;
            }
            l_button_state[3] = c_button_state[3];
        }
    }
}

void get_button_state_4()
{
    duration[3] = release_time[3] - press_time[3];

    if (duration[3] <= press_time_short)
    {
        flag_press[3] = 0;
    }
    
    if (duration[3] >= press_time_long)
    {
        flag_press[3] = 1;
    }
}

void debounce_button_5()
{
    c_button_state[4] = digitalRead(button_5);

    unsigned long b5_time = millis();
    if ( (b5_time - button_d_time[4]) >= debounce_default)
    { 
        button_d_time[4] = b5_time;

        if (c_button_state[4] != l_button_state[4])
        {
            if(is_button_pressed[4])
            {
                press_time[4] = millis();
                is_button_pressed[4] = false;
            }
            else
            {
                release_time[4] = millis();
                get_button_state_5();
                is_button_pressed[4] = true;
            }
            l_button_state[4] = c_button_state[4];
        }
    }
}

void get_button_state_5()
{
    duration[4] = release_time[4] - press_time[4];

    if (duration[4] <= press_time_short)
    {
        flag_press[4] = 0;
    }
    
    if (duration[4] >= press_time_long)
    {
        flag_press[4] = 1;
    }
}

void update_buttons()
{
    debounce_button_1();
    debounce_button_2();
    debounce_button_3();
    debounce_button_4();
    debounce_button_5();
}