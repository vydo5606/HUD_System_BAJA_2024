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
int test_index = 0;
int refresh = 0;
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
    tft.setCursor(125,110);
    tft.setTextColor(COLOR_WHITE);
    tft.println("IDLE Mode");
    delay(1000);

    tft.fillScreen(COLOR_BLACK);
    tft.setTextSize(2);
    tft.setTextColor(COLOR_CYAN);

    setup_windows();

}


void loop() 
{     
    unsigned long c_time= millis();
    while(c_time - p_time <1000)
    {
        p_time = c_time;
        refresh +=1;
        while(refresh < 5)
        {
            if(c_time - p_time >3000)
            {
                p_time = c_time;
                //window_manager.change_screen(test_index);
                window_manager.update_screen(test_index);
                test_index += 1;

                if(test_index>5)
                {
                    test_index = 0;
                }
        
            }
        }

        if(refresh > 5)
        {
            refresh = 0;
        }
        
    
    }
    
    
   
    
    /*String data_1;
    for (int i=0; i<10; i++)
    {
        String data_1=String(i);
        tft.println(data_1);
        
        
    }*/
    
}


        











   