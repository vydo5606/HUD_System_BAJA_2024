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
void window_1();

// connect a push button between ground and...
//const uint8_t   Button_pin              = 2;

// assume the display is off until configured in setup()
bool            isDisplayVisible        = false;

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

    // ignore any power-on-reboot garbage
    //isButtonPressed = false;
    tft.init(240, 320);           // Init ST7789 320x240
    tft.setSPISpeed(20000000);

    // initialise the display
    tft.setFont();
    tft.fillScreen(Display_Backround_Color);
    tft.setTextColor(Display_Text_Color);
    tft.setTextSize(2);
    tft.invertDisplay(false);//GOOD JOB JEREMY
    isDisplayVisible = true;//control on/off

    tft.setRotation(3);

    //Show the screen is in IDLE Mode
    tft.setCursor(125,10);
    tft.setTextColor(COLOR_RED);
    tft.println("IDLE Mode");

    //uint8_t buffer_read[100] = { 0 };
    //read_lcd_register(RD_ID, &buffer_read[0]);
    
}

void loop() 
{
    displayUpTime();
    tft.print("\n");
    window_1();
    delay(100);
}

class tft_window 
{
    public:
    String ID0; 
    String ID1;
    String ID2;
    String ID3;
    String ID4;
    String ID5;
    String ID6;
    String ID7;

    
};
void window_1()
{
    tft_window screen_1;

    screen_1.ID0= "Custom Message";
    screen_1.ID1= "Engine Speed";
    screen_1.ID2= "Vehicle Speed";
    screen_1.ID3= "Mode";
    screen_1.ID4= "Voltage";
    screen_1.ID5= "Error";
    screen_1.ID6= "Position";
    screen_1.ID7= "Fan On";    

    tft.setTextColor(COLOR_CYAN); //space 25 for each

    tft.setCursor(0,35);
    tft.println(screen_1.ID0);

    tft.setCursor(0,60);
    tft.println(screen_1.ID1);

    tft.setCursor(0,85);
    tft.println(screen_1.ID2);

    tft.setCursor(0,110);
    tft.println(screen_1.ID3);

    tft.setCursor(0,135);
    tft.println(screen_1.ID4);

    tft.setCursor(0,160);
    tft.println(screen_1.ID5);

    tft.setCursor(0,185);
    tft.println(screen_1.ID6);

    tft.setCursor(0,210);
    tft.println(screen_1.ID7);
   
};

void window_2()
{
    tft_window screen_2;

    screen_2.ID0= "Temperature A";
    screen_2.ID1= "Temperature B";
    screen_2.ID2= "Temperature C";
    screen_2.ID3= "Fan Current";
    screen_2.ID4= "Error";
    screen_2.ID5= "Belt Speed";
    screen_2.ID6= "Belt Slip";
    screen_2.ID7= "Master ID";    

    tft.setTextColor(COLOR_CYAN);
    tft.println(screen_2.ID0);
    tft.println(screen_2.ID1);
    tft.println(screen_2.ID2);
    tft.println(screen_2.ID3);
    tft.println(screen_2.ID4);
    tft.println(screen_2.ID5);
    tft.println(screen_2.ID6);
    tft.println(screen_2.ID7);
   
};

void window_3()
{
    tft_window screen_3;

    screen_3.ID0= "Run Time";
    screen_3.ID1= "Error";
    screen_3.ID2= "Input 0 State";
    screen_3.ID3= "Input 1 State";
    screen_3.ID4= "Input 2 State";
    screen_3.ID5= "Input 3 State";
    screen_3.ID6= "Input 4 State";
    screen_3.ID7= "Input 5 State";    

    tft.setTextColor(COLOR_CYAN);
    tft.println(screen_3.ID0);
    tft.println(screen_3.ID1);
    tft.println(screen_3.ID2);
    tft.println(screen_3.ID3);
    tft.println(screen_3.ID4);
    tft.println(screen_3.ID5);
    tft.println(screen_3.ID6);
    tft.println(screen_3.ID7);
   
};

void window_4()
{
    tft_window screen_4;

    screen_4.ID0= "Mode";
    screen_4.ID1= "Available";
    screen_4.ID2= "Available";
    screen_4.ID3= "Available";
    screen_4.ID4= "Available";
    screen_4.ID5= "Available";
    screen_4.ID6= "Available";
    screen_4.ID7= "Available";    

    tft.setTextColor(COLOR_CYAN);
    tft.println(screen_4.ID0);
    tft.println(screen_4.ID1);
    tft.println(screen_4.ID2);
    tft.println(screen_4.ID3);
    tft.println(screen_4.ID4);
    tft.println(screen_4.ID5);
    tft.println(screen_4.ID6);
    tft.println(screen_4.ID7);
   
};











   