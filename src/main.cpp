/*
 * Originally written by Phill Kelley. BSD license.
 * Adapted for ST77xx by Melissa LeBlanc-Williams
 */
#include <Adafruit_GFX.h>    
#include <Adafruit_ST7789.h> 
#include <Adafruit_ST7735.h>
#include <Arduino.h>
#include <SPI.h>
#include <string>

#include "SPI_transfer.h"
#include "displayUpTime.h"
#define SerialDebugging true
void window_A();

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

    //Show the screen is in IDLE Mode
    tft.setCursor(125,0);
    tft.setTextColor(COLOR_RED);
    tft.println("IDLE Mode");

    //uint8_t buffer_read[100] = { 0 };
    //read_lcd_register(RD_ID, &buffer_read[0]);
    
}

void loop() 
{
    displayUpTime();
    tft.setCursor(0,30);
    tft.println("E. Speed");
    window_A();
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
void window_A()
{
    tft_window screen_A;

    screen_A.ID0= "Custom Message";
    screen_A.ID1= "Engine Speed";
    screen_A.ID2= "Vehicle Speed";
    screen_A.ID3= "Mode";
    screen_A.ID4= "Voltage";
    screen_A.ID5= "Error";
    screen_A.ID6= "Position";
    screen_A.ID7= "Fan On";    
    tft.setTextColor(COLOR_CYAN);
    tft.println(screen_A.ID0);
    
    
};

   