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
        if(windows[0].window_format == WindowFormat::BIG)
        {
            windows[0].print_static_label_big();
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
    if(windows[0].window_format == WindowFormat::BIG)
    {
        windows[0].print_dynamic_label_big();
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
        windows[0].window_format = WindowFormat::BIG;
        setup_window_1();
    }
    else
    {
        windows[window_index].window_format = WindowFormat::SMALL;
        if (window_index == 1)
        {
            setup_window_2();
        }
        else if (window_index == 2)
        {
            setup_window_3();
        }
        else if (window_index == 3)
        {
            setup_window_4();
        }
        else
        {
            setup_window_5();
        }
    }
}
       
