#include "window.h"
#include "WindowManager.h"

WindowManager screen;

//defining a void in a class needs to include the class
void WindowManager::change_screen(int new_window_index)
{
    if(new_window_index >=0 && new_window_index<=4)
    {
        window_index = new_window_index;
    }
}  



void WindowManager::update_screen()
{
    update_static_label();
    update_dynamic_label();

}

void WindowManager::update_static_label()
{
    is_static_label_updated = false;
    if (!is_static_label_updated)
    {
        switch(window_index)
            {
                case 0:
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[0].print_static_label_1();    
                    break;
                }        

                case 1:
                {   
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[1].print_static_label();                  
                    break;
                }
                    
                case 2:
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[2].print_static_label();
                    break;
                }
                    

                case 3:
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[3].print_static_label();
                    break;
                }
                    

                case 4:
                {
                    tft.fillScreen(COLOR_BLACK);
                    screen.windows[4].print_static_label();    
                    break;
                }
                        
            }

            is_static_label_updated = true;
    }
}

void WindowManager::update_dynamic_label()
{
    switch(window_index)
        {
            case 0:
            {
                //tft.fillScreen(COLOR_BLACK);
                screen.windows[0].print_dynamic_label_1();
                break;
            }        

            case 1:
            {   
                //tft.fillScreen(COLOR_BLACK);
                screen.windows[1].print_dynamic_label();    
                break;
            }
                
            case 2:
            {
                //tft.fillScreen(COLOR_BLACK);
                screen.windows[2].print_dynamic_label();
                break;
            }
                

            case 3:
            {
                //tft.fillScreen(COLOR_BLACK);
                screen.windows[3].print_dynamic_label();
                break;
            }
                

            case 4:
            {
                //tft.fillScreen(COLOR_BLACK);
                screen.windows[4].print_dynamic_label();
                break;
            }
                    
        }
}
       
