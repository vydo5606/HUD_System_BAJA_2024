/*This file is for the different windows of the screen*/

#include <Arduino.h> //to use for String
#include <Adafruit_ST7789.h> 

#include <displayUpTime.h>
#include <SPI_transfer.h>
#include <window.h>

boolean print_once_1, print_once_2, print_once_3, print_once_4, print_once_5;
unsigned long previous_time = 0;
int window_index = 1;



// Window screen_1; //global variable: save time to process data
// Window screen_2;
// Window screen_3;
// Window screen_4;
// Window screen_5;

WindowManager screen[5];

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
    screen[0].window_index=1;
    tft.setTextSize(2);
    //Access from variable -> variable in the class
    //1
    screen[0].display[0].rows[0].static_label = "Engine Speed";
    screen[0].display[0].rows[0].dynamic_label = "";
    screen[0].display[0].rows[0].id = 0;

    //2
    screen[0].display[0].rows[1].static_label = "Vehicle Speed";
    screen[0].display[0].rows[1].dynamic_label = "";
    screen[0].display[0].rows[1].id = 1;
    
    //3
    screen[0].display[0].rows[2].static_label = "Mode";
    screen[0].display[0].rows[2].dynamic_label = "";
    screen[0].display[0].rows[2].id = 2;

    //4
    screen[0].display[0].rows[3].static_label = "Voltage";
    screen[0].display[0].rows[3].dynamic_label = "";
    screen[0].display[0].rows[3].id = 3;
    
};

void setup_window_2()
{

    screen[1].window_index = 2;
    //1
    screen[1].display[1].rows[0].static_label = "Message";
    screen[1].display[1].rows[0].dynamic_label = "";
    screen[1].display[1].rows[0].id = 0;

    //2
    screen[1].display[1].rows[1].static_label = "Position";
    screen[1].display[1].rows[1].dynamic_label = "";
    screen[1].display[1].rows[1].id = 1;
    
    //3
    screen[1].display[1].rows[2].static_label = "Fan Enable";
    screen[1].display[1].rows[2].dynamic_label = "";
    screen[1].display[1].rows[2].id = 2;

    //4
    screen[1].display[1].rows[3].static_label = "Temperature A";
    screen[1].display[1].rows[3].dynamic_label = "";
    screen[1].display[1].rows[3].id = 3;

    //5
    screen[1].display[1].rows[4].static_label = "Temperature B";
    screen[1].display[1].rows[4].dynamic_label = "";
    screen[1].display[1].rows[4].id = 4;

    //6
    screen[1].display[1].rows[5].static_label = "Temperature C";
    screen[1].display[1].rows[5].dynamic_label = "";
    screen[1].display[1].rows[5].id = 5;

    //7
    screen[1].display[1].rows[6].static_label = "Error";
    screen[1].display[1].rows[6].dynamic_label = "";
    screen[1].display[1].rows[6].id = 6;

    //8
    screen[1].display[1].rows[7].static_label = "Sleep Active";
    screen[1].display[1].rows[7].dynamic_label = "";
    screen[1].display[1].rows[7].id = 7;
   
};

void setup_window_3()
{

    screen[2].window_index = 3;
    //1
    screen[2].display[2].rows[0].static_label = "Master ID";
    screen[2].display[2].rows[0].dynamic_label = "";
    screen[2].display[2].rows[0].id = 0;

    //2
    screen[2].display[2].rows[1].static_label = "Belt Speed";
    screen[2].display[2].rows[1].dynamic_label = "";
    screen[2].display[2].rows[1].id = 1;
    
    //3
    screen[2].display[2].rows[2].static_label = "Belt Slip";
    screen[2].display[2].rows[2].dynamic_label = "";
    screen[2].display[2].rows[2].id = 2;

    //4
    screen[2].display[2].rows[3].static_label = "Fan Current";
    screen[2].display[2].rows[3].dynamic_label = "";
    screen[2].display[2].rows[3].id = 3;

    //5
    screen[2].display[2].rows[4].static_label = "TBD";
    screen[2].display[2].rows[4].dynamic_label = "";
    screen[2].display[2].rows[4].id = 4;

    //6
    screen[2].display[2].rows[5].static_label = "TBD";
    screen[2].display[2].rows[5].dynamic_label = "";
    screen[2].display[2].rows[5].id = 5;

    //7
    screen[2].display[2].rows[6].static_label = "TBD";
    screen[2].display[2].rows[6].dynamic_label = "";
    screen[2].display[2].rows[6].id = 6;

    //8
    screen[2].display[2].rows[7].static_label = "TBD";
    screen[2].display[2].rows[7].dynamic_label = "";
    screen[2].display[2].rows[7].id = 7;
    
};

