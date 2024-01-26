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
int test_index = 0;

WindowManager window_manager = WindowManager(); 

// Set up CANFD mode
CANFD_timings_t config;
FlexCAN_T4FD<CAN3, RX_SIZE_256, TX_SIZE_16>can_1; // Define the can_1 variable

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
    setup_buttons(); // Function to setup buttons
    
    can_1.begin();
    CANFD_timings_t config;
    config.clock = CLK_24MHz;
    config.baudrate = 1000000;
    config.baudrateFD = 2000000;
    config.propdelay = 190;
    config.bus_length = 1; // Bit rate switch
    config.sample = 70; // Sampling frequency
    can_1.setBaudRate(config);
}

void loop() 
{   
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
    unsigned long c_buttons_time = millis();
    if (c_buttons_time - l_buttons_time >= 10)
    {
        update_buttons(window_manager.windows[3]);
    }   

    while(c_time - p_time >= 250) // Set up frequency at 4 Hz: 1000/4 = 250
    {
        p_time = c_time;  
        window_manager.update_screens(); 
    }

    unsigned long c_time_CAN = millis();
    while (c_time_CAN - l_time_CAN > 100) // Set frequency at 10 Hz: 1000/10 = 100
    {
        CAN_update();
    }
} 
