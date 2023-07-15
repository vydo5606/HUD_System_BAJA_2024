/*This file is for the different windows of the screen*/

#include <Arduino.h> //to use for String
#include <Adafruit_ST7789.h> 

#include "displayUpTime.h"
#include "SPI_transfer.h"
#include "window.h"
#include "WindowManager.h"

unsigned long previous_time = 0;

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
    windows[0].window_id=1;
    tft.setTextSize(2);
    //Access from variable -> variable in the class
    //1
    windows[0].rows[0].static_label = "Engine Speed";
    windows[0].rows[0].dynamic_label = "A";
    windows[0].rows[0].id = 0;

    //2
    windows[0].rows[1].static_label = "Vehicle Speed";
    windows[0].rows[1].dynamic_label = "B";
    windows[0].rows[1].id = 1;
    
    //3
    windows[0].rows[2].static_label = "Mode";
    windows[0].rows[2].dynamic_label = "C";
    windows[0].rows[2].id = 2;

    //4
    windows[0].rows[3].static_label = "Voltage";
    windows[0].rows[3].dynamic_label = "D";
    windows[0].rows[3].id = 3;
    
}

void setup_window_2()
{

    windows[1].window_id = 2;

    //1
    windows[1].rows[0].static_label = "Message";
    windows[1].rows[0].dynamic_label = "1";
    windows[1].rows[0].id = 0;

    //2
    windows[1].rows[1].static_label = "Position";
    windows[1].rows[1].dynamic_label = "2";
    windows[1].rows[1].id = 1;
    
    //3
    windows[1].rows[2].static_label = "Fan Enable";
    windows[1].rows[2].dynamic_label = "3";
    windows[1].rows[2].id = 2;

    //4
    windows[1].rows[3].static_label = "Temperature A";
    windows[1].rows[3].dynamic_label = "4";
    windows[1].rows[3].id = 3;

    //5
    windows[1].rows[4].static_label = "Temperature B";
    windows[1].rows[4].dynamic_label = "5";
    windows[1].rows[4].id = 4;

    //6
    windows[1].rows[5].static_label = "Temperature C";
    windows[1].rows[5].dynamic_label = "6";
    windows[1].rows[5].id = 5;

    //7
    windows[1].rows[6].static_label = "Error";
    windows[1].rows[6].dynamic_label = "7";
    windows[1].rows[6].id = 6;

    //8
    windows[1].rows[7].static_label = "Sleep Active";
    windows[1].rows[7].dynamic_label = "8";
    windows[1].rows[7].id = 7;
   
}

void setup_window_3()
{

    windows[2].window_id = 3;
    //1
    windows[2].rows[0].static_label = "Master ID";
    windows[2].rows[0].dynamic_label = "";
    windows[2].rows[0].id = 0;

    //2
    windows[2].rows[1].static_label = "Belt Speed";
    windows[2].rows[1].dynamic_label = "";
    windows[2].rows[1].id = 1;
    
    //3
    windows[2].rows[2].static_label = "Belt Slip";
    windows[2].rows[2].dynamic_label = "";
    windows[2].rows[2].id = 2;

    //4
    windows[2].rows[3].static_label = "Fan Current";
    windows[2].rows[3].dynamic_label = "";
    windows[2].rows[3].id = 3;

    //5
    windows[2].rows[4].static_label = "TBD";
    windows[2].rows[4].dynamic_label = "";
    windows[2].rows[4].id = 4;

    //6
    windows[2].rows[5].static_label = "TBD";
    windows[2].rows[5].dynamic_label = "";
    windows[2].rows[5].id = 5;

    //7
    windows[2].rows[6].static_label = "TBD";
    windows[2].rows[6].dynamic_label = "";
    windows[2].rows[6].id = 6;

    //8
    windows[2].rows[7].static_label = "TBD";
    windows[2].rows[7].dynamic_label = "";
    windows[2].rows[7].id = 7;
    
}

