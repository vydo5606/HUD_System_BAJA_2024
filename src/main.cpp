#include <Arduino.h>
#include <SPI.h>
#include<Arduino_GFX.h>
#include <Adafruit_ST7789.h> 
#include <avr/interrupt.h>
#include <stdint.h>

#include "dyno_framework.h"
#include "sensors.h"
#include "pins.h"


#define MISO_P 12 //sending data
#define MOSI_P 11  //receive data
#define SCK_P 32  //clock signal
#define DC_P  9   //data selection
#define CS_P   8   //pin controller
#define SS_P   10  //connect to slave
#define RES_P 7   //pin for reset signal
#define IM0_P 4    // IM0=0, IM1=1 
#define IM1_P 5   //4 line 8 bit serial mode
   



SPISettings settings = SPISettings(5000000, MSBFIRST, SPI_MODE1);//setting


void command(unsigned int d)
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
/*******************************************************************************/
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
}
const uint32_t NORMAL_DIS_ON=0X13;
const uint32_t IDLE_ON=0X39;
const uint32_t DISPLAY_ON=0X29;
const uint32_t TURN_OFF_DIS=0x28;
const uint32_t TURN_ON_DIS=0x29;
const uint32_t EXIT_SLEEP=0x11;
const uint32_t MEMO_ACCESS=0x36;
const uint32_t PIXEL_FORMAT = 0x3A;
const uint32_t PORCH_SET= 0xB2;
const uint32_t GATE_CTRL=0xB7;
const uint32_t VCOM_SET=0xBB;
const uint32_t LCM_CONT=0xC0;;
const uint32_t  VDV_VRH=0xC2;
const uint32_t  VRH_SET=0xC3;
const uint32_t  VDV_SET=0xC4;
const uint32_t FRAME_CTRL=0xC6;
const uint32_t POWER_CTRL=0xD0;
const uint32_t POS_VOL_GAM_CTRL=0xE0;
const uint32_t NEG_VOL_GAM_CTRL=0xE1;
const uint32_t X_ADDRESS=0x2A;
const uint32_t Y_ADDRESS=0x2B;
const uint32_t MEMO_WRI=0x2C;
const uint32_t MEMO_REA=0x2E;
const uint32_t COL_ADD=0xF0;
const uint32_t ROW_ADD=0x2B;
uint16_t config_old;
// millis

unsigned long starttime1=0;// variable to store the start time
unsigned long target=1000; //how often the code should update
void SPI_init(uint8_t, uint8_t, uint8_t);
void config_chip(void);
int SPI_chip_read(uint16_t);

Adafruit_ST7789 tft= Adafruit_ST7789(CS_P, DC_P, RES_P);

