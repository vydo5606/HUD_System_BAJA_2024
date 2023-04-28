#include <Arduino.h>
#include <SPI.h>
#include<Arduino_GFX.h>
#include <Adafruit_ST7789.h> 
#include <avr/interrupt.h>
#include <stdint.h>
#include <iostream>
#include "dyno_framework.h"
#include "sensors.h"
#include "pins.h"

#define MOSI_P 11  //receive data
#define MISO_P 12 //sending data
#define SCK_P 13  //clock signal
#define DC_P  9   //data selection
//#define DC_P     //data selection

#define CS_P   10   //pin controller, connect to slave
#define RES_P 7   //pin for reset signal
#define IM0_P     // IM0=0, IM1=1 
#define IM1_P    //4 line 8 bit serial mode
   


// ****************************************************************************
// SPISettings settings = SPISettings(1000000, MSBFIRST, SPI_MODE0);//setting update to the following line:

SPISettings settings = SPISettings(1000000, MSBFIRST, SPI_MODE3); //SPI packet formating and clock settings


    // ***********************************************************************************
//make sure all lines of code are indented correctly (see next stared section for example)
void sendCommand(uint8_t cmd)
{
        Serial.println("send Command");
    digitalWrite(DC_P, LOW); //Setting Data/command pin to command 

    digitalWrite(CS_P, LOW);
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
    digitalWrite(DC_P, HIGH);

    // digitalWrite(CS_P,LOW);
        Serial.println("222");
    delay(5);
    // SPI.beginTransaction(settings);

        Serial.println("333.555");
    delay(5);
    
    data_in = SPI.transfer(data);
    
        Serial.println("333");
    delay(5);
    digitalWrite(CS_P, HIGH);
        Serial.println("444");

    // SPI.endTransaction();
        Serial.println("done sendData");
    return data_in;
 }




/*void command(unsigned int d)
{
    unsigned char i;
    unsigned char mask = 0x80;
    digitalWrite(DC_P, LOW); //Setting Data/command pin to command 
    digitalWrite(CS_P, LOW); //Enabling controller
    //For loop to pass data one bit at a time 
    for(i=0;i<8;i++)
    {
        digitalWrite(SCK_P, LOW); //Setting clock low
        //Determine if 1 or zero
        if((d & mask) >> 7 == 1)
         {
            digitalWrite(MOSI,HIGH);
         }
        else
        {
            digitalWrite(MOSI,LOW);
        }
        digitalWrite(SCK_P, HIGH); //Data clocked in on rising edge
        d = d << 1; //shift byte value over by one bit
    }
    digitalWrite(CS_P, HIGH); //disabling controller
}
void data(unsigned int d)
{
    unsigned char i;
    unsigned char mask = 0x80;

    digitalWrite(DC_P, HIGH); //Setting Data/command pin to data 
    digitalWrite(CS_P, LOW); //Enabling controller
    //For loop to pass data one bit at a time in each byte 
    for(i=0;i<8;i++)
    {
        digitalWrite(SCK_P, LOW); //Setting clock low
        //Determine if 1 or 0
        if((d & mask) >> 7 == 1)
        {
            digitalWrite(MOSI, HIGH); //Sending bit as 1 }
        }
        else 
        {
            digitalWrite(MOSI, LOW); //Sending bit as 0
        }
    digitalWrite(SCK_P, HIGH); //Data clocked in on rising edge 
    d = d << 1; //shift byte value over by one bit
    }
 digitalWrite(CS_P, HIGH); //disabling controller
}*/
const uint32_t NORMAL_DIS_ON=0X13;
const uint32_t IDLE_ON=0X39;

const uint32_t EXIT_SLEEP=0x11u;

const uint32_t PIXEL_FORMAT = 0x3A;
const uint32_t PORCH_SET= 0xB2;

const uint32_t VCOM_SET=0xBB;
const uint32_t LCM_CONT=0xC0;;
const uint32_t  VDV_VRH=0xC2;

const uint32_t FRAME_CTRL=0xC6;
const uint32_t POWER_CTRL=0xD0;

const uint32_t X_ADDRESS=0x2A;
const uint32_t Y_ADDRESS=0x2B;

uint16_t config_old;




// millis

unsigned long starttime1=0;// variable to store the start time
unsigned long target=1000; //how often the code should update
void SPI_init(uint8_t, uint8_t, uint8_t);
void config_chip(void);
int SPI_chip_read(uint16_t);

// Adafruit_ST7789 tft= Adafruit_ST7789(CS_P, DC_P, RES_P);

