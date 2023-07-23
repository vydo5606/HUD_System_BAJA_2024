#include "window.h"
#include "WindowManager.h"

bool is_static_label_updated = true;

//defining a void in a class needs to include the class
void WindowManager::change_screen(int new_window_index)
{
    if(new_window_index >= 0 && new_window_index <= 4)
    {
        if (window_index != new_window_index)
        {
            window_index = new_window_index;
            is_static_label_updated = true;
        }
        
    }
}  


void WindowManager::update_screens()
{
    void update_static_label();
    void update_dynamic_label();
}

void WindowManager::update_static_label( )
{
    if (is_static_label_updated)
    {
        tft.fillScreen(COLOR_BLACK);
        if(windows[window_index].window_format == WindowFormat::BIG)
        {
            windows[window_index].print_static_label_big();
        }
        else
        {
            windows[window_index].print_static_label_small();
        }

        is_static_label_updated = false;
    }
}

void WindowManager::update_dynamic_label()
{
    if(windows[window_index].window_format == WindowFormat::BIG)
    {
        windows[window_index].print_dynamic_label_big();
    }
    else
    {
        windows[window_index].print_dynamic_label_small();
    }
}

void WindowManager::call_setup_window_X()
{
    if (window_index == 0)
    {
        setup_window_1(windows[0]);
    } 
    else if (window_index == 1)
    {
        setup_window_2(windows[1]);
    }
    else if (window_index == 2)
    {
        setup_window_3(windows[2]);
    }
    else if (window_index == 3)
    {
        setup_window_4(windows[3]);
    }
    else if (window_index == 4)
    {
        setup_window_5(windows[4]);
    }

    Serial.println(window_index);
}
       
