#include <Arduino.h>
#include <SPI.h>
#include<Arduino_GFX.h>
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <avr/interrupt.h>
#include <stdint.h>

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

const uint32_t turn_off_dis=0x28;
const uint32_t turn_on_dis=0x29;
const uint32_t exit_sleep=0x11;
const uint32_t memo_access=0x36;
const uint32_t pixel_format = 0x3A;
const uint32_t porch_set= 0xB2;
const uint32_t gate_ctrl=0xB7;
const uint32_t vcom_set=0xBB;
const uint32_t lcm_cont=0xC0;;
const uint32_t  vdv_vrh=0xC2;
const uint32_t  vrh_set=0xC3;
const uint32_t  vdv_set=0xC4;
const uint32_t frame_ctrl=0xC6;
const uint32_t power_ctrl=0xD0;
const uint32_t pos_vol_gam_ctrl=0xE0;
const uint32_t neg_vol_gam_ctrl=0xE1;
const uint32_t x_address=0x2A;
const uint32_t y_address=0x2B;
const uint32_t memo_wri=0x2C;
const uint32_t memo_rea=0x2E;
const uint32_t col_add=0xF0;
const uint32_t row_add=0x2B;

// millis

unsigned long starttime1=0;// variable to store the start time
unsigned long target=1000; //how often the code should update

void setup()
{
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
 command(turn_off_dis);//Turn off display
 command(exit_sleep);//Exit sleep mode
 command(memo_access);
 data(0x88); //MADCTL: memory data access control Old: 0x88
 command(pixel_format);
 data(0x66); //COLMOD: Interface Pixel format (18-bits per pixel @ 262K colors)
 command(porch_set);
 data(0x0C);
 data(0x0C);
 data(0x00);
 data(0x33);
 data(0x33); //PORCTRK: Porch setting
 command(gate_ctrl);
 data(0x35); //GCTRL: Gate Control
 command(vcom_set);
 data(0x2B); //VCOMS: VCOM setting
 command(lcm_cont);
 data(0x2C); //LCMCTRL: LCM Control
 command(vdv_vrh);
 data(0x01);
 data(0xFF); //VDVVRHEN: VDV and VRH Command Enable
 command(vrh_set);
 data(0x11); //VRHS: VRH set
 command(vdv_set);
 data(0x20); //VDVS: VDV Set
 command(frame_ctrl);
 data(0x0F); //FRCTRL2: Frame Rate control in normal mode 
 command(power_ctrl);
 data(0xA4);
 data(0xA1);//PWCTRL1: Power Control 1
 command(pos_vol_gam_ctrl);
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
 command(neg_vol_gam_ctrl);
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
 command(x_address);
 data(0x00);
 data(0x00);
 data(0x00);
 data(0xEF); //X address set
 command(y_address);
 data(0x00);
 data(0x00);
 data(0x01);
 data(0x3F); //Y address set
 command(0x29);  
 delay(10);
 command(0x39);
}      

void loop()
{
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
 command(pixel_format);
 data(0b01100110);// send the f irst parameter //262K of RGB interface 0b because it is a binary number
 command(0x29);// display the info

 unsigned long currenttime1=millis();// save the time after 

 if ((currenttime1-starttime1) >= target)
 {
      
     Serial.print("Start time 1 ");Serial.print("\t");Serial.println(starttime1);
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

 //0 loop for rpm wheel
void wheel_rpm(void)
 {

 digitalWrite(CS, LOW);
 digitalWrite(RES, LOW);

 command(memo_wri); // receive data
 data(sensors[0].min_reading); //wheel rpm import data
 command(memo_rea); //read data
 data(sensors[0].min_reading);
 command(col_add); //columns 
 data(0x00);
 data(0x77); //77
 command(row_add); //row 
 data(0x00);
 data(0x63); //99
 command(turn_on_dis);


 
 

 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);

 

}

// 1 loop for rpm engine
void rpm_engine(void)
{
 digitalWrite(CS, LOW);
 digitalWrite(RES, LOW);
 void read_rpm_sensor(int); //Luke's code for sensor
 void read_rpm2(int);

 command(memo_wri); // receive data
 data(sensors[1].value); //data for rpm engine
 command(memo_rea); //read data
 command(col_add); //columns 
 data(0x78);//78
 data(0xF0); //240
 
 command(row_add); //row 
 data(0x00);//00
 data(0x63); //63
 command(turn_on_dis);

 


 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}



//2 loop for tps sensor
void tps(void)
{
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(memo_wri); // receive data
 data(sensors[2].value); //data for tps
 command(memo_rea); //read data

 command(col_add); //columns 
 data(0x00);
 data(0x4F); //77
 
 command(row_add); //row 
 data(0xDC);//220
 data(0x140); //320
 command(turn_on_dis);

 

 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

//3 loop for belt's temperature
void belt_temp(void)
{

 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(memo_wri); // receive data
 data(sensors[3].value); //get value for temp sensor
 command(memo_rea); //read data

 command(col_add); //columns 
 data(0x50);//80
 data(0xA0); //160
 
 command(row_add); //row 
 data(0xDC);//220
 data(0x140); //320
 command(turn_on_dis);

 
 

 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);

}

//4 loop for primary belt diameter
void pri_belt_dia(void)
{
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(memo_wri); // receive data
 data(sensors[4].value); //get value for primary belt diameter
 command(memo_rea); //read data

 command(col_add); //columns 
 data(0x00);
 data(0x77); //77
 
 command(row_add); //row 
 data(0x64);//64
 data(0xDB); //219

command(turn_on_dis);



 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

//5 loop for secondary belt diameter
void sec_belt_dia(void)
{
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 
 command(memo_wri); // receive data
 data(sensors[5].value); //get value for secondary belt diameter
 command(memo_rea); //read data

 command(col_add); //columns 
 data(0x78);//78
 data(0xF0); //240
 
 command(row_add); //row 
 data(0x64);//100
 data(0xDB); //219
 command(turn_on_dis);

 

 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}
//6 loop for belt speed
void belt_speed(void)
 {
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 

 command(memo_wri); // receive data
 data(sensors[5].value); //get value for belt speed
 command(memo_rea); //read data

 command(col_add); //columns 
 data(0xA1);//161
 data(0xF0); //240
 
 command(row_add); //row 
 data(0xDC);//220
 data(0x140); //320
 command(turn_on_dis);

 
 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
 
}