enum INDEX  {
    NOP=0,
    SWRESET=1,
    RD_ID=2,
    RD_DIS=3,
    RD_DIS_PW=4,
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
    GAM_SET=16,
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
    RAM_CTRL=921,
    RGB_CTRL=922,
    POR_SET=923,
    FRA_CTRL=924,
    PAR_CTRL=925,
    GATE_CTRL_VGH_VGL=926,
    GATE_TIME_ADJ=927,
    DIG_GAM_ENA=928,
    VCOMS_SET=929,
    LCM_CTRL=9210,
    ID_COD_SET=9211,
    VDV_VDR=9212,
    VRH_SET=9213,
    VDV_SET=9214,
    VCOMS_OFF_SET=9215,
    FRA_CTRL_NOR=9216,
    CABC_CTRL=9217,
    REG_VAL_SEL_1=9218,
    REG_VAL_SEL_2=9219,
    PMW_FREQ=9220,
    POW_CTRL_1=9221,
    VAP_VAN=9222,
    COM_2_ENA=9223,
    POS_VOL_GAM_CTRL=9224,
    NEG_VOL_GAM_CTRL=9225,
    DIG_GAM_RED=9226,
    DIG_GAM_BLUE=9227,
    GATE_CTRL=9228,
    SPI2_ENA=9229,
    POW_CTRL_2=9230,
    EQUA_TIM_CTRL=9231,
    PRO_MODE_CTRL=9232,
    PRO_MODE_ENA=9233,
    NVM_SET=9234,
    PRO_ACT=9235
};

struct SAMPLE {
    uint8_t address;
    int length;
};