void setup_window_4()
{
    screen[3].window_index = 4;
    //1
    screen[3].display[3].rows[0].static_label = "Run Time";
    screen[3].display[3].rows[0].dynamic_label = "";
    screen[3].display[3].rows[0].id = 0;

    //2
    screen[3].display[3].rows[1].static_label = "LCD CU Error";
    screen[3].display[3].rows[1].dynamic_label = "";
    screen[3].display[3].rows[1].id = 1;
    
    //3
    screen[3].display[3].rows[2].static_label = "Input 0";
    screen[3].display[3].rows[2].dynamic_label = "";
    screen[3].display[3].rows[2].id = 2;

    //4
    screen[3].display[3].rows[3].static_label = "Input 1";
    screen[3].display[3].rows[3].dynamic_label = "";
    screen[3].display[3].rows[3].id = 3;

    //5
    screen[3].display[3].rows[4].static_label = "Input 2";
    screen[3].display[3].rows[4].dynamic_label = "";
    screen[3].display[3].rows[4].id = 4;

    //6
    screen[3].display[3].rows[5].static_label = "Input 3";
    screen[3].display[3].rows[5].dynamic_label = "";
    screen[3].display[3].rows[5].id = 5;

    //7
    screen[3].display[3].rows[6].static_label = "Input 4";
    screen[3].display[3].rows[6].dynamic_label = "";
    screen[3].display[3].rows[6].id = 6;

    //8
    screen[3].display[3].rows[7].static_label = "Input 5";
    screen[3].display[3].rows[7].dynamic_label = "";
    screen[3].display[3].rows[7].id = 7;

};

void setup_window_5()
{
    screen[4].window_index = 5;
    //1
    screen[4].display[4].rows[0].static_label = "TBD";
    screen[4].display[4].rows[0].dynamic_label = "";
    screen[4].display[4].rows[0].id = 0;

    //2
    screen[4].display[4].rows[1].static_label = "TBD";
    screen[4].display[4].rows[1].dynamic_label = "";
    screen[4].display[4].rows[1].id = 1;
    
    //3
    screen[4].display[4].rows[2].static_label = "TBD";
    screen[4].display[4].rows[2].dynamic_label = "";
    screen[4].display[4].rows[2].id = 2;

    //4
    screen[4].display[4].rows[3].static_label = "TBD";
    screen[4].display[4].rows[3].dynamic_label = "";
    screen[4].display[4].rows[3].id = 3;

    //5
    screen[4].display[4].rows[4].static_label = "TBD";
    screen[4].display[4].rows[4].dynamic_label = "";
    screen[4].display[4].rows[4].id = 4;

    //6
    screen[4].display[4].rows[5].static_label = "TBD";
    screen[4].display[4].rows[5].dynamic_label = "";
    screen[4].display[4].rows[5].id = 5;

    //7
    screen[4].display[4].rows[6].static_label = "TBD";
    screen[4].display[4].rows[6].dynamic_label = "";
    screen[4].display[4].rows[6].id = 6;

    //8
    screen[4].display[4].rows[7].static_label = "TBD";
    screen[4].display[4].rows[7].dynamic_label = "";
    screen[4].display[4].rows[7].id = 7;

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
//define a void in a class need to include the class
void WindowManager::update_screen()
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
                    screen[0].display[0].print_static_label_1();
                    print_once_1 = true;
                }
                
                break;
            }
                

            case 2:
            {
                if(!print_once_2)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen[1].display[1].print_static_label();
                    print_once_2 = true;
                }
                
                break;
            }
                

            case 3:
            {
                if(!print_once_3)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen[2].display[2].print_static_label();
                    print_once_3 = true;
                }
                break;
            }
                

            case 4:
            {
                if(!print_once_4)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen[3].display[3].print_static_label();
                    print_once_4 = true;
                }
                break;
            }
                

            case 5:
            {
                if(!print_once_5)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen[4].display[4].print_static_label();
                    print_once_5 = true;
                }
                break;
            }
                    
        }
       
}