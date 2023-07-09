/*
 * Originally written by Phill Kelley. BSD license.
 * Adapted for ST77xx by Melissa LeBlanc-Williams
 */
#include <Adafruit_GFX.h>    
#include <Adafruit_ST7789.h> 
#include "Adafruit_ST77xx.h"
#include <Arduino.h>
#include <SPI.h>

#include "SPI_transfer.h"
#include "displayUpTime.h"
#include "window.h"
#include "WindowManager.h"

#define SerialDebugging true
unsigned long p_time = 0;
unsigned long p_time_index = 0;
WindowManager window_manager = WindowManager();
//control the screens
void setup() 
{
    #if (SerialDebugging)
        Serial.begin(115200); 
        while (!Serial); 
        Serial.println();

    #endif
    delay(250);
    Serial.begin(9600);
    tft.init(240, 320);           // Init ST7789 320x240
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

    setup_windows();
    screen.window_index = 0;

}


void loop() 
{     
    unsigned long c_time = millis();

    if (c_time - p_time_index >= 3000)
        {
            window_manager.change_screen(screen.window_index);
            window_manager.update_static_label();             
            p_time_index = c_time;

            screen.window_index += 1;

            if (screen.window_index >4)
            {
                screen.window_index = 0;
            }
        }

    while(c_time - p_time >= 250) //set up frequency at 4 Hz: 1000/4 =250
        {
            p_time = c_time;  
            window_manager.update_dynamic_label();               
        }


    /*String data_1;
    for (int i=0; i<10; i++)
    {
        String data_1=String(i);
        tft.println(data_1);
        
        
    }*/
    
}


        











   