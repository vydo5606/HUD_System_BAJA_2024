   
/* 
The button's pressing time cannot be detected while being pressed.
The method is measuring the duration = releasing time - pressing time. 
*/
#include <Arduino.h>
#include "Buttons.h"
#include "Window.h"
#include "DisplayCustomization.h"

// Buttons pins
const unsigned int BUTTON_1_PIN = 2;
const unsigned int BUTTON_2_PIN = 3;
const unsigned int BUTTON_3_PIN = 30;
const unsigned int BUTTON_4_PIN = 29;
const unsigned int BUTTON_5_PIN = 28;

unsigned int flag_press[5];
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

unsigned int get_button_state(unsigned long pre_time, unsigned long rel_time, unsigned int flag);

void io_state_buttons()
{
    pinMode(BUTTON_1_PIN, INPUT_PULLUP);
    pinMode(BUTTON_2_PIN, INPUT_PULLUP);
    pinMode(BUTTON_3_PIN, INPUT_PULLUP);
    pinMode(BUTTON_4_PIN, INPUT_PULLUP);
    pinMode(BUTTON_5_PIN, INPUT_PULLUP);
}

unsigned int get_button_state(unsigned long pre_time, unsigned long rel_time, unsigned int flag)
{
    unsigned long time;
    time = rel_time - pre_time;

    if (time <= press_time_short)
    {
        flag = 0;
    }

    if (time >= press_time_long)
    {
        flag = 1;
    }
            Serial.println(flag);
    return flag;
}

void debounce_BUTTON_1_PIN()
{
   c_button_state[0] = digitalRead(BUTTON_1_PIN);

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
                flag_press[0] = get_button_state(press_time[0], release_time[0], flag_press[0]);
                is_button_pressed[0] = true;
            }
            l_button_state[0] = c_button_state[0];
        }
    }
}

void debounce_BUTTON_2_PIN()
{
    c_button_state[1] = digitalRead(BUTTON_2_PIN);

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
                flag_press[1] = get_button_state(press_time[1], release_time[1], flag_press[1]);
                is_button_pressed[1] = true;
            }
            l_button_state[1] = c_button_state[1];
        }
    }
}

void debounce_BUTTON_3_PIN()
{
    c_button_state[2] = digitalRead(BUTTON_3_PIN);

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
                flag_press[2] = get_button_state(press_time[2], release_time[2], flag_press[2]);
                is_button_pressed[2] = true;
            }
            l_button_state[2] = c_button_state[2];
        }
    }
}

void debounce_BUTTON_4_PIN()
{
    c_button_state[3] = digitalRead(BUTTON_4_PIN);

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
                flag_press[3] = get_button_state(press_time[3], release_time[3], flag_press[3]);
                is_button_pressed[3] = true;
            }
            l_button_state[3] = c_button_state[3];
        }
    }
}

void debounce_BUTTON_5_PIN()
{
    c_button_state[4] = digitalRead(BUTTON_5_PIN);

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
                flag_press[4] = get_button_state(press_time[4], release_time[4], flag_press[4]);
                is_button_pressed[4] = true;
            }
            l_button_state[4] = c_button_state[4];
        }
    }
}

void update_buttons()
{
    debounce_BUTTON_1_PIN();
    debounce_BUTTON_2_PIN();
    debounce_BUTTON_3_PIN();
    debounce_BUTTON_4_PIN();
    debounce_BUTTON_5_PIN();
}