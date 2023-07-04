/*This file is for the different windows of the screen*/

#include <Arduino.h> //to use for String
#include <Adafruit_ST7789.h> 

#include <displayUpTime.h>
#include <SPI_transfer.h>
#include <window.h>

boolean print_once_1, print_once_2, print_once_3, print_once_4, print_once_5;
unsigned long previous_time = 0;
int window_index = 1;
int index_array[5] = {0,1,2,3,4};


// Window screen_1; //global variable: save time to process data
// Window screen_2;
// Window screen_3;
// Window screen_4;
// Window screen_5;

WindowManager screen;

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
    screen.windows[0].window_id=1;
    tft.setTextSize(2);
    //Access from variable -> variable in the class
    //1
    screen.windows[0].rows[0].static_label = "Engine Speed";
    screen.windows[0].rows[0].dynamic_label = "";
    screen.windows[0].rows[0].id = 0;

    //2
    screen.windows[0].rows[1].static_label = "Vehicle Speed";
    screen.windows[0].rows[1].dynamic_label = "";
    screen.windows[0].rows[1].id = 1;
    
    //3
    screen.windows[0].rows[2].static_label = "Mode";
    screen.windows[0].rows[2].dynamic_label = "";
    screen.windows[0].rows[2].id = 2;

    //4
    screen.windows[0].rows[3].static_label = "Voltage";
    screen.windows[0].rows[3].dynamic_label = "";
    screen.windows[0].rows[3].id = 3;
    
};

void setup_window_2()
{

    screen.windows[1].window_id = 2;
    //1
    screen.windows[1].rows[0].static_label = "Message";
    screen.windows[1].rows[0].dynamic_label = "";
    screen.windows[1].rows[0].id = 0;

    //2
    screen.windows[1].rows[1].static_label = "Position";
    screen.windows[1].rows[1].dynamic_label = "";
    screen.windows[1].rows[1].id = 1;
    
    //3
    screen.windows[1].rows[2].static_label = "Fan Enable";
    screen.windows[1].rows[2].dynamic_label = "";
    screen.windows[1].rows[2].id = 2;

    //4
    screen.windows[1].rows[3].static_label = "Temperature A";
    screen.windows[1].rows[3].dynamic_label = "";
    screen.windows[1].rows[3].id = 3;

    //5
    screen.windows[1].rows[4].static_label = "Temperature B";
    screen.windows[1].rows[4].dynamic_label = "";
    screen.windows[1].rows[4].id = 4;

    //6
    screen.windows[1].rows[5].static_label = "Temperature C";
    screen.windows[1].rows[5].dynamic_label = "";
    screen.windows[1].rows[5].id = 5;

    //7
    screen.windows[1].rows[6].static_label = "Error";
    screen.windows[1].rows[6].dynamic_label = "";
    screen.windows[1].rows[6].id = 6;

    //8
    screen.windows[1].rows[7].static_label = "Sleep Active";
    screen.windows[1].rows[7].dynamic_label = "";
    screen.windows[1].rows[7].id = 7;
   
};

void setup_window_3()
{

    screen.windows[2].window_id = 3;
    //1
    screen.windows[2].rows[0].static_label = "Master ID";
    screen.windows[2].rows[0].dynamic_label = "";
    screen.windows[2].rows[0].id = 0;

    //2
    screen.windows[2].rows[1].static_label = "Belt Speed";
    screen.windows[2].rows[1].dynamic_label = "";
    screen.windows[2].rows[1].id = 1;
    
    //3
    screen.windows[2].rows[2].static_label = "Belt Slip";
    screen.windows[2].rows[2].dynamic_label = "";
    screen.windows[2].rows[2].id = 2;

    //4
    screen.windows[2].rows[3].static_label = "Fan Current";
    screen.windows[2].rows[3].dynamic_label = "";
    screen.windows[2].rows[3].id = 3;

    //5
    screen.windows[2].rows[4].static_label = "TBD";
    screen.windows[2].rows[4].dynamic_label = "";
    screen.windows[2].rows[4].id = 4;

    //6
    screen.windows[2].rows[5].static_label = "TBD";
    screen.windows[2].rows[5].dynamic_label = "";
    screen.windows[2].rows[5].id = 5;

    //7
    screen.windows[2].rows[6].static_label = "TBD";
    screen.windows[2].rows[6].dynamic_label = "";
    screen.windows[2].rows[6].id = 6;

    //8
    screen.windows[2].rows[7].static_label = "TBD";
    screen.windows[2].rows[7].dynamic_label = "";
    screen.windows[2].rows[7].id = 7;
    
};

