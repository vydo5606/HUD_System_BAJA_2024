#include <Arduino.h>
#include <SPI.h>
#include<Arduino_GFX.h>
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <avr/interrupt.h>

#include "dyno_framework.h"
#include "sensors.h"
#include "pins.h"
//#include "DataSaver.h"


#define MISO 12 //sending data
#define MOSI 11  //receive data
#define SCLK 13  //clock signal
#define DC   9   //data selection
#define CS   8   //pin controller
#define SS   10  //connect to slave
#define RES 7   //pin for reset signal
#define IM0 4    // IM0=0, IM1=1 
#define IM1 5   //4 line 8 bit serial mode
   

//SPISettings settings = SPISettings(5000000, MSBFIRST, SPI_MODE1);


void command(unsigned int d)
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
            digitalWrite(MOSI,HIGH);
         }
        else
        {
            digitalWrite(MOSI,LOW);
        }
        digitalWrite(SCLK, HIGH); //Data clocked in on rising edge
        d = d << 1; //shift byte value over by one bit
    }
    digitalWrite(CS, HIGH); //disabling controller
}
/*******************************************************************************/
void data(unsigned int d)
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
            digitalWrite(MOSI, HIGH); //Sending bit as 1 }
        }
        else 
        {
            digitalWrite(MOSI, LOW); //Sending bit as 0
        }
    digitalWrite(SCLK, HIGH); //Data clocked in on rising edge 
    d = d << 1; //shift byte value over by one bit
    }
 digitalWrite(CS, HIGH); //disabling controller
}

// millis

unsigned long starttime1=0;// variable to store the start time
unsigned long target=1000; //how often the code should update

void setup(){
//intitalizing pinMode
pinMode(MOSI, OUTPUT);
pinMode(SCLK, OUTPUT);
pinMode(DC, OUTPUT);
pinMode(CS, OUTPUT);
pinMode(RES, OUTPUT);
pinMode(RES, HIGH);
pinMode(IM1, OUTPUT);
pinMode(SS, INPUT);
Serial.begin(9600);

//Factory initialization
command(0x28);//Turn off display
command(0x11);//Exit sleep mode
command(0x36);
data(0x88); //MADCTL: memory data access control Old: 0x88
command(0x3A);
data(0x66); //COLMOD: Interface Pixel format (18-bits per pixel @ 262K colors)
command(0xB2);
data(0x0C);
data(0x0C);
data(0x00);
data(0x33);
data(0x33); //PORCTRK: Porch setting
command(0xB7);
data(0x35); //GCTRL: Gate Control
command(0xBB);
data(0x2B); //VCOMS: VCOM setting
command(0xC0);
data(0x2C); //LCMCTRL: LCM Control
command(0xC2);
data(0x01);
data(0xFF); //VDVVRHEN: VDV and VRH Command Enable
command(0xC3);
data(0x11); //VRHS: VRH set
command(0xC4);
data(0x20); //VDVS: VDV Set
command(0xC6);
data(0x0F); //FRCTRL2: Frame Rate control in normal mode command(0xD0);
data(0xA4);
data(0xA1);//PWCTRL1: Power Control 1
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
data(0x19); //PVGAMCTRL: Positive Voltage Gamma control
command(0xE1);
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
command(0x39);
}