#define MATRIX_COMMAND 240
SAMPLE command_lookup[MATRIX_COMMAND] 
{
    // 1 NOP
    {
        .address =0X00,
        .length = 1,
    },
    // 2 SWRESET
    {
        .address=0x01,
        .length=1,

    },
    // 3 RD_ID
    {
        .address=0x04,
        .length=5, 
    },
    // 4 RD_DIS
    {
        .address=0x09,
        .length=6,
    },
    // 5 RD_DIS_PW
    {
        .address=0x0A,
        .length=3,
    },
    // 6 RD_DIS_MADCTL
    {
        .address=0x0B,
        .length=3,
    },
     //7 RD_DIS_COLMOD
    {
        .address=0x0C,
        .length=3,
    },
      //8 RD_DD_IM
    {
        .address=0x0D,
        .length=3,
    },
      //9 RD_DIS_SM
    {
        .address=0x0E,
        .length=3,
    },
        //10 READ_DD_SDR
    {
        .address=0x0F,
        .length=3,
    },
        //11 SLEEP_IN
    {
        .address=0x10,
        .length=1,
    },
        //12 SLEEP_OUT
    {
        .address=0x11,
        .length=1,
    },
        //13 PT_DIS_ON
    {
        .address=0x12,
        .length=1,
    },
        //14 NOR_DIS_ON
    {
        .address=0x13,
        .length=1,
    },
        //15 DIS_INV_OFF
    {
        .address=0x20,
        .length=1,
    },
        //16 DIS_INV_ON
    {
        .address=0x21,
        .length=1,
    },
        //17 GAM_SET
    {
        .address=0x26,
        .length=2,
    },
        //18 TURN_OFF_DIS
    {
        .address=0x28,
        .length=1,
    },
        //19 TURN_ON_DIS
    {
        .address=0x29,
        .length=1,
    },
        //20 COL_ADD
    {
        .address=0x2A,
        .length=5,
    },
        //21 ROW_ADD
    {
        .address=0x2B,
        .length=5,
    },
        //22 MEMO_WRI
    {
        .address=0x2C,
        .length=320, //what length for data
    },
        //23 MEMO_REA
    {
        .address=0x2E,
        .length=320, //what length for data
    },
        //24 PAR_ARE
    {
        .address=0x30,
        .length=5, 
    },
        //25 VER_SCRO_DEF
    {
        .address=0x33,
        .length=7, 
    },
        //26 TEA_EFF_LIN_OFF
    {
        .address=0x34,
        .length=1, 
    },
        //27 TEA_EFF_LIN_ON
    {
        .address=0x35,
        .length=2, 
    },
        //28 MEMO_ACCESS
    {
        .address=0x36,
        .length=2, 
    },
        //29 VER_SCROL_ADD_RAM
    {
        .address=0x37,
        .length=3, 
    },
        //30 IDLE_MO_OFF
    {
        .address=0x38,
        .length=2, 
    },
        //31 IDLE_MO_ON
    {
        .address=0x39,
        .length=2, 
    },
        //32 INTER_PIX_FOR
    {
        .address=0x3A,
        .length=2, 
    },
        //33 WRI_MEM_CON
    {
        .address=0x3C,
        .length=320, 
    },
        //34 REA_MEM_CON
    {
        .address=0x3E,
        .length=320, 
    },
        //35 SET_TEAR_SCAN
    {
        .address=0x44,
        .length=3, 
    },
        //36 GET_SCAN_LINE
    {
        .address=0x45,
        .length=4, 
    },
        //37 WRI_DIS_BRI
    {
        .address=0x51,
        .length=2, 
    },
        //38 REA_DIS_BRI_VAL
    {
        .address=0x52,
        .length=3, 
    },
        //39 WRI_CTRL_DIS
    {
        .address=0x53,
        .length=2, 
    },
        //40 REA_CTRL_VAL_DIS
    {
        .address=0x54,
        .length=3, 
    },
        //41 WRI_CON_ADAP_BRI_CC
    {
        .address=0x55,
        .length=2, 
    },
        //42 REA_CON_ADAP_BRI_CC
    {
        .address=0x56,
        .length=3, 
    },
        //43 WRI_CABC
    {
        .address=0x5E,
        .length=2, 
    },
        //44 REA_CABC
    {
        .address=0x5F,
        .length=3, 
    },
        //45 REA_BRI_CTRL_SELF_DIA
    {
        .address=0x68,
        .length=3, 
    },
        //46 REA_ID1
    {
        .address=0xDA,
        .length=3, 
    },
        //47 REA_ID2
    {
        .address=0xDB,
        .length=3, 
    },
        //48 REA_ID3
    {
        .address=0xDC,
        .length=3, 
    },
        //921 RAM_CTRL
    {
        .address=0xB0,
        .length=3, 
    },
        //922 RGB_CTRL
    {
        .address=0xB1,
        .length=4, 
    },
        //923 POR_SET
    {
        .address=0xB2,
        .length=6, 
    },
        //924 FRA_CTRL
    {
        .address=0xB3,
        .length=4, 
    },
        //925 PAR_CTRL
    {
        .address=0xB5,
        .length=2, 
    },
        //926 GATE_CTRL_VGH_VGL
    {
        .address=0xB7,
        .length=2, 
    },
        //927 GATE_TIME_ADJ
    {
        .address=0xB8,
        .length=5, 
    },
        //928 DIG_GAM_ENA
    {
        .address=0xBA,
        .length=2, 
    },
        //929 VCOMS_SET
    {
        .address=0xBB,
        .length=2, 
    },
        //9210 LCM_CTRL
    {
        .address=0xC0,
        .length=2, 
    },
        //9211 ID_COD_SET
    {
        .address=0xC1,
        .length=4, 
    },
        //9212 VDV_VDR
    {
        .address=0xC2,
        .length=3, 
    },
        //9213 VRH_SET
    {
        .address=0xC3,
        .length=2, 
    },
        //9214 VDV_SET
    {
        .address=0xC4,
        .length=2, 
    },
        //9215 VCOM_OFF_SET
    {
        .address=0xC5,
        .length=2, 
    },
        //9216 FRA_CTRL_NOR
    {
        .address=0xC6,
        .length=2, 
    },
        //9217 CABC_CTRL
    {
        .address=0xC7,
        .length=2, 
    },
        //9218 REG_VAL_SEL_1
    {
        .address=0xC8,
        .length=2, 
    },
        //9219 REG_VAL_SEL_2
    {
        .address=0xCA,
        .length=2, 
    },
        //9220 PMW_FREQ
    {
        .address=0xCC,
        .length=2, 
    },
        //9221 POW_CTRL_1
    {
        .address=0xD0,
        .length=3, 
    },
        //9222 VAP_VAN
    {
        .address=0xD2,
        .length=2, 
    },
        //9223 COM_2_ENA
    {
        .address=0xDF,
        .length=5, 
    },
        //9224 POS_VOL_GAM_CTRL
    {
        .address=0xE0,
        .length=15, 
    },
        //9225 NEG_VOL_GAM_CTRL
    {
        .address=0xE1,
        .length=15, 
    },
        //9226 DIG_RAM_RED
    {
        .address=0xE2,
        .length=65, 
    },
        //9227 DIG_RAM_BLUE
    {
        .address=0xE3,
        .length=65, 
    },
        //9228 GATE_CTRL
    {
        .address=0xE4,
        .length=4, 
    },
        //9229 SPI2_ENA
    {
        .address=0xE7,
        .length=2, 
    },
        //9230 POW_CTRL_2
    {
        .address=0xE8,
        .length=2, 
    },
        //9231 EQUA_TIM_CTRL
    {
        .address=0xE9,
        .length=4, 
    },
        //9232 PRO_MODE_CTRL
    {
        .address=0xEC,
        .length=2, 
    },
        //9233 PRO_MODE_ENA
    {
        .address=0xFA,
        .length=5, 
    },
        //9234 NVM_SET
    {
        .address=0xFC,
        .length=3, 
    },
        //9235 PRO_ACT
    {
        .address=0xFE,
        .length=3, 
    },

};