void setup_window_4()
{
    screen.windows[3].window_id = 4;
    //1
    screen.windows[3].rows[0].static_label = "Run Time";
    screen.windows[3].rows[0].dynamic_label = "";
    screen.windows[3].rows[0].id = 0;

    //2
    screen.windows[3].rows[1].static_label = "LCD CU Error";
    screen.windows[3].rows[1].dynamic_label = "";
    screen.windows[3].rows[1].id = 1;
    
    //3
    screen.windows[3].rows[2].static_label = "Input 0";
    screen.windows[3].rows[2].dynamic_label = "";
    screen.windows[3].rows[2].id = 2;

    //4
    screen.windows[3].rows[3].static_label = "Input 1";
    screen.windows[3].rows[3].dynamic_label = "";
    screen.windows[3].rows[3].id = 3;

    //5
    screen.windows[3].rows[4].static_label = "Input 2";
    screen.windows[3].rows[4].dynamic_label = "";
    screen.windows[3].rows[4].id = 4;

    //6
    screen.windows[3].rows[5].static_label = "Input 3";
    screen.windows[3].rows[5].dynamic_label = "";
    screen.windows[3].rows[5].id = 5;

    //7
    screen.windows[3].rows[6].static_label = "Input 4";
    screen.windows[3].rows[6].dynamic_label = "";
    screen.windows[3].rows[6].id = 6;

    //8
    screen.windows[3].rows[7].static_label = "Input 5";
    screen.windows[3].rows[7].dynamic_label = "";
    screen.windows[3].rows[7].id = 7;

};

void setup_window_5()
{
    screen.windows[4].window_id = 5;
    //1
    screen.windows[4].rows[0].static_label = "TBD";
    screen.windows[4].rows[0].dynamic_label = "";
    screen.windows[4].rows[0].id = 0;

    //2
    screen.windows[4].rows[1].static_label = "TBD";
    screen.windows[4].rows[1].dynamic_label = "";
    screen.windows[4].rows[1].id = 1;
    
    //3
    screen.windows[4].rows[2].static_label = "TBD";
    screen.windows[4].rows[2].dynamic_label = "";
    screen.windows[4].rows[2].id = 2;

    //4
    screen.windows[4].rows[3].static_label = "TBD";
    screen.windows[4].rows[3].dynamic_label = "";
    screen.windows[4].rows[3].id = 3;

    //5
    screen.windows[4].rows[4].static_label = "TBD";
    screen.windows[4].rows[4].dynamic_label = "";
    screen.windows[4].rows[4].id = 4;

    //6
    screen.windows[4].rows[5].static_label = "TBD";
    screen.windows[4].rows[5].dynamic_label = "";
    screen.windows[4].rows[5].id = 5;

    //7
    screen.windows[4].rows[6].static_label = "TBD";
    screen.windows[4].rows[6].dynamic_label = "";
    screen.windows[4].rows[6].id = 6;

    //8
    screen.windows[4].rows[7].static_label = "TBD";
    screen.windows[4].rows[7].dynamic_label = "";
    screen.windows[4].rows[7].id = 7;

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
void WindowManager::change_screen(int window_index)
{
    
    for (int i=0; i<5; i++)
    {
        if(window_index == index_array[i])
        {
            if(window_index == index_array[1])
            {
                screen.windows[1].print_static_label_1();
            }
            else
            {
                screen.windows[i].print_static_label();
            }
        }
    }
    /*switch(window_index)
        {
            case 1:
            {
                if(!print_once_1)
                {
                    screen.windows[0].print_static_label_1();
                    print_once_1 = true;
                }
                
                break;
            }        

            case 2:
            {
                if(!print_once_2)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[1].print_static_label();
                    print_once_2 = true;
                }
                
                break;
            }
                
            case 3:
            {
                if(!print_once_3)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[2].print_static_label();
                    print_once_3 = true;
                }
                break;
            }
                

            case 4:
            {
                if(!print_once_4)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[3].print_static_label();
                    print_once_4 = true;
                }
                break;
            }
                

            case 5:
            {
                if(!print_once_5)
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[4].print_static_label();
                    print_once_5 = true;
                }
                break;
            }
                    
        }*/
       
}