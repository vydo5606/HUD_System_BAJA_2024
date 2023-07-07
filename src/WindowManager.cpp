#include "window.h"
#include "WindowManager.h"

bool print_once_1, print_once_2, print_once_3, print_once_4, print_once_5;
WindowManager screen;

//defining a void in a class needs to include the class
void WindowManager::change_screen(int new_window_index)
{
    if(new_window_index >=0 && new_window_index<=4)
    {
        window_index = new_window_index;
    }
}  

void WindowManager::update_screen(int window_index)
{

    switch(window_index)
        {
            case 1:
            {
                if(!print_once_1)
                {
                    screen.windows[0].print_static_label_1();
                    print_once_1 = true;
                }
                screen.windows[0].print_dynamic_label();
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
                screen.windows[1].print_dynamic_label();
                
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
                screen.windows[2].print_dynamic_label();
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
                screen.windows[3].print_dynamic_label();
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
                screen.windows[4].print_dynamic_label();
                break;
            }
                    
        }
}
       
