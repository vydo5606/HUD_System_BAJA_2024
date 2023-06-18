#include <Arduino.h>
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
    
};

Window screen_1;//global variable

void print_label() //to print label
{
    int y_axis = 35;
    tft.setTextColor(COLOR_CYAN);
    tft.setCursor(0,y_axis);
    tft.println(screen_1.rows[0].static_label);
    tft.println(screen_1.rows[0].dynamic_label);

    for (int i=1; i<8; i++)
    {
        y_axis=y_axis+25;
        tft.setCursor(0,y_axis);
        tft.println(screen_1.rows[i].static_label);
        tft.println(screen_1.rows[i].dynamic_label);
    }
}


void window_1()
{
    int window_id = 1; //define window ID
    
    //1
    screen_1.rows[0].static_label = "Custom Message";
    screen_1.rows[0].dynamic_label = "";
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

    print_label();

   
};

void window_2()
{
    int window_id = 2;
    //1
    screen_1.rows[0].static_label = "Custom Message";
    screen_1.rows[0].dynamic_label = "";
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

    print_label();
    
   
};

void window_3()
{
    int window_id = 3;
    //1
    screen_1.rows[0].static_label = "Custom Message";
    screen_1.rows[0].dynamic_label = "";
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

    print_label();    
   
};

void window_4()
{
    int window_id = 4;
    //1
    screen_1.rows[0].static_label = "Custom Message";
    screen_1.rows[0].dynamic_label = "";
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

    print_label();
   
};

void window_5()
{
    int window_id = 5;
    //1
    screen_1.rows[0].static_label = "Custom Message";
    screen_1.rows[0].dynamic_label = "";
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

    print_label();

   
};