/*
 * Originally written by Phill Kelley. BSD license.
 * Adapted for ST77xx by Melissa LeBlanc-Williams
 */
#include <Adafruit_GFX.h>    
#include <Adafruit_ST7789.h> 
#include "Adafruit_ST77xx.h"
#include <Adafruit_ST7735.h>
#include <Arduino.h>
#include <SPI.h>

#include "SPI_transfer.h"
#include "displayUpTime.h"
#include "window.h"

#define SerialDebugging true
unsigned long time_previous=0;
int cord_y = 35; //short edge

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
    //isDisplayVisible = true;

    //Show the screen is in IDLE Mode
    //tft.setCursor(125,10);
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
    
    displayUpTime(); tft.print("\n");
    
    unsigned long time_current = millis();
    unsigned long time_interval= time_current-time_previous;
    //Serial.println(time_interval);
    
    /*Notes:It is more efficient to use "if else" because if the condition is true, 
    it won't check the other "if"s.
    */
    if (time_interval > 3000)
    {

        tft.setCursor(5,cord_y);
        tft.println(screen_1.rows[0].static_label);
        tft.setCursor(160, cord_y);
        tft.println(screen_1.rows[1].static_label);
        tft.setCursor(10,180);
        tft.println(screen_1.rows[2].static_label);
        tft.setCursor(165,180);
        tft.println(screen_1.rows[3].static_label);

    }

    if (time_interval == 5000)
    {
        
        
    }

    if (time_interval == 7000)
    {
        
    }

    if (time_interval == 9000)
    {
        
    }

    if (time_interval == 11000)
    {
        
    }

    /*String data_1;
    for (int i=0; i<10; i++)
    {
        String data_1=String(i);
        tft.println(data_1);
        
        
    }*/
    
}













   