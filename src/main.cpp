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
    pinMode(PIND3, OUTPUT);
    digitalWrite(PIND3, LOW);
    setup_buttons(); // Function to setup buttons
    
    can_bus.begin();
    can_bus.setBaudRate(1000000);
    // can_1.mailboxStatus(); // Check Mailbox status

    // Message for testing
    in_msg.mb = 0;
    in_msg.flags.overrun = 0;
    in_msg.len = 8;
    in_msg.flags.extended = 0;
    in_msg.timestamp = 0;
    in_msg.id = 0x100; // Hex 

    CAN_msg_setup();
}

void loop() 
{   
    unsigned long c_time = millis();

    // Increase increment of the window
    if (button_1 == LOW || button_2 == LOW)
    {
        window_manager.call_setup_window_X();

        if (button_1 == LOW)
        {
            b1_press = press_button_1();
            if (b1_press == 1) // Long press
            {
                window_manager.change_screen(test_index); // Change screen
                setup_button_1(window_manager.windows[test_index]);// Debouncing button
                // if (b1_time >2000) // This is for using short or long press
                // {
                //     Serial.println("Test button 1");
                // }
                test_index += 1;
                if (test_index > 4)
                {
                    test_index =0;
                }
            }
        }

        // Decrease implement of the window
        if (button_2 == LOW)
        {
            b2_press = press_button_2();
            if (b2_press == 1) // Long press
            {
                window_manager.change_screen(test_index); // Change screen
                setup_button_2(window_manager.windows[test_index]);// Debouncing button
                // if (b1_time >2000) // This is for using short or long press
                // {
                //     Serial.println("Test button 1");
                // }
                test_index--;
                if (test_index < 0)
                {
                    test_index = 4;
                }
            }
        }
    }

    while(c_time - p_time >= 250) // Set up frequency at 4 Hz: 1000/4 = 250
    {
        p_time = c_time;  
        window_manager.update_screens(); 
    }

    unsigned long c_time_CAN = millis();
    while (c_time_CAN - l_time_CAN > 100) // Set frequency at 10 Hz: 1000/10 = 100
    {
        CAN_read();
    }
} 
