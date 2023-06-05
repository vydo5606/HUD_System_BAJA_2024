#include <Arduino.h>

#include <displayUpTime.h>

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

    tft.setTextColor(COLOR_CYAN);
    tft.println(screen_1.ID0);
    tft.println(screen_1.ID1);
    tft.println(screen_1.ID2);
    tft.println(screen_1.ID3);
    tft.println(screen_1.ID4);
    tft.println(screen_1.ID5);
    tft.println(screen_1.ID6);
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