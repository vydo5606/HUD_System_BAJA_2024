/*
 * Purpose: This is the software to control the HUD controller for the LCD display.
 * The display will be used to show various metrics for the Baja car. The display has a 
 * 4 Hz refresh rate and changes the window for every 3 seconds. 
 * 
 * Written in Summer 2023
*/
#include <Adafruit_ST7789.h> 
#include <Arduino.h>

#include "TransferSPI.h"
#include "DisplayUpTime.h"
#include "Window.h"
#include "WindowManager.h"

#define SerialDebugging true
const int button_one = 32;
const int button_two = 33;

int button_state_one;
int button_state_two;

unsigned long p_time = 0;
unsigned long p_time_index = 0;
int test_index = 0;

WindowManager window_manager = WindowManager();

void setup() 
{
    #if (SerialDebugging)
        Serial.println();
    #endif
    delay(250);
    Serial.begin(9600);
    tft.init(240, 320);        
    tft.setSPISpeed(20000000);
    tft.setRotation(3);

    tft.setFont();
    tft.fillScreen(Display_Backround_Color);
    tft.setTextColor(Display_Text_Color);
    
    tft.invertDisplay(false);//GOOD JOB JEREMY

    //Show the screen is in IDLE Mode
    tft.setTextSize(3);
    tft.setCursor(100,110);
    tft.setTextColor(COLOR_WHITE);
    tft.println("IDLE Mode");
    delay(1000);
    tft.fillScreen(COLOR_BLACK);
    tft.setTextSize(2);
    tft.setTextColor(COLOR_CYAN);

    pinMode(button_one, INPUT);
    pinMode(button_two, INPUT);
}

void loop() 
{   
    button_state_one = digitalRead(button_one);
    button_state_two = digitalRead(button_two);
    Serial.print("button 1:");
    Serial.println(button_state_one);
    Serial.print("button 2:");
    Serial.println(button_state_two);
    // if (button_state_one == HIGH || button_state_two == HIGH)
    // if (button_state_one == HIGH || button_state_two == HIGH)
    // {
    //     Serial.println("pressed");
    // }
    // else
    // {
    //     Serial.println("unpressed");
    // }

    /*unsigned long c_time = millis();

    if (c_time - p_time_index >= 3000) // Change window every 3 seconds
    {
        window_manager.change_screen(test_index);
        window_manager.call_setup_window_X();
        p_time_index = c_time;
        test_index += 1;
        if (test_index > 4)
        {
            test_index = 0;
        }
    }

    while(c_time - p_time >= 250) //set up frequency at 4 Hz: 1000/4 =250
    {
        p_time = c_time;  
        window_manager.update_screens();    
    }*/
    delay(500);
} 