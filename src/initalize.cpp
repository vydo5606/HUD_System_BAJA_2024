#include <Arduino.h>
#include <SPI.h>
#include<Arduino_GFX.h>
#include <Adafruit_ST7789.h>



#define MISO 12 //sending data
#define MOSI 11  //receive data
#define SCLK 13  //clock signal
#define DC   9   //data selection
#define CS   8   //pin controller
#define SS   10  //connect to slave
#define RES 7   //pin for reset signal
#define IM1 5   //4 line 8 bit serial mode


command(unsigned int d)
{
unsigned char i;
unsigned char mask = 0x80;
digitalWrite(DC, LOW); //Setting Data/command pin to command 
digitalWrite(CS, LOW); //Enabling controller
//For loop to pass data one bit at a time 
for(i=0;i<8;i++)
{
digitalWrite(SCLK, LOW); //Setting clock low
//Determine if 1 or zero
if((d & mask) >> 7 == 1)
{
digitalWrite(MOSI, HIGH); //Sending bit as 1 
}
else 
{
digitalWrite(MOSI, LOW); //Sending bit as 0
}
digitalWrite(SCLK, HIGH); //Data clocked in on rising edge
d = d << 1; //shift byte value over by one bit
}
digitalWrite(CS, HIGH); //disabling controller
} /*******************************************************************************/
 data(unsigned int d)
{
unsigned char i;
unsigned char mask = 0x80;
digitalWrite(DC, HIGH); //Setting Data/command pin to data 
digitalWrite(CS, LOW); //Enabling controller
//For loop to pass data one bit at a time in each byte 
for(i=0;i<8;i++)
{
digitalWrite(SCLK, LOW); //Setting clock low
//Determine if 1 or 0
if((d & mask) >> 7 == 1)
{
digitalWrite(MOSI, HIGH); //Sending bit as 1 
}
else 
{
digitalWrite(MOSI, LOW); //Sending bit as 0
}
digitalWrite(SCLK, HIGH); //Data clocked in on rising edge d = d << 1; //shift byte value over by one bit
}
digitalWrite(CS, HIGH); //disabling controller
}
/*******************************************************************************/

void setup() {
  pinMode(SCLK, OUTPUT);
  pinMode(MOSI, OUTPUT);
  pinMode(DC, OUTPUT);
  pinMode(CS, OUTPUT);
  pinMode(RES, OUTPUT);
  digitalWrite(RES, HIGH);
  //Factory initialization
  command(0x28);//Turn off display
  command(0x11);//Exit sleep mode
  command(0x36);
data(0x88);
command(0x3A);
data(0x66);
command(0xB2);
data(0x0C);
data(0x0C);
data(0x00);
data(0x33);
data(0x33);
command(0xB7);
data(0x35);
command(0xBB);
data(0x2B);
command(0xC0);
data(0x2C);
command(0xC2);
data(0x01);
data(0xFF);
command(0xC3);
data(0x11);
command(0xC4);
data(0x20); //VDVS: VDV Set
command(0xC6);
//MADCTL: memory data access control Old: 0x88
//COLMOD: Interface Pixel format (18-bits per pixel @ 262K colors)
//PORCTRK: Porch setting
//GCTRL: Gate Control
//VCOMS: VCOM setting
//LCMCTRL: LCM Control
//VDVVRHEN: VDV and VRH Command Enable
//VRHS: VRH set
data(0x0F); //FRCTRL2: Frame Rate control in normal mode command(0xD0);
data(0xA4);
data(0xA1);
command(0xE0);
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
data(0x19);
command(0xE1);
data(0xD0);
data(0x00);
data(0x05);
data(0x0D);
data(0x0C);
data(0x06);//PWCTRL1: Power Control 1//PVGAMCTRL: Positive Voltage Gamma control
  data(0x2D);
  data(0x44);
  data(0x40);
  data(0x0E);
  data(0x1C);
  data(0x18);
  data(0x16);
  data(0x19);
  command(0x2A);
  data(0x00);
  data(0x00);
  data(0x00);
  data(0xEF); //X address set
  command(0x2B);
  data(0x00);
  data(0x00);
  data(0x01);
  data(0x3F); //Y address set
  command(0x29);
  delay(10);
}