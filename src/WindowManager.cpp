/*
 * Purpose: The file includes functions for the WindowManager class. The change_screen will
 * receive the new index window, the call_setup_window_X sets up the equivalent window for
 * the received window_index, and then the update_screens will update the current
 * windows (the update_static_label() and the update_dynamic_label() will choose the 
 * printing format based on the window_format of each window)
 */
#include "Window.h"
#include "WindowManager.h"
#include "SetUpWindowX.h"

WindowManager::WindowManager()
{
    number_windows = 5;
}

void button_status()
{
    
}
//defining a function in class void class_name::function_name
void WindowManager::change_screen(int new_window_index)
{
    // Verify the new_window_index is from 0 to 4
    if(new_window_index >= 0 && new_window_index <= number_windows - 1) 
    {
        if (window_index != new_window_index)
        {
            window_index = new_window_index; // Update the current_window_index
            is_static_label_updated = true; // Set the flag for the update_static_label()
        }    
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

    // Serial.printf("call set up window format%d\n",windows[window_index].window_format);
}

void WindowManager::update_screens()
{
    update_static_label();
    update_dynamic_label();
}

void WindowManager::update_static_label( )
{
    // The static label only needs update when the window_index changes
    if (is_static_label_updated)
    {
        tft.fillScreen(COLOR_BLACK); // Clear the current screen by filling it black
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
    // Serial.printf("update_static_label window_format %d\n",windows[window_index].window_format);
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