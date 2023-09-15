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
#include "SetUpWindowX.h"

#define SerialDebugging true

#define button_one 32
#define button_two 33
#define led_one 31
#define led_two 34

int current_button_state_one;
int current_button_state_two;

int last_button_state_one = LOW;
int last_button_state_two = LOW;

bool led_one_state = true;

unsigned long button_debounce_time_1 = 0;
unsigned long button_debounce_time_2 = 0;

unsigned int debounce_delay = 40;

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
    pinMode(led_one, OUTPUT);
    pinMode(led_two, OUTPUT);
}

void loop() 
{   
    String button_state_one_data;
    String button_state_two_data;
    current_button_state_one = digitalRead(button_one);
    current_button_state_two = digitalRead(button_two);
    
    
    // Start to get the signal after the debounce_delay time
    unsigned long b1_time = millis();
    if ( (b1_time - button_debounce_time_1) >= debounce_delay)
    {
        // Serial.println("start");
        if (current_button_state_one != last_button_state_one)
        {
            if(led_one_state)
            {
                digitalWrite(led_one, HIGH);
                led_one_state = false;
                Serial.println("start 1");
            }
            else
            {
                digitalWrite(led_one, LOW);
                led_one_state = true;
                Serial.println("start 2");
            }
            last_button_state_one = current_button_state_one;
        }

    }
    
    
    // if (button_state_two == HIGH)
    // {
    //     unsigned long b2_time = millis();
    //     if ( (b2_time - button_debounce_time_2) >= debounce_delay)
    //     {
    //         if (led_state_two == LOW)
    //             {
    //                 digitalWrite(led_two, HIGH);
    //                 led_state_two = HIGH;

    //             }
    //             else if (led_state_two == HIGH)
    //             {
    //                 digitalWrite(led_two, LOW);
    //                 led_state_two = LOW;
    //             }
    //     button_debounce_time_2 = b2_time;

    //     }
    // }

    if (current_button_state_one == HIGH)
    {
        button_state_one_data = "Pressed";
    }
    if (current_button_state_two == HIGH)
    {
        button_state_two_data = "Pressed";
    }

    if (current_button_state_one == LOW)
    {
        button_state_one_data = "Unpressed";
    }
    
    if(current_button_state_two == LOW)
    {
        button_state_two_data = "Unpressed";
    }

    unsigned long c_time = millis();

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
        window_manager.windows[3].rows[2].dynamic_label =  button_state_one_data;
        window_manager.windows[3].rows[3].dynamic_label =  button_state_two_data;  
        window_manager.update_screens();    
    }

} 