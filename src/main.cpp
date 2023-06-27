/*
 * Originally written by Phill Kelley. BSD license.
 * Adapted for ST77xx by Melissa LeBlanc-Williams
 */
#include <Adafruit_GFX.h>    
#include <Adafruit_ST7789.h> 
#include "Adafruit_ST77xx.h"
#include <Arduino.h>
#include <SPI.h>
#include <chrono>

#include "SPI_transfer.h"
#include "displayUpTime.h"
#include "window.h"

#define SerialDebugging true
boolean print_once_1, print_once_2, print_once_3, print_once_4, print_once_5; //control the screens
// connect a push button between ground and...
//const uint8_t   Button_pin              = 2;

// assume the display is off until configured in setup()
//bool            isDisplayVisible        = false;

// the interrupt service routine affects this
//volatile bool   isButtonPressed         = false;


//interrupt service routine
/*void senseButtonPressed() {
    if (!isButtonPressed) {
        isButtonPressed = true;
    }
}*/



void setup() 
{

    // button press pulls pin LOW so configure HIGH
   // pinMode(Button_pin,INPUT_PULLUP);

    // use an interrupt to sense when the button is pressed
    //attachInterrupt(digitalPinToInterrupt(Button_pin), senseButtonPressed, FALLING);

    #if (SerialDebugging)
        Serial.begin(115200); 
        while (!Serial); 
        Serial.println();

    #endif

    // settling time
    delay(250);
    Serial.begin(9600);

    //isButtonPressed = false;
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

    //uint8_t buffer_read[100] = { 0 };
    //read_lcd_register(RD_ID, &buffer_read[0]);
    tft.setTextColor(COLOR_CYAN);
    setup_window_1();
    setup_window_2();
    setup_window_3();
    setup_window_4();
    setup_window_5();

}

void loop() 

{ 
    //displayUpTime(); //tft.print("\n");
    
    unsigned long time_interval= millis();
    Serial.println(time_interval);
    

    if (time_interval > 3000 && time_interval<7000 && !print_once_1)
    {
        screen_1.print_static_label_1();
        print_once_1 = true;
        
    }

    if (time_interval > 7000 && time_interval < 11000 && !print_once_2)
    {
        tft.fillScreen(COLOR_BLACK);
        screen_2.print_static_label();  
        print_once_2 = true; 
    }

    if (time_interval > 11000 && time_interval < 15000 && !print_once_3)
    {
        tft.fillScreen(COLOR_BLACK);
        screen_3.print_static_label();  
        print_once_3 = true;
    }

    if (time_interval > 15000 && time_interval < 19000 && !print_once_4)
    {
        tft.fillScreen(COLOR_BLACK);
        screen_4.print_static_label();  
        print_once_4 = true;
    }

    if (time_interval > 19000 && time_interval < 23000 && !print_once_5)
    {
        tft.fillScreen(COLOR_BLACK);
        screen_5.print_static_label();  
        print_once_5 = true;
    }

    
    /*String data_1;
    for (int i=0; i<10; i++)
    {
        String data_1=String(i);
        tft.println(data_1);
        
        
    }*/
    
}













   