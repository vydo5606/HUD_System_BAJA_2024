/*
 * The sketch also demonstrates how to erase a previous value by re-drawing the 
 * older value in the screen background color prior to writing a new value in
 * the same location. This avoids the need to call fillScreen() to erase the
 * entire screen followed by a complete redraw of screen contents.
 * 
 * Originally written by Phill Kelley. BSD license.
 * Adapted for ST77xx by Melissa LeBlanc-Williams
 */

#include <Adafruit_GFX.h>    
#include <Adafruit_ST7735.h> 
#include <Adafruit_ST7789.h> 
#include <SPI.h>


  // These pins will also work for the 1.8" TFT shield.
  #define TFT_CS       8
  #define TFT_RST        1 // Or set to -1 and connect to Arduino RESET pin
  #define TFT_DC         9
  #define TFT_MOSI       11
  #define TFT_MISO       12
  #define TFT_SCLK       13
#define SerialDebugging true

// OPTION 1 (recommended) is to use the HARDWARE SPI pins, which are unique
// to each board and not reassignable. For Arduino Uno: MOSI = pin 11 and
// SCLK = pin 13. This is the fastest mode of operation and is required if
// using the breakout board's microSD card.

// For 1.3", 1.54", and 2.0" TFT with ST7789:
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// connect a push button between ground and...
//const uint8_t   Button_pin              = 2;

// color definitions
const uint16_t  COLOR_BLACK        = 0x0000;
const uint16_t  COLOR_BLUE         = 0x001F;
const uint16_t  COLOR_RED          = 0xF800;
const uint16_t  COLOR_GREEN        = 0x07E0;
const uint16_t  COLOR_CYAN         = 0x07FF;
const uint16_t  COLOR_MAGENTA      = 0xF81F;
const uint16_t  COLOR_YELLOW       = 0xFFE0;
const uint16_t  COLOR_WHITE        = 0xFFFF;

// The colors we actually want to use
uint16_t        Display_Text_Color         = COLOR_BLUE;
uint16_t        Display_Backround_Color    = COLOR_BLACK;

// assume the display is off until configured in setup()
bool            isDisplayVisible        = false;

// declare size of working string buffers. Basic strlen("d hh:mm:ss") = 10
const size_t    MaxString               = 16;

// the string being displayed on the SSD1331 (initially empty)
char oldTimeString[MaxString]           = { 0 };

// the interrupt service routine affects this
//volatile bool   isButtonPressed         = false;


//interrupt service routine
/*void senseButtonPressed() {
    if (!isButtonPressed) {
        isButtonPressed = true;
    }
}*/
SPISettings settings = SPISettings(20000000, MSBFIRST, SPI_MODE0);
void sendCommand(uint8_t cmd)
{
        Serial.println("send Command");
    digitalWrite(TFT_DC, LOW); //Setting Data/command pin to command 

    digitalWrite(TFT_CS, LOW);
    delay(5);
        // Serial.println("f222");

        // Serial.println("f333");
    SPI.beginTransaction(settings);
    delay(5);
            // Serial.println("f321");

    SPI.transfer(cmd);
    // ***********************************************************************************
                // Serial.println("f444");// not indented correctly
    delay(5);//indented correctly

    // digitalWrite(CS_P, HIGH);
        Serial.println("done send Command");
    // SPI.endTransaction();
}

uint8_t sendData(uint8_t data)
{   
    uint8_t data_in = 0;

        Serial.println("sendData");
    digitalWrite(TFT_DC, HIGH);

    // digitalWrite(CS_P,LOW);
        Serial.println("222");
    delay(5);
    // SPI.beginTransaction(settings);

        Serial.println("333.555");
    delay(5);
    
    data_in = SPI.transfer(data);
    
        Serial.println("333");
    delay(5);
    digitalWrite(TFT_CS, HIGH);
        Serial.println("444");

    // SPI.endTransaction();
        Serial.println("done sendData");
    return data_in;
}