void setup()
{
//intitalizing pinMode
    pinMode(13, OUTPUT);
    pinMode(MOSI_P, OUTPUT);
    pinMode(SCK_P, OUTPUT);
    pinMode(DC_P, OUTPUT);
    pinMode(CS_P, OUTPUT);
    pinMode(RES_P, OUTPUT);
    pinMode(RES_P, HIGH);
    pinMode(IM1_P, OUTPUT);
    pinMode(SS_P, INPUT);
    
    //Factory initialization
    command(TURN_OFF_DIS);//Turn off display
    command(EXIT_SLEEP);//Exit sleep mode
    command(MEMO_ACCESS);
    data(0x88); //MADCTL: memory data access control Old: 0x88
    command(PIXEL_FORMAT);
    data(0x66); //COLMOD: Interface Pixel format (18-bits per pixel @ 262K colors)
    command(PORCH_SET);
    data(0x0C);
    data(0x0C);
    data(0x00);
    data(0x33);
    data(0x33); //PORCTRK: Porch setting
    command(GATE_CTRL);
    data(0x35); //GCTRL: Gate Control
    command(VCOM_SET);
    data(0x2B); //VCOMS: VCOM setting
    command(LCM_CONT);
    data(0x2C); //LCMCTRL: LCM Control
    command(VDV_VRH);
    data(0x01);
    data(0xFF); //VDVVRHEN: VDV and VRH Command Enable
    command(VRH_SET);
    data(0x11); //VRHS: VRH set
    command(VDV_SET);
    data(0x20); //VDVS: VDV Set
    command(FRAME_CTRL);
    data(0x0F); //FRCTRL2: Frame Rate control in normal mode 
    command(POWER_CTRL);
    data(0xA4);
    data(0xA1);//PWCTRL1: Power Control 1
    command(POS_VOL_GAM_CTRL);
    data(0xD0);
    data(0x00);
    data(0x05);
    data(0x0E);
    data(0x15);
    data(0x0D);
    data(0x37);
    data(0x43);
    data(0x47);
    data(0x09);
    data(0x15);
    data(0x12);
    data(0x16);
    data(0x19); //PVGAMCTRL: Positive Voltage Gamma control
    command(NEG_VOL_GAM_CTRL);
    data(0xD0);
    data(0x00);
    data(0x05);
    data(0x0D);
    data(0x0C);
    data(0x06);
    data(0x2D);
    data(0x44);
    data(0x40);
    data(0x0E);
    data(0x1C);
    data(0x18);
    data(0x16);
    data(0x19); //NVGAMCTRL: Negative Voltage Gamma Control
    command(X_ADDRESS);
    data(0x00);
    data(0x00);
    data(0x00);
    data(0xEF); //X address set
    command(Y_ADDRESS);
    data(0x00);
    data(0x00);
    data(0x01);
    data(0x3F); //Y address set
    command(0x29);  
    delay(10);
    command(0x39);
    //
    Serial.begin(9600);
    SPI.begin(); 
    SPI_init(MOSI_P, MISO_P,SCK_P);
    config_chip();
    
}      

void loop()
{
    digitalWrite(13, HIGH);//check
    //direction to read value
    command(MEMO_ACCESS);
    data(000000); //top to bottom,left to right,
    void wheel_rpm();
    void rpm_engine();
    void tps();
    void belt_temp();
    void pri_belt_dia();
    void sec_belt_dia();
    void belt_speed();

    command(NORMAL_DIS_ON);    //normal mode,refresh top to bottom,RGB,refresh left to right
    command(TURN_ON_DIS);
    command(IDLE_ON);
    command(PIXEL_FORMAT);
    data(0b01100110);// send the first parameter 
    //262K of RGB interface 0b because it is a binary number
    void test();
    

    unsigned long currenttime1=millis();// save the time after 

 if ((currenttime1-starttime1) >= target)
 {
      
     Serial.print("Start time ");Serial.print("\t");Serial.println(starttime1);
        void wheel_rpm();
        void rpm_engine();
        void tps();
        void belt_temp();
        void pri_belt_dia();
        void sec_belt_dia();
        void belt_speed();
        starttime1=millis();
    }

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
void sendpixel(int x, int y, uint16_t color){
    command(COL_ADD);
    data(x>>8);
    data(x & 0xFF);
    data(x>>8);
    data(x & 0xFF);

    command(ROW_ADD);
    data(y>>8);
    data(y & 0xFF);
    data(y>>8);
    data(y & 0xFF);

    command(MEMO_WRI);
    data(color >> 8);
    data(color & 0xFF);
}

//Help function to generate a color based on coordinates(ChatGPT)
//Modify to have specific color for each data
uint16_t getColor(int x, int y){
uint8_t r=x;
uint8_t g=y;
uint8_t b=0;
return ((r>>3) << 11) | ((g>2) <<5) |(b>>3);

}
void test(void)
 {
    digitalWrite(RES_P,LOW);
    SPI.beginTransaction(settings);
    digitalWrite(CS_P,LOW);
    command(COL_ADD); //columns 
    data(0x00);
    data(0x77); //77
    command(ROW_ADD); //row 
    data(0x00);
    data(0x63); //99
    command(MEMO_WRI);
   // SPI.transfer(MEMO_WRI);
    SPI.transfer16(0xF800);
    //digitalWrite(CS_P, HIGH);
    SPI.endTransaction();
    command(DISPLAY_ON);

   
}
 
/*for (int i=0; i<128;i++){
    for (int j=0; j<128;j++){
        uint16_t color=getColor(i,j);
        sendpixel(i,j,color);
        
    }
}
*/