int read_lcd_register(INDEX idx, uint8_t* buffer)
{
    const SAMPLE* sample =&command_lookup[idx];
    int idy=0;
    int status =0;
    Serial.println("read_lcd_register -> Reading register...\n");

    //Set data/command //digitalWrite(DC_P,LOW);//Activate SPI 
    digitalWrite(CS_P, LOW);
    //for debug
    delay(5);
    // Check the datasheet if this should be a transfer16. NOTE THE 16 PART DEPENDS ON THE WAVEFORM!
    SPI.transfer(sample->address);
    //  SPI.transfer(0);
    // TODO: Determine if the DC pin needs to be flipped here by the LCD driver datasheet.
        digitalWrite(DC_P,LOW);//ADD

    //Read data into the buffer. 
    //The data length will change per command structure (based on the length that defined)
    //Draw the data through the buffer
    for (idy = 0; idy<sample->length; idy++)
    {
        buffer[idy]= SPI.transfer(0x00);
        Serial.print("buffer: ");Serial.println(buffer[idy],HEX);  
        delay(1);
    }
            Serial.print(sample->address,HEX);

    //For debug
    delay(5);
    //end SPI transaction
    SPI.endTransaction();
    //Set CS high
    digitalWrite(CS_P,HIGH);
    return status;

}
void setup()
{
    delay(5000);
    Serial.begin(9600);
        Serial.println("hh");

    SPI.begin(); 
        Serial.println("b");
    //intitalizing pinMode
    // pinMode(13, OUTPUT);

    // clock was not initialized as output
    // *****************************************************
    pinMode(SCK_P, OUTPUT);
    pinMode(MOSI_P, OUTPUT);
    pinMode(MISO_P, INPUT);

    pinMode(DC_P, OUTPUT);
    pinMode(CS_P, OUTPUT);
    pinMode(RES_P, OUTPUT);
    digitalWrite(RES_P, HIGH);
    delay(500);
    // pinMode(IM1_P, OUTPUT);
    //pinMode(SS_P, INPUT);
        Serial.println("pinMode");
        SPI_init(MOSI_P, MISO_P,SCK_P);

    //Factory initialization
    // sendCommand(TURN_OFF_DIS);//Turn off display
    //     Serial.println("off done");

    // sendCommand(EXIT_SLEEP);//Exit sleep mode
    // sendCommand(MEMO_ACCESS); //MADCTL: memory sendData access control Old: 0x88 
    // sendData(0x88); 
    // sendCommand(PIXEL_FORMAT);
    // sendData(0x66); //COLMOD: Interface Pixel format (18-bits per pixel @ 262K colors)
    // sendCommand(PORCH_SET);
    // sendData(0x0C);
    // sendData(0x0C);
    // sendData(0x00);
    // sendData(0x33);
    // sendData(0x33); //PORCTRK: Porch setting
    // sendCommand(GATE_CTRL);
    // sendData(0x35); //GCTRL: Gate Control
    // sendCommand(VCOM_SET);
    // sendData(0x2B); //VCOMS: VCOM setting
    // sendCommand(LCM_CONT);
    // sendData(0x2C); //LCMCTRL: LCM Control
    // sendCommand(VDV_VRH);
    // sendData(0x01);
    // sendData(0xFF); //VDVVRHEN: VDV and VRH sendCommand Enable
    // sendCommand(VRH_SET);
    // sendData(0x11); //VRHS: VRH set
    // sendCommand(VDV_SET);
    // sendData(0x20); //VDVS: VDV Set
    // sendCommand(FRAME_CTRL);
    // sendData(0x0F); //FRCTRL2: Frame Rate control in normal mode 
    // sendCommand(POWER_CTRL);
    // sendData(0xA4);
    // sendData(0xA1);//PWCTRL1: Power Control 1
    // sendCommand(POS_VOL_GAM_CTRL);
    // sendData(0xD0);
    // sendData(0x00);
    // sendData(0x05);
    // sendData(0x0E);
    // sendData(0x15);
    // sendData(0x0D);
    // sendData(0x37);
    // sendData(0x43);
    // sendData(0x47);
    // sendData(0x09);
    // sendData(0x15);
    // sendData(0x12);
    // sendData(0x16);
    // sendData(0x19); //PVGAMCTRL: Positive Voltage Gamma control
    // sendCommand(NEG_VOL_GAM_CTRL);
    // sendData(0xD0);
    // sendData(0x00);
    // sendData(0x05);
    // sendData(0x0D);
    // sendData(0x0C);
    // sendData(0x06);
    // sendData(0x2D);
    // sendData(0x44);
    // sendData(0x40);
    // sendData(0x0E);
    // sendData(0x1C);
    // sendData(0x18);
    // sendData(0x16);
    // sendData(0x19); //NVGAMCTRL: Negative Voltage Gamma Control
    // sendCommand(X_ADDRESS);
    // sendData(0x00);
    // sendData(0x00);
    // sendData(0x00);
    // sendData(0xEF); //X address set
    // sendCommand(Y_ADDRESS);
    // sendData(0x00);
    // sendData(0x00);
    // sendData(0x01);
    // sendData(0x3F); //Y address set
    // sendCommand(0x29);  
    // delay(10);      

    
    // ******************************************************
    // config_chip(); //this line was for my specific code. It is not applicable here
    Serial.println("Done Init");
    uint8_t buffer[100] = { 0 };
    
    read_lcd_register(RD_ID, &buffer[0]);
    while(1);
}