enum INDEX  {
    NOP=1,
    SWRESET=2,
    RD_ID=3,
    RD_DIS=4,
    RD_DIS_PW=5,
    RD_DIS_MADCTL=6,
    RD_DIS_COLMOD=7,
    READ_DD_IM=8,
    READ_DD_SM=9,
    READ_DD_SDR=10,
    SLEEPIN=11,
    SLEEPOUT=12,
    PT_DIS_ON=13,
    NOR_DIS_ON=14,
    DIS_INV_OFF=15,
    DIS_INV_ON=16,
    GAM_SET=17,
    TURN_OFF_DIS=18,
    TURN_ON_DIS=19,
    COL_ADD=20,
    ROW_ADD=21,
    MEMO_WRI=22,
    MEMO_REA=23,
    PAR_ARE=24,
    VER_SCRO_DEF=25,
    TEA_EFF_LIN_OFF=26,
    TEA_EFF_LIN_ON=27,
    MEMO_ACCESS=28,
    VER_SCROL_ADD_RAM=29,
    IDLE_MO_OFF=30,
    IDLE_MO_ON=31,
    INTER_PIX_FOR=32,
    WRI_MEM_CON=33,
    REA_MEM_CON=34,
    SET_TEAR_SCAN=35,
    GET_SCAN_LINE=36,
    WRI_DIS_BRI=37,
    REA_DIS_BRI_VAL=38,
    WRI_CTRL_DIS=39,
    REA_CTRL_VAL_DIS=40,
    WRI_CON_ADAP_BRI_CC=41,
    REA_CON_ADP_BRI_CTRL=42,
    WRI_CABC=43,
    REA_CABC=44,
    REA_BRI_CTRL_SELF_DIA=45,
    REA_ID1=46,
    REA_ID2=47,
    REA_ID3=48,
    RAM_CTRL=49,
    RGB_CTRL=50,
    POR_SET=51,
    FRA_CTRL=52,
    PAR_CTRL=53,
    GATE_CTRL_VGH_VGL=54,
    GATE_TIME_ADJ=55,
    DIG_GAM_ENA=56,
    VCOMS_SET=57,
    LCM_CTRL=58,
    ID_COD_SET=59,
    VDV_VDR=60,
    VRH_SET=61,
    VDV_SET=62,
    VCOMS_OFF_SET=63,
    FRA_CTRL_NOR=64,
    REG_VAL_SEL_1=65,
    REG_VAL_SEL_2=66,
    PMW_FREQ=67,
    POW_CTRL_1=68,
    VAP_VAN=69,
    COM_2_ENA=70,
    POS_VOL_GAM_CTRL=71,
    NEG_VOL_GAM_CTRL=72,
    DIG_GAM_RED=73,
    DIG_GAM_BLUE=74,
    GATE_CTRL=75,
    SPI2_ENA=76,
    POW_CTRL_2=77,
    EQUA_TIM_CTRL=78,
    PRO_MODE_CTRL=79,
    PRO_MODE_ENA=80,
    NVM_SET=81,
    PRO_ACT=82
};

struct SAMPLE {
    uint8_t address;
    int length;
};

