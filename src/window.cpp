#include <Arduino.h> //to use for String
#include <Adafruit_ST7789.h> 

#include <displayUpTime.h>
#include <SPI_transfer.h>

/*This file is for the different windows of the screen*/


class TextBox
{
    public:
    String static_label;
    String dynamic_label;
    unsigned int id;

};
class Window 
{

    
    public:
    TextBox rows[8]; //number start with 1 but when declaring an array start with 0
    int window_id;
    
};

Window screen_1; //global variable: save time to process data
Window screen_2;
Window screen_3;
Window screen_4;
Window screen_5;

int cord_y = 35; //short edge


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
    
    //1
    screen_1.rows[0].static_label = "Custom Message";
    screen_1.rows[0].dynamic_label = "data_1";
    screen_1.rows[0].id = 0;

    //2
    screen_1.rows[1].static_label = "Custom Message";
    screen_1.rows[1].dynamic_label = "";
    screen_1.rows[1].id = 0;
    
    //3
    screen_1.rows[2].static_label = "Custom Message";
    screen_1.rows[2].dynamic_label = "";
    screen_1.rows[2].id = 0;

    //4
    screen_1.rows[3].static_label = "Custom Message";
    screen_1.rows[3].dynamic_label = "";
    screen_1.rows[3].id = 0;

    //5
    screen_1.rows[4].static_label = "Custom Message";
    screen_1.rows[4].dynamic_label = "";
    screen_1.rows[4].id = 0;

    //6
    screen_1.rows[5].static_label = "Custom Message";
    screen_1.rows[5].dynamic_label = "";
    screen_1.rows[5].id = 0;

    //7
    screen_1.rows[6].static_label = "Custom Message";
    screen_1.rows[6].dynamic_label = "";
    screen_1.rows[6].id = 0;

    //8
    screen_1.rows[7].static_label = "Custom Message";
    screen_1.rows[7].dynamic_label = "";
    screen_1.rows[7].id = 0;

    //Print static label
    tft.setCursor(0,cord_y);
    tft.println(screen_1.rows[0].static_label);
    
    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_1.rows[i].static_label);
        
    }

   
};

//use a different variable for different window 


void setup_window_2()
{
    screen_2.window_id = 2;
    //1
    screen_2.rows[0].static_label = "Custom Message";
    screen_2.rows[0].dynamic_label = "";
    screen_2.rows[0].id = 0;

    //2
    screen_2.rows[1].static_label = "Custom Message";
    screen_2.rows[1].dynamic_label = "";
    screen_2.rows[1].id = 0;
    
    //3
    screen_2.rows[2].static_label = "Custom Message";
    screen_2.rows[2].dynamic_label = "";
    screen_2.rows[2].id = 0;

    //4
    screen_2.rows[3].static_label = "Custom Message";
    screen_2.rows[3].dynamic_label = "";
    screen_2.rows[3].id = 0;

    //5
    screen_2.rows[4].static_label = "Custom Message";
    screen_2.rows[4].dynamic_label = "";
    screen_2.rows[4].id = 0;

    //6
    screen_2.rows[5].static_label = "Custom Message";
    screen_2.rows[5].dynamic_label = "";
    screen_2.rows[5].id = 0;

    //7
    screen_2.rows[6].static_label = "Custom Message";
    screen_2.rows[6].dynamic_label = "";
    screen_2.rows[6].id = 0;

    //8
    screen_2.rows[7].static_label = "Custom Message";
    screen_2.rows[7].dynamic_label = "";
    screen_2.rows[7].id = 0;

    //Print static label
    tft.setCursor(0,cord_y);
    tft.println(screen_2.rows[0].static_label);
    

    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_2.rows[i].static_label);
        
    }
   
};