void loop(){
// from Luke's sensors code

 void read_rpm_sensor(int);
 void read_rpm1(int);
 void read_rpm2(int);
 void read_tps(int);
 void read_belt_temp(int);
 void read_belt_diameter_primary(int);
 void read_belt_diameter_secondary(int);
 void read_belt_speed(int);

 void isr_secondary_rpm(void);
 void isr_engine_rpm(void);
 void isr_belt_start(void);
 void isr_belt_stop(void);
 void populate_sensor_info(void); //show all the sensor's value
 
  
 //direction to read value
 command(0x36);
 data(000000); //top to bottom,left to right,normal mode,refresh top to bottom,RGB,refresh left to right
 void wheel_rpm(void);
 void rpm_engine(void);
 void tps(void);
 void belt_temp(void);
 void pri_belt_dia(void);
 void sec_belt_dia(void);
 void belt_speed(void);

 command(0x12);//turn on normal display, always on
 command(0x39);// idle mode on
 //interface pixel format
 command(0x3A);
 data(0b01100110);// send the f irst parameter //262K of RGB interface 0b because it is a binary number
command(0x29);// display the info

 unsigned long currenttime1=millis();// save the time after 

 if ((currenttime1-starttime1) >= target){
       //starttime1=currenttime1-starttime1;
     Serial.print("Start time 1 ");Serial.print("\t");Serial.println(starttime1);
    //Serial.print("Current time 1");Serial.println(currenttime1);
   // Serial.print("Duration ");Serial.print("\t");Serial.println(currenttime1-starttime1);
    void wheel_rpm(void);
    void rpm_engine(void);
    void tps(void);
    void belt_temp(void);
    void pri_belt_dia(void);
    void sec_belt_dia(void);
    void belt_speed(void);
    starttime1=millis();

    }


}


// define direction/ column and row address/memory write /memory read/ column and row address/
// display on
//Google to know the hex number
//240 columns and 320 lines

void update(void){

}
//0 loop for rpm wheel
 void wheel_rpm(void){

 digitalWrite(CS, LOW);
 digitalWrite(RES, LOW);

 command(0x2C); // receive data
 data(sensors[0].min_reading); //wheel rpm import data
 command(0x2E); //read data
 data(sensors[0].min_reading);
 command(0xF0); //columns 
 data(0x00);
 data(0x77); //77
 command(0x140); //row 
 data(0x00);
 data(0x63); //99
  command(0x29);


 
 

 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);

 

}

// 1 loop for rpm engine
void rpm_engine(void){
 digitalWrite(CS, LOW);
 digitalWrite(RES, LOW);
 void read_rpm_sensor(int); //Luke's code for sensor
 void read_rpm2(int);

 command(0x2C); // receive data
 data(sensors[1].value); //data for rpm engine
 command(0x2E); //read data
 command(0xF0); //columns 
 data(0x78);//78
 data(0xF0); //240
 
 command(0x140); //row 
 data(0x00);//00
 data(0x63); //63

 


 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}



//2 loop for tps sensor
void tps(void){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(0x2C); // receive data
 data(sensors[2].value); //data for tps
 command(0x2E); //read data

 command(0xF0); //columns 
 data(0x00);
 data(0x4F); //77
 
 command(0x140); //row 
 data(0xDC);//220
 data(0x140); //320

 

 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

//3 loop for belt's temperature
void belt_temp(void){

 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(0x2C); // receive data
 data(sensors[3].value); //get value for temp sensor
 command(0x2E); //read data

 command(0xF0); //columns 
 data(0x50);//80
 data(0xA0); //160
 
 command(0x140); //row 
 data(0xDC);//220
 data(0x140); //320

 
 

 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);

}

//4 loop for primary belt diameter
void pri_belt_dia(void){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(0x2C); // receive data
 data(sensors[4].value); //get value for primary belt diameter
 command(0x2E); //read data

 command(0xF0); //columns 
 data(0x00);
 data(0x77); //77
 
 command(0x140); //row 
 data(0x64);//64
 data(0xDB); //219

 


 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

//5 loop for secondary belt diameter
void sec_belt_dia(void){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(0x2C); // receive data
 data(sensors[5].value); //get value for secondary belt diameter
 command(0x2E); //read data

 command(0xF0); //columns 
 data(0x78);//78
 data(0xF0); //240
 
 command(0x140); //row 
 data(0x64);//100
 data(0xDB); //219

 

 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}
//6 loop for belt speed
void belt_speed(void){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 

 command(0x2C); // receive data
 data(sensors[5].value); //get value for belt speed
 command(0x2E); //read data

 command(0xF0); //columns 
 data(0xA1);//161
 data(0xF0); //240
 
 command(0x140); //row 
 data(0xDC);//220
 data(0x140); //320
 
 
 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
 
}
