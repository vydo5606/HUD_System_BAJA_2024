/*This file is for the different windows of the screen*/

#include <Arduino.h> //to use for String
#include <Adafruit_ST7789.h> 

#include <displayUpTime.h>
#include <SPI_transfer.h>
#include <window.h>

boolean print_once_1, print_once_2, print_once_3, print_once_4, print_once_5;
unsigned long previous_time = 0;
int window_index = 1;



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
    
};


void setup_window_2()
{
    screen_2.window_id = 2;
    //1
    screen_2.rows[0].static_label = "Message";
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


}

void Window::print_static_label()
    {
        //TextBox lines[8];
        //lines[8] = rows[8];
        int cord_y = 0;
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
        tft.setCursor(5,cord_y);
        tft.println(rows[0].static_label);
        tft.setCursor(160, cord_y);
        tft.println(rows[1].static_label);
        tft.setCursor(10,180);
        tft.println(rows[2].static_label);
        tft.setCursor(165,180);
        tft.println(rows[3].static_label);
}

void update_screen()
{
    unsigned long current_time= millis();

    if(current_time - previous_time > 4000) 
    {
        window_index = window_index + 1;
        previous_time = current_time;
    }


    
    
    switch(window_index)
        {
            case 1:
            {
                if(!print_once_1)
                {
                    screen_1.print_static_label_1();
                    print_once_1 = true;
                }
                
                break;
            }
                

            case 2:
            {
                if(!print_once_2)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen_2.print_static_label();
                    print_once_2 = true;
                }
                
                break;
            }
                

            case 3:
            {
                if(!print_once_3)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen_3.print_static_label();
                    print_once_3 = true;
                }
                break;
            }
                

            case 4:
            {
                if(!print_once_4)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen_4.print_static_label();
                    print_once_4 = true;
                }
                break;
            }
                

            case 5:
            {
                if(!print_once_5)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen_5.print_static_label();
                    print_once_5 = true;
                }
                break;
            }
                    
        }
    
       
    
    
    
}