#include <Arduino.h> //to use for String
#include <Adafruit_ST7789.h> 

#include <displayUpTime.h>
#include <SPI_transfer.h>
#include <window.h>

/*This file is for the different windows of the screen*/


Window screen_1; //global variable: save time to process data
Window screen_2;
Window screen_3;
Window screen_4;
Window screen_5;

/*String data_1;
void input_data()
{
    for (int i=0; i<10; i++)
    {
        String data_1=String(i);
        
    }
}*/

void setup_window_1()
{
    screen_1.window_id=1;
    tft.setTextSize(2);
    
    //1
    screen_1.rows[0].static_label = "Engine Speed";
    screen_1.rows[0].dynamic_label = "";
    screen_1.rows[0].id = 0;

    //2
    screen_1.rows[1].static_label = "Vehicle Speed";
    screen_1.rows[1].dynamic_label = "";
    screen_1.rows[1].id = 1;
    
    //3
    screen_1.rows[2].static_label = "Mode";
    screen_1.rows[2].dynamic_label = "";
    screen_1.rows[2].id = 2;

    //4
    screen_1.rows[3].static_label = "Voltage";
    screen_1.rows[3].dynamic_label = "";
    screen_1.rows[3].id = 3;


    //Print static label
    /*tft.setCursor(5,cord_y);
    tft.println(screen_1.rows[0].static_label);
    tft.setCursor(160, cord_y);
    tft.println(screen_1.rows[1].static_label);
    tft.setCursor(10,180);
    tft.println(screen_1.rows[2].static_label);
    tft.setCursor(165,180);
    tft.println(screen_1.rows[3].static_label);*/
    

   
};


void setup_window_2()
{
    screen_2.window_id = 2;
    //1
    //screen_2.rows[0].static_label = "";
    screen_2.rows[0].dynamic_label = "";
    screen_2.rows[0].id = 0;

    //2
    screen_2.rows[1].static_label = "Position";
    screen_2.rows[1].dynamic_label = "";
    screen_2.rows[1].id = 1;
    
    //3
    screen_2.rows[2].static_label = "Fan Enable";
    screen_2.rows[2].dynamic_label = "";
    screen_2.rows[2].id = 2;

    //4
    screen_2.rows[3].static_label = "Temperature A";
    screen_2.rows[3].dynamic_label = "";
    screen_2.rows[3].id = 3;

    //5
    screen_2.rows[4].static_label = "Temperature B";
    screen_2.rows[4].dynamic_label = "";
    screen_2.rows[4].id = 4;

    //6
    screen_2.rows[5].static_label = "Temperature C";
    screen_2.rows[5].dynamic_label = "";
    screen_2.rows[5].id = 5;

    //7
    screen_2.rows[6].static_label = "Error";
    screen_2.rows[6].dynamic_label = "";
    screen_2.rows[6].id = 6;

    //8
    screen_2.rows[7].static_label = "Sleep Active";
    screen_2.rows[7].dynamic_label = "";
    screen_2.rows[7].id = 7;

    //Print static label
    /*tft.setCursor(0,cord_y);
    tft.println(screen_2.rows[0].static_label);
    

    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_2.rows[i].static_label);
        
    }*/
   
};