void setup_window_3()
{
    screen_3.window_id = 3;
    //1
    screen_3.rows[0].static_label = "Custom Message";
    screen_3.rows[0].dynamic_label = "";
    screen_3.rows[0].id = 0;

    //2
    screen_3.rows[1].static_label = "Custom Message";
    screen_3.rows[1].dynamic_label = "";
    screen_3.rows[1].id = 0;
    
    //3
    screen_3.rows[2].static_label = "Custom Message";
    screen_3.rows[2].dynamic_label = "";
    screen_3.rows[2].id = 0;

    //4
    screen_3.rows[3].static_label = "Custom Message";
    screen_3.rows[3].dynamic_label = "";
    screen_3.rows[3].id = 0;

    //5
    screen_3.rows[4].static_label = "Custom Message";
    screen_3.rows[4].dynamic_label = "";
    screen_3.rows[4].id = 0;

    //6
    screen_3.rows[5].static_label = "Custom Message";
    screen_3.rows[5].dynamic_label = "";
    screen_3.rows[5].id = 0;

    //7
    screen_3.rows[6].static_label = "Custom Message";
    screen_3.rows[6].dynamic_label = "";
    screen_3.rows[6].id = 0;

    //8
    screen_3.rows[7].static_label = "Custom Message";
    screen_3.rows[7].dynamic_label = "";
    screen_3.rows[7].id = 0;
    
   //Print static label
    tft.setCursor(0,cord_y);
    tft.println(screen_3.rows[0].static_label);
    
    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_3.rows[i].static_label);
        
    }
};

void window_4()
{
    screen_4.window_id = 4;
    //1
    screen_4.rows[0].static_label = "Custom Message";
    screen_4.rows[0].dynamic_label = "";
    screen_4.rows[0].id = 0;

    //2
    screen_4.rows[1].static_label = "Custom Message";
    screen_4.rows[1].dynamic_label = "";
    screen_4.rows[1].id = 0;
    
    //3
    screen_4.rows[2].static_label = "Custom Message";
    screen_4.rows[2].dynamic_label = "";
    screen_4.rows[2].id = 0;

    //4
    screen_4.rows[3].static_label = "Custom Message";
    screen_4.rows[3].dynamic_label = "";
    screen_4.rows[3].id = 0;

    //5
    screen_4.rows[4].static_label = "Custom Message";
    screen_4.rows[4].dynamic_label = "";
    screen_4.rows[4].id = 0;

    //6
    screen_4.rows[5].static_label = "Custom Message";
    screen_4.rows[5].dynamic_label = "";
    screen_4.rows[5].id = 0;

    //7
    screen_4.rows[6].static_label = "Custom Message";
    screen_4.rows[6].dynamic_label = "";
    screen_4.rows[6].id = 0;

    //8
    screen_4.rows[7].static_label = "Custom Message";
    screen_4.rows[7].dynamic_label = "";
    screen_4.rows[7].id = 0;

    //Print static label
    tft.setCursor(0,cord_y);
    tft.println(screen_4.rows[0].static_label);
    
    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_4.rows[i].static_label);
        
    }
   
};

void window_5()
{
    screen_5.window_id = 5;
    //1
    screen_5.rows[0].static_label = "Custom Message";
    screen_5.rows[0].dynamic_label = "";
    screen_5.rows[0].id = 0;

    //2
    screen_5.rows[1].static_label = "Custom Message";
    screen_5.rows[1].dynamic_label = "";
    screen_5.rows[1].id = 0;
    
    //3
    screen_5.rows[2].static_label = "Custom Message";
    screen_5.rows[2].dynamic_label = "";
    screen_5.rows[2].id = 0;

    //4
    screen_5.rows[3].static_label = "Custom Message";
    screen_5.rows[3].dynamic_label = "";
    screen_5.rows[3].id = 0;

    //5
    screen_5.rows[4].static_label = "Custom Message";
    screen_5.rows[4].dynamic_label = "";
    screen_5.rows[4].id = 0;

    //6
    screen_5.rows[5].static_label = "Custom Message";
    screen_5.rows[5].dynamic_label = "";
    screen_5.rows[5].id = 0;

    //7
    screen_5.rows[6].static_label = "Custom Message";
    screen_5.rows[6].dynamic_label = "";
    screen_5.rows[6].id = 0;

    //8
    screen_5.rows[7].static_label = "Custom Message";
    screen_5.rows[7].dynamic_label = "";
    screen_5.rows[7].id = 0;

    //Print static label
    tft.setCursor(0,cord_y);
    tft.println(screen_5.rows[0].static_label);
    
    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+25;
        tft.setCursor(0,cord_y);
        tft.println(screen_5.rows[i].static_label);
        
    }

   
};