/*This file is for the different windows of the screen*/

#include <Arduino.h> //to use for String
#include <Adafruit_ST7789.h> 

#include "displayUpTime.h"
#include "SPI_transfer.h"
#include "window.h"
#include "WindowManager.h"

// Window window;
void setup_window_1(Window& window)
{
    window.window_format = WindowFormat::BIG;
    // window.window_format = WindowFormat::SMALL;

    // Serial.printf("%d\n", window.window_format);

    //1
    window.rows[0].static_label = "Engine Speed";
    window.rows[0].dynamic_label = "A";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "Vehicle Speed";
    window.rows[1].dynamic_label = "B";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "Mode";
    window.rows[2].dynamic_label = "C";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Voltage";
    window.rows[3].dynamic_label = "D";
    window.rows[3].id = 3;
    
}

void setup_window_2(Window& window)
{
    window.window_format = WindowFormat::SMALL;
    // Serial.printf("%d\n", window.window_format);


    //1
    window.rows[0].static_label = "Message";
    window.rows[0].dynamic_label = "1";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "Position";
    window.rows[1].dynamic_label = "2";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "Fan Enable";
    window.rows[2].dynamic_label = "3";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Temperature A";
    window.rows[3].dynamic_label = "4";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "Temperature B";
    window.rows[4].dynamic_label = "5";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "Temperature C";
    window.rows[5].dynamic_label = "6";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "Error";
    window.rows[6].dynamic_label = "7";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "Sleep Active";
    window.rows[7].dynamic_label = "8";
    window.rows[7].id = 7;
   
}

void setup_window_3(Window& window)
{
    window.window_format = WindowFormat::SMALL;
    // Serial.printf("%d\n", window.window_format);


    //1
    window.rows[0].static_label = "Master ID";
    window.rows[0].dynamic_label = "";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "Belt Speed";
    window.rows[1].dynamic_label = "";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "Belt Slip";
    window.rows[2].dynamic_label = "";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Fan Current";
    window.rows[3].dynamic_label = "";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "TBD";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "TBD";
    window.rows[5].dynamic_label = "";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "TBD";
    window.rows[6].dynamic_label = "";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "TBD";
    window.rows[7].dynamic_label = "";
    window.rows[7].id = 7;
    
}

void setup_window_4(Window& window)
{
    window.window_format = WindowFormat::SMALL;
    // Serial.printf("%d\n", window.window_format);

    //1
    window.rows[0].static_label = "Run Time";
    window.rows[0].dynamic_label = "";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "LCD CU Error";
    window.rows[1].dynamic_label = "";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "Input 0";
    window.rows[2].dynamic_label = "";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Input 1";
    window.rows[3].dynamic_label = "";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "Input 2";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "Input 3";
    window.rows[5].dynamic_label = "";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "Input 4";
    window.rows[6].dynamic_label = "";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "Input 5";
    window.rows[7].dynamic_label = "";
    window.rows[7].id = 7;

}

void setup_window_5(Window& window)
{
    window.window_format = WindowFormat::SMALL;
    // Serial.printf("%d\n", window.window_format);

    //1
    window.rows[0].static_label = "TBD";
    window.rows[0].dynamic_label = "";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "TBD";
    window.rows[1].dynamic_label = "";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "TBD";
    window.rows[2].dynamic_label = "";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "TBD";
    window.rows[3].dynamic_label = "";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "TBD";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "TBD";
    window.rows[5].dynamic_label = "";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "TBD";
    window.rows[6].dynamic_label = "";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "TBD";
    window.rows[7].dynamic_label = "";
    window.rows[7].id = 7;

}

// void setup_windows(Window window)
// {
//     setup_window_1(window);
//     setup_window_2(window);
//     setup_window_3(window);
//     setup_window_4(window);
//     setup_window_5(window);
// }


void Window::print_static_label_big()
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

void Window::print_static_label_small()
{
    int cord_y = 0;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_CYAN);
    tft.setCursor(0,cord_y);
    tft.println(rows[0].static_label);

    for (int i=0; i<8; i++)
    {
        cord_y=cord_y+30;
        tft.setCursor(0,cord_y);
        tft.println(rows[i].static_label);    
    }
}

void Window::print_dynamic_label_big()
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



void Window::print_dynamic_label_small()
{   
    int cord_y = 0;
    int cord_x = 220;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_GREEN);
    tft.setCursor(cord_x,cord_y);
    tft.println(rows[0].dynamic_label);

    for (int i=0; i<8; i++)
    {
        cord_y=cord_y+30;
        tft.setCursor(cord_x,cord_y);
        tft.println(rows[i].dynamic_label);
        
    }
    
}

