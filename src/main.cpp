#include <Arduino.h>
#include <SPI.h>
#include<Arduino_GFX.h>
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789

#include <dyno_framework.h>
#include <sensor.h>
#include <pins.h>
#include <DataSaver.h>


#define MISO 12 //sending data
#define MOSI 11  //receive data
#define SCLK 13  //clock signal
#define DC   9   //data selection
#define CS   8   //pin controller
#define SS   10  //connect to slave
#define RES 7   //pin for reset signal
#define IM1 5   //4 line 8 bit serial mode

//define colors
#define BLACK  0x0000
#define BLUE   0x001F
#define RED    0xF800
#define GREEN  0x07E0
#define CYAN   0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF
   
Adafruit_ST7789 display= Adafruit_ST7789(CS, DC, RES);

//#define IMO 6   //3 line 9 bit serial mode
/*
#define LED1 
#define LED2 
#define LED3 
#define LED4 
#define LEDA */




void setup(void){
//intitalizing pinMode
pinMode(MISO, OUTPUT);
pinMode(MOSI, OUTPUT);
pinMode(SCLK, OUTPUT);
pinMode(DC, OUTPUT);
pinMode(CS, OUTPUT);
pinMode(RES, OUTPUT);
pinMode(IM1, OUTPUT);
pinMode(SS, INPUT);

Serial.begin(9600);


}

void loop(){
display.setCursor(0,0);

}

//1 loop for rpm left
void rpm_left(){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 config_old= SPI.transfer(read_rpm_l);
 SPI.transfer(config_old & !(1<<6)); 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);

}

// 2 loop for rpm right
void rpm_right(){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 config_old= SPI.transfer(read_rpm_r);
 SPI.transfer(config_old & !(1<<6)); 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

//3 loop for rpm engine
void rpm_engine(){

digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 config_old= SPI.transfer(read_rpm_e);
 SPI.transfer(config_old & !(1<<6)); 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);

}

//4 loop for tps sensor
void tps(){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 config_old= SPI.transfer(read_tps);
 SPI.transfer(config_old & !(1<<6)); 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

//5 loop for belt's temperature
void belt_temp(){

digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 config_old= SPI.transfer(read_belt_temp);
 SPI.transfer(config_old & !(1<<6)); 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);

}

//6 loop for primary belt diameter
void pri_belt(){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 config_old= SPI.transfer(read_pri_belt);
 SPI.transfer(config_old & !(1<<6)); 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

//7 loop for secondary belt diameter
void sec_belt_dia(){
 digitalWrite(CS, LOW);
 digitalWrite(RES, HIGH);
 config_old= SPI.transfer(read_sec_belt);
 SPI.transfer(config_old & !(1<<6)); 
 digitalWrite(CS, HIGH);
 digitalWrite(RES, HIGH);
}