void loop()
{
    Serial.println("start void loop");

    //direction to read value
    /*sendCommand(MEMO_ACCESS);
    sendData(000000); //top to bottom,left to right,
    sendCommand(NORMAL_DIS_ON);    //normal mode,refresh top to bottom,RGB,refresh left to right
    sendCommand(TURN_ON_DIS);
    sendCommand(IDLE_ON);*/

    /************************************************************************************************/
    //add WRCTRLD commands here to turn screen on or off.

    // sendCommand(0x0C); //Read RDDCOLMOD
    // uint8_t data_out_1 = sendData(0x00); 
    // Serial.print("Read Value 1: ");Serial.println(data_out_1);

    sendCommand(0x04);  
    uint8_t data_out = sendData(0x00);
    Serial.print("Read Value1: ");Serial.println(data_out,HEX);
    
     data_out = sendData(0x00);
    Serial.print("Read Value2: ");Serial.println(data_out,HEX);

     data_out = sendData(0x00);
    Serial.print("Read Value3: ");Serial.println(data_out,HEX);

     data_out = sendData(0x00);
    Serial.print("Read Value4: ");Serial.println(data_out,HEX);

     data_out = sendData(0x00);
    Serial.print("Read Value5: ");Serial.println(data_out,HEX);


    // sendData(0b00000010);
    

    // sendData(0b10101010);

    Serial.println("1");
    delay(1000);
    
    
}


void SPI_init(uint8_t MOSI, uint8_t MISO, uint8_t SCK)
{
    SPI.setMOSI(MOSI);
    SPI.setMISO(MISO);
    SPI.setSCK(SCK);
    SPI.begin();

}
void config_chip(void)
{
    digitalWrite(CS_P, LOW);
    config_old=SPI.transfer(ROW_ADD);
    SPI.transfer(config_old & !(1<<6));
    
}

int SPI_Chip_Read(uint16_t address)
{
    SPI.transfer(address);
    uint16_t value =SPI.transfer(0);
    return value;
}
// send a single pixel(ChatGPT)

void test(void)
 {
   //digitalWrite(RES_P,LOW);
    SPI.beginTransaction(settings);
        Serial.println("begin test");

    digitalWrite(CS_P,LOW);
    sendCommand(COL_ADD); //columns 
    sendData(0x00);
    sendData(0x77); //77
        Serial.println("col add");

    sendCommand(ROW_ADD); //row 
    sendData(0x00);
    sendData(0x63); //99
          Serial.println("row add");

    sendCommand(MEMO_WRI);
   // SPI.transfer(MEMO_WRI);
    SPI.transfer16(0xF800);
    digitalWrite(CS_P, HIGH);
    SPI.endTransaction();
        Serial.println("end test");

   
}