#define MATRIX_COMMAND 240
SAMPLE command_lookup[MATRIX_COMMAND] 
{
    // 0 NOP
    {
        .address =0X00,
        .length = 1,
    },
    // 1 SWRESET
    {
        .address=0x01,
        .length=1,

    },
    // 2 RD_ID
    {
        .address=0x04,
        .length=5, 
    },
    // 3 RD_DIS
    {
        .address=0x09,
        .length=6,
    },
    // 4 RD_DIS_PW
    {
        .address=0x0A,
        .length=3,
    },
    // 5 RD_DIS_MADCTL
    {
        .address=0x0B,
        .length=3,
    },
     //6 RD_DIS_COLMOD
    {
        .address=0x0C,
        .length=3,
    },
      //7 RD_DD_IM
    {
        .address=0x0D,
        .length=3,
    },
      //8 RD_DIS_SM
    {
        .address=0x0E,
        .length=3,
    },
        //9 READ_DD_SDR
    {
        .address=0x0F,
        .length=3,
    },
        //10 SLEEP_IN
    {
        .address=0x10,
        .length=1,
    },
        //11 SLEEP_OUT
    {
        .address=0x11,
        .length=1,
    },
        //12 PT_DIS_ON
    {
        .address=0x12,
        .length=1,
    },
        //13 NOR_DIS_ON
    {
        .address=0x13,
        .length=1,
    },
        //14 DIS_INV_OFF
    {
        .address=0x20,
        .length=1,
    },
        //15 DIS_INV_ON
    {
        .address=0x21,
        .length=1,
    },
        //16 GAM_SET
    {
        .address=0x26,
        .length=2,
    },
        //17 TURN_OFF_DIS
    {
        .address=0x28,
        .length=1,
    },
        //18 TURN_ON_DIS
    {
        .address=0x29,
        .length=1,
    },
        //19 COL_ADD
    {
        .address=0x2A,
        .length=5,
    },
        //20 ROW_ADD
    {
        .address=0x2B,
        .length=5,
    },
        //21 MEMO_WRI
    {
        .address=0x2C,
        .length=320, //what length for data
    },
        //22 MEMO_REA
    {
        .address=0x2E,
        .length=320, //what length for data
    },
        //23 PAR_ARE
    {
        .address=0x30,
        .length=5, 
    },
        //24 VER_SCRO_DEF
    {
        .address=0x33,
        .length=7, 
    },
        //25 TEA_EFF_LIN_OFF
    {
        .address=0x34,
        .length=1, 
    },
        //26 TEA_EFF_LIN_ON
    {
        .address=0x35,
        .length=2, 
    },
        //27 MEMO_ACCESS
    {
        .address=0x36,
        .length=2, 
    },
        //28 VER_SCROL_ADD_RAM
    {
        .address=0x37,
        .length=3, 
    },
        //29 IDLE_MO_OFF
    {
        .address=0x38,
        .length=2, 
    },
        //30 IDLE_MO_ON
    {
        .address=0x39,
        .length=2, 
    },
        //31 INTER_PIX_FOR
    {
        .address=0x3A,
        .length=2, 
    },
        //32 WRI_MEM_CON
    {
        .address=0x3C,
        .length=320, 
    },
        //33 REA_MEM_CON
    {
        .address=0x3E,
        .length=320, 
    },
        //34 SET_TEAR_SCAN
    {
        .address=0x44,
        .length=3, 
    },
        //35 GET_SCAN_LINE
    {
        .address=0x45,
        .length=4, 
    },
        //36 WRI_DIS_BRI
    {
        .address=0x51,
        .length=2, 
    },
        //37 REA_DIS_BRI_VAL
    {
        .address=0x52,
        .length=3, 
    },
        //38 WRI_CTRL_DIS
    {
        .address=0x53,
        .length=2, 
    },
        //39 REA_CTRL_VAL_DIS
    {
        .address=0x54,
        .length=3, 
    },
        //40 WRI_CON_ADAP_BRI_CC
    {
        .address=0x55,
        .length=2, 
    },
        //41 REA_CON_ADAP_BRI_CC
    {
        .address=0x56,
        .length=3, 
    },
        //42 WRI_CABC
    {
        .address=0x5E,
        .length=2, 
    },
        //43 REA_CABC
    {
        .address=0x5F,
        .length=3, 
    },
        //44 REA_BRI_CTRL_SELF_DIA
    {
        .address=0x68,
        .length=3, 
    },
        //45 REA_ID1
    {
        .address=0xDA,
        .length=3, 
    },
        //46 REA_ID2
    {
        .address=0xDB,
        .length=3, 
    },
        //47 REA_ID3
    {
        .address=0xDC,
        .length=3, 
    },
        //48 RAM_CTRL
    {
        .address=0xB0,
        .length=3, 
    },
        //49 RGB_CTRL
    {
        .address=0xB1,
        .length=4, 
    },
        //50 POR_SET
    {
        .address=0xB2,
        .length=6, 
    },
        //51 FRA_CTRL
    {
        .address=0xB3,
        .length=4, 
    },
        //52 PAR_CTRL
    {
        .address=0xB5,
        .length=2, 
    },
        //53 GATE_CTRL_VGH_VGL
    {
        .address=0xB7,
        .length=2, 
    },
        //54 GATE_TIME_ADJ
    {
        .address=0xB8,
        .length=5, 
    },
        //55 DIG_GAM_ENA
    {
        .address=0xBA,
        .length=2, 
    },
        //56 VCOMS_SET
    {
        .address=0xBB,
        .length=2, 
    },
        //57 LCM_CTRL
    {
        .address=0xC0,
        .length=2, 
    },
        //58 ID_COD_SET
    {
        .address=0xC1,
        .length=4, 
    },
        //59 VDV_VDR
    {
        .address=0xC2,
        .length=3, 
    },
        //60 VRH_SET
    {
        .address=0xC3,
        .length=2, 
    },
        //61 VDV_SET
    {
        .address=0xC4,
        .length=2, 
    },
        //62 VCOM_OFF_SET
    {
        .address=0xC5,
        .length=2, 
    },
        //63 FRA_CTRL_NOR
    {
        .address=0xC6,
        .length=2, 
    },
        //64 CABC_CTRL
    {
        .address=0xC7,
        .length=2, 
    },
        //65 REG_VAL_SEL_1
    {
        .address=0xC8,
        .length=2, 
    },
        //66 REG_VAL_SEL_2
    {
        .address=0xCA,
        .length=2, 
    },
        //67 PMW_FREQ
    {
        .address=0xCC,
        .length=2, 
    },
        //68 POW_CTRL_1
    {
        .address=0xD0,
        .length=3, 
    },
        //69 VAP_VAN
    {
        .address=0xD2,
        .length=2, 
    },
        //70 COM_2_ENA
    {
        .address=0xDF,
        .length=5, 
    },
        //71 POS_VOL_GAM_CTRL
    {
        .address=0xE0,
        .length=15, 
    },
        //72 NEG_VOL_GAM_CTRL
    {
        .address=0xE1,
        .length=15, 
    },
        //73 DIG_RAM_RED
    {
        .address=0xE2,
        .length=65, 
    },
        //74 DIG_RAM_BLUE
    {
        .address=0xE3,
        .length=65, 
    },
        //75 GATE_CTRL
    {
        .address=0xE4,
        .length=4, 
    },
        //76 SPI2_ENA
    {
        .address=0xE7,
        .length=2, 
    },
        //77 POW_CTRL_2
    {
        .address=0xE8,
        .length=2, 
    },
      //78 EQUA_TIM_CTRL
    {
        .address=0xE9,
        .length=4, 
    },
        //79 PRO_MODE_CTRL
    {
        .address=0xEC,
        .length=2, 
    },
        //80 PRO_MODE_ENA
    {
        .address=0xFA,
        .length=5, 
    },
        //81 NVM_SET
    {
        .address=0xFC,
        .length=3, 
    },
        //82 PRO_ACT
    {
        .address=0xFE,
        .length=3,  
    },
};
void displayUpTime() 
{

    // calculate seconds, truncated to the nearest whole second
    unsigned long upSeconds = millis() / 1000;

    // calculate days, truncated to nearest whole day
    unsigned long days = upSeconds / 86400;

    // the remaining hhmmss are
    upSeconds = upSeconds % 86400;

    // calculate hours, truncated to the nearest whole hour
    unsigned long hours = upSeconds / 3600;

    // the remaining mmss are
    upSeconds = upSeconds % 3600;

    // calculate minutes, truncated to the nearest whole minute
    unsigned long minutes = upSeconds / 60;

    // the remaining ss are
    upSeconds = upSeconds % 60;

    // allocate a buffer
    char newTimeString[MaxString] = { 0 };

    // construct the string representation
    sprintf
    (
        newTimeString,
        "%lu %02lu:%02lu:%02lu",
        days, hours, minutes, upSeconds
    );

    // has the time string changed since the last tft update?
    //SEND TEXT TO THE SCREEN
    if (strcmp(newTimeString, oldTimeString) != 0) 
    {

        // yes! home the cursor
        tft.setCursor(0, 0);

        // change the text color to the background color
        tft.setTextColor(Display_Backround_Color);

        // redraw the old value to erase
        tft.print(oldTimeString);

        // home the cursor
        tft.setCursor(0, 0);
        
        // change the text color to foreground color
        tft.setTextColor(Display_Text_Color);
    
        // draw the new time value
        tft.print(newTimeString);
    
        // and remember the new value
        strcpy(oldTimeString, newTimeString);
    }
}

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
      //use this initializer (uncomment) if using a 2.0" 320x240 TFT:
      tft.init(240, 320);           // Init ST7789 320x240
      tft.setSPISpeed(20000000);
  

    // initialise the display
    tft.setFont();
    tft.fillScreen(Display_Backround_Color);
    tft.setTextColor(Display_Text_Color);
    tft.setTextSize(3);
    tft.invertDisplay(false);//GOOD JOB JEREMY
    // the display is now on
    isDisplayVisible = true;
    //Show the screen is in IDLE Mode
    Serial.println("Screen is in IDLE mode");
    tft.setCursor(30,30);
    tft.setTextColor(COLOR_RED);
    tft.println("IDLE Mode");
}


void loop() 
{

    // unconditional display, regardless of whether display is visible
    displayUpTime();

    // has the button been pressed?
    /*if (isButtonPressed) {
        
        // yes! toggle display visibility
        isDisplayVisible = !isDisplayVisible;

        // apply
        tft.enableDisplay(isDisplayVisible);

        #if (SerialDebugging)
        Serial.print("button pressed @ ");
        Serial.print(millis());
        Serial.print(", display is now ");
        Serial.println((isDisplayVisible ? "ON" : "OFF"));
        #endif

        // confirm button handled
        //isButtonPressed = false;*/
        // yes! home the cursor
        
        
       

    delay(100);
}