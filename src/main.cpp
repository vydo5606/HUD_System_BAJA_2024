/*
 * Purpose: This is the software to control the HUD controller for the LCD display.
 * The display will be used to show various metrics for the Baja car. The display has a 
 * 4 Hz refresh rate and changes the window for every 3 seconds. 
 * 
 * Written from Summer 2023
*/
#include <Adafruit_ST7789.h> 
#include <Arduino.h>

#include "TransferSPI.h"
#include "DisplayUpTime.h"
#include "Window.h"
#include "WindowManager.h"
#include "SetUpWindowX.h"
#include "Buttons.h"
#include "CANUpdate.h"

#define SerialDebugging true

unsigned long p_time = 0;
unsigned long p_time_index = 0;
unsigned long l_buttons_time = 0;
unsigned long l_time_CAN = 0;
int b1_press;
int b2_press;

int test_index = 0;

unsigned int button_1_state; 
unsigned int button_2_state; 
unsigned int button_3_state; 
unsigned int button_4_state;
unsigned int button_5_state;

WindowManager window_manager = WindowManager(); 

// Set up CANFD mode
FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16>can_bus; 

CAN_message_t in_msg; // Message to read
CAN_message_t out_msg; // Message to write

void setup() 
{
    #if (SerialDebugging)
        Serial.println();
    #endif
    delay(250);
    Serial.begin(9600);
    Serial.println("BEEP!");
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

    io_state_buttons(); // Function to setup buttons
    
    can_bus.begin();
    can_bus.setBaudRate(100000); // 

    CAN_msg_setup();
}

void loop() 
{   
    unsigned long c_time = millis();
    button_1_state = digitalRead(button_1);
    button_2_state = digitalRead(button_2);
    button_3_state = digitalRead(button_3);
    button_4_state = digitalRead(button_4);
    button_5_state = digitalRead(button_5);

    if (c_time - p_time_index >= 3000) // Change window every 3 seconds
    {   
        window_manager.update_window_index(test_index);
        window_manager.update_windows_format();
        p_time_index = c_time;
        test_index += 1;
        if (test_index > 4)
        {
            test_index = 0;
            Serial.println(test_index);
        }
    }

    // Increase increment of the window
    if (button_1_state == LOW)
    {
        debounce_button_1(window_manager.windows[test_index]);// Debouncing button
        b1_press = get_button_state_1();

        if (b1_press == 1) // Long press
        {
            test_index += 1;
            if (test_index > 4)
            {
                test_index =0;
            }
            window_manager.update_window_index(test_index); // Update the current window_index
            window_manager.update_windows_format();
        }
    }

    // Decrease increment of the window 
    if (button_2_state == LOW)
    {
        debounce_button_2(window_manager.windows[test_index]);// Debouncing button
        b2_press = get_button_state_2();

        if (b2_press == 1) // Long press
        {
            test_index--;
            if (test_index < 0)
            {
                test_index = 4;
            }
            window_manager.update_window_index(test_index); // Update_window_index
            window_manager.update_windows_format();
        }
    }

    while(c_time - p_time >= 250) // Set up frequency at 4 Hz: 1000/4 = 250
    {
        p_time = c_time;  
        window_manager.update_labels(); 
    }

    unsigned long c_time_CAN = millis();
    if (c_time_CAN - l_time_CAN > 100) // Set frequency at 10 Hz: 1000/10 = 100
    {
        l_time_CAN = c_time_CAN;
        CAN_read();
        CAN_read_engine_speed(window_manager.windows[0]);
    }
} 