void setup_window_3()
{
    screen_3.window_id = 3;
    //1
    screen_3.rows[0].static_label = "Master ID";
    screen_3.rows[0].dynamic_label = "";
    screen_3.rows[0].id = 0;

    //2
    screen_3.rows[1].static_label = "Belt Speed";
    screen_3.rows[1].dynamic_label = "";
    screen_3.rows[1].id = 1;
    
    //3
    screen_3.rows[2].static_label = "Belt Slip";
    screen_3.rows[2].dynamic_label = "";
    screen_3.rows[2].id = 2;

    //4
    screen_3.rows[3].static_label = "Fan Current";
    screen_3.rows[3].dynamic_label = "";
    screen_3.rows[3].id = 3;

    //5
    screen_3.rows[4].static_label = "TBD";
    screen_3.rows[4].dynamic_label = "";
    screen_3.rows[4].id = 4;

    //6
    screen_3.rows[5].static_label = "TBD";
    screen_3.rows[5].dynamic_label = "";
    screen_3.rows[5].id = 5;

    //7
    screen_3.rows[6].static_label = "TBD";
    screen_3.rows[6].dynamic_label = "";
    screen_3.rows[6].id = 6;

    //8
    screen_3.rows[7].static_label = "TBD";
    screen_3.rows[7].dynamic_label = "";
    screen_3.rows[7].id = 7;
    
   //Print static label
    /*tft.setCursor(0,cord_y);
    tft.println(screen_3.rows[0].static_label);
    
    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_3.rows[i].static_label);
        
    }*/
};

void setup_window_4()
{
    screen_4.window_id = 4;
    //1
    screen_4.rows[0].static_label = "Run Time";
    screen_4.rows[0].dynamic_label = "";
    screen_4.rows[0].id = 0;

    //2
    screen_4.rows[1].static_label = "LCD CU Error";
    screen_4.rows[1].dynamic_label = "";
    screen_4.rows[1].id = 1;
    
    //3
    screen_4.rows[2].static_label = "Input 0";
    screen_4.rows[2].dynamic_label = "";
    screen_4.rows[2].id = 2;

    //4
    screen_4.rows[3].static_label = "Input 1";
    screen_4.rows[3].dynamic_label = "";
    screen_4.rows[3].id = 3;

    //5
    screen_4.rows[4].static_label = "Input 2";
    screen_4.rows[4].dynamic_label = "";
    screen_4.rows[4].id = 4;

    //6
    screen_4.rows[5].static_label = "Input 3";
    screen_4.rows[5].dynamic_label = "";
    screen_4.rows[5].id = 5;

    //7
    screen_4.rows[6].static_label = "Input 4";
    screen_4.rows[6].dynamic_label = "";
    screen_4.rows[6].id = 6;

    //8
    screen_4.rows[7].static_label = "Input 5";
    screen_4.rows[7].dynamic_label = "";
    screen_4.rows[7].id = 7;

    //Print static label
    /*tft.setCursor(0,cord_y);
    tft.println(screen_4.rows[0].static_label);
    
    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_4.rows[i].static_label);
        
    }*/
   
};

void setup_window_5()
{
    screen_5.window_id = 5;
    //1
    screen_5.rows[0].static_label = "TBD";
    screen_5.rows[0].dynamic_label = "";
    screen_5.rows[0].id = 0;

    //2
    screen_5.rows[1].static_label = "TBD";
    screen_5.rows[1].dynamic_label = "";
    screen_5.rows[1].id = 1;
    
    //3
    screen_5.rows[2].static_label = "TBD";
    screen_5.rows[2].dynamic_label = "";
    screen_5.rows[2].id = 2;

    //4
    screen_5.rows[3].static_label = "TBD";
    screen_5.rows[3].dynamic_label = "";
    screen_5.rows[3].id = 3;

    //5
    screen_5.rows[4].static_label = "TBD";
    screen_5.rows[4].dynamic_label = "";
    screen_5.rows[4].id = 4;

    //6
    screen_5.rows[5].static_label = "TBD";
    screen_5.rows[5].dynamic_label = "";
    screen_5.rows[5].id = 5;

    //7
    screen_5.rows[6].static_label = "TBD";
    screen_5.rows[6].dynamic_label = "";
    screen_5.rows[6].id = 6;

    //8
    screen_5.rows[7].static_label = "TBD";
    screen_5.rows[7].dynamic_label = "";
    screen_5.rows[7].id = 7;

    //Print static label
    /*tft.setCursor(0,cord_y);
    tft.println(screen_5.rows[0].static_label);
    
    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_5.rows[i].static_label);
        
    }*/

   
};