void setup_window_4()
{
    windows[3].window_id = 4;

    //1
    windows[3].rows[0].static_label = "Run Time";
    windows[3].rows[0].dynamic_label = "";
    windows[3].rows[0].id = 0;

    //2
    windows[3].rows[1].static_label = "LCD CU Error";
    windows[3].rows[1].dynamic_label = "";
    windows[3].rows[1].id = 1;
    
    //3
    windows[3].rows[2].static_label = "Input 0";
    windows[3].rows[2].dynamic_label = "";
    windows[3].rows[2].id = 2;

    //4
    windows[3].rows[3].static_label = "Input 1";
    windows[3].rows[3].dynamic_label = "";
    windows[3].rows[3].id = 3;

    //5
    windows[3].rows[4].static_label = "Input 2";
    windows[3].rows[4].dynamic_label = "";
    windows[3].rows[4].id = 4;

    //6
    windows[3].rows[5].static_label = "Input 3";
    windows[3].rows[5].dynamic_label = "";
    windows[3].rows[5].id = 5;

    //7
    windows[3].rows[6].static_label = "Input 4";
    windows[3].rows[6].dynamic_label = "";
    windows[3].rows[6].id = 6;

    //8
    windows[3].rows[7].static_label = "Input 5";
    windows[3].rows[7].dynamic_label = "";
    windows[3].rows[7].id = 7;

}

void setup_window_5()
{
    windows[4].window_id = 5;

    //1
    windows[4].rows[0].static_label = "TBD";
    windows[4].rows[0].dynamic_label = "";
    windows[4].rows[0].id = 0;

    //2
    windows[4].rows[1].static_label = "TBD";
    windows[4].rows[1].dynamic_label = "";
    windows[4].rows[1].id = 1;
    
    //3
    windows[4].rows[2].static_label = "TBD";
    windows[4].rows[2].dynamic_label = "";
    windows[4].rows[2].id = 2;

    //4
    windows[4].rows[3].static_label = "TBD";
    windows[4].rows[3].dynamic_label = "";
    windows[4].rows[3].id = 3;

    //5
    windows[4].rows[4].static_label = "TBD";
    windows[4].rows[4].dynamic_label = "";
    windows[4].rows[4].id = 4;

    //6
    windows[4].rows[5].static_label = "TBD";
    windows[4].rows[5].dynamic_label = "";
    windows[4].rows[5].id = 5;

    //7
    windows[4].rows[6].static_label = "TBD";
    windows[4].rows[6].dynamic_label = "";
    windows[4].rows[6].id = 6;

    //8
    windows[4].rows[7].static_label = "TBD";
    windows[4].rows[7].dynamic_label = "";
    windows[4].rows[7].id = 7;

}

void setup_windows()
{
    setup_window_1();
    setup_window_2();
    setup_window_3();
    setup_window_4();
    setup_window_5();
}

void Window::print_static_label()
{

    int cord_y = 0;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_CYAN);
    tft.setCursor(0,cord_y);
    tft.println(rows[0].static_label);

    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+30;
        tft.setCursor(0,cord_y);
        tft.println(rows[i].static_label);
        
    }
}

void Window::print_static_label_1()
{
    int cord_y = 0;
    tft.setTextColor(COLOR_CYAN);
    tft.setTextSize(2);
    tft.setCursor(5,cord_y);
    tft.println(rows[0].static_label);
    tft.setCursor(160, cord_y);
    tft.println(rows[1].static_label);
    tft.setCursor(35,155);
    tft.println(rows[2].static_label);
    tft.setCursor(165,155);
    tft.println(rows[3].static_label);
}

void Window::print_dynamic_label()
{
    
    int cord_y = 0;
    int cord_x = 220;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_GREEN);
    tft.setCursor(cord_x,cord_y);
    tft.println(rows[0].dynamic_label);

    for (int i=1; i<8; i++)
    {
        cord_y=cord_y+30;
        tft.setCursor(cord_x,cord_y);
        tft.println(rows[i].dynamic_label);
        
    }
}

void Window::print_dynamic_label_1()
{
    int cord_y = 30;
        tft.setTextColor(COLOR_GREEN);
        tft.setTextSize(15);
        tft.setCursor(35, cord_y);
        tft.println(rows[0].dynamic_label);
        tft.setCursor(200, cord_y);
        tft.println(rows[1].dynamic_label);
        tft.setTextSize(7);
        tft.setCursor(35,180);
        tft.println(rows[2].dynamic_label);
        tft.setCursor(165,180);
        tft.println(rows[3].dynamic_label);
}

