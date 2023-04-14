#include <Arduino.h>
#include <SPI.h>
#include<Arduino_GFX.h>
#include <Adafruit_ST7789.h> 
#include <avr/interrupt.h>
#include <stdint.h>

#include "dyno_framework.h"
#include "sensors.h"
#include "pins.h"

#define MOSI_P 11  //receive data
#define MISO_P 12 //sending data
#define SCK_P 13  //clock signal
#define DC_P  9   //data selection
#define CS_P   10   //pin controller, connect to slave
#define RES_P 7   //pin for reset signal
#define IM0_P     // IM0=0, IM1=1 
#define IM1_P    //4 line 8 bit serial mode
   


// ****************************************************************************
// SPISettings settings = SPISettings(1000000, MSBFIRST, SPI_MODE0);//setting update to the following line:

SPISettings settings = SPISettings(6000000, MSBFIRST, SPI_MODE0); //SPI packet formating and clock settings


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
const uint32_t TURN_OFF_DIS=0x28u;
const uint32_t TURN_ON_DIS=0x29u;
const uint32_t EXIT_SLEEP=0x11u;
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


void sendPixel(int x, int y, uint16_t color)
{
    sendCommand(COL_ADD);
    sendData(x>>8);
    sendData(x & 0xFF);
    sendData(x>>8);
    sendData(x & 0xFF);

    sendCommand(ROW_ADD);
    sendData(y>>8);
    sendData(y & 0xFF);
    sendData(y>>8);
    sendData(y & 0xFF);

    sendCommand(MEMO_WRI);
    sendData(color >> 8);
    sendData(color & 0xFF);
}

//Help function to generate a color based on coordinates(ChatGPT)
//Modify to have specific color for each data
uint16_t getColor(int x, int y)
{
    uint8_t r=x;
    uint8_t g=y;
    uint8_t b=0;
    return ((r>>3) << 11) | ((g>2) <<5) |(b>>3);

}

// millis

unsigned long starttime1=0;// variable to store the start time
unsigned long target=1000; //how often the code should update
void SPI_init(uint8_t, uint8_t, uint8_t);
void config_chip(void);
int SPI_chip_read(uint16_t);

// Adafruit_ST7789 tft= Adafruit_ST7789(CS_P, DC_P, RES_P);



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
    sendCommand(TURN_OFF_DIS);//Turn off display
        Serial.println("off done");

    sendCommand(EXIT_SLEEP);//Exit sleep mode
    sendCommand(MEMO_ACCESS); //MADCTL: memory sendData access control Old: 0x88 
    sendData(0x88); 
    sendCommand(PIXEL_FORMAT);
    sendData(0x66); //COLMOD: Interface Pixel format (18-bits per pixel @ 262K colors)
    sendCommand(PORCH_SET);
    sendData(0x0C);
    sendData(0x0C);
    sendData(0x00);
    sendData(0x33);
    sendData(0x33); //PORCTRK: Porch setting
    sendCommand(GATE_CTRL);
    sendData(0x35); //GCTRL: Gate Control
    sendCommand(VCOM_SET);
    sendData(0x2B); //VCOMS: VCOM setting
    sendCommand(LCM_CONT);
    sendData(0x2C); //LCMCTRL: LCM Control
    sendCommand(VDV_VRH);
    sendData(0x01);
    sendData(0xFF); //VDVVRHEN: VDV and VRH sendCommand Enable
    sendCommand(VRH_SET);
    sendData(0x11); //VRHS: VRH set
    sendCommand(VDV_SET);
    sendData(0x20); //VDVS: VDV Set
    sendCommand(FRAME_CTRL);
    sendData(0x0F); //FRCTRL2: Frame Rate control in normal mode 
    sendCommand(POWER_CTRL);
    sendData(0xA4);
    sendData(0xA1);//PWCTRL1: Power Control 1
    sendCommand(POS_VOL_GAM_CTRL);
    sendData(0xD0);
    sendData(0x00);
    sendData(0x05);
    sendData(0x0E);
    sendData(0x15);
    sendData(0x0D);
    sendData(0x37);
    sendData(0x43);
    sendData(0x47);
    sendData(0x09);
    sendData(0x15);
    sendData(0x12);
    sendData(0x16);
    sendData(0x19); //PVGAMCTRL: Positive Voltage Gamma control
    sendCommand(NEG_VOL_GAM_CTRL);
    sendData(0xD0);
    sendData(0x00);
    sendData(0x05);
    sendData(0x0D);
    sendData(0x0C);
    sendData(0x06);
    sendData(0x2D);
    sendData(0x44);
    sendData(0x40);
    sendData(0x0E);
    sendData(0x1C);
    sendData(0x18);
    sendData(0x16);
    sendData(0x19); //NVGAMCTRL: Negative Voltage Gamma Control
    sendCommand(X_ADDRESS);
    sendData(0x00);
    sendData(0x00);
    sendData(0x00);
    sendData(0xEF); //X address set
    sendCommand(Y_ADDRESS);
    sendData(0x00);
    sendData(0x00);
    sendData(0x01);
    sendData(0x3F); //Y address set
    sendCommand(0x29);  
    delay(10);      

    
    // ******************************************************
    config_chip(); //this line was for my specific code. It is not applicable here
    Serial.println("Done Init");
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
    
    

    /*sendCommand(PIXEL_FORMAT)
    sendData(01100110);*/ // send the first parameter 
    //262K of RGB interface 0b because it is a binary number

   /*unsigned long currenttime1=millis();// save the time after 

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
    }*/
   //Serial.println('Start loop');
  //void test();
    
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

/*for (int i=0; i<128;i++){
    for (int j=0; j<128;j++){
        uint16_t color=getColor(i,j);
        sendpixel(i,j,color);
        }
    }
}
*/