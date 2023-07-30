#include "window.h"
#include "WindowManager.h"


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

void WindowManager::call_setup_window_X()
{
    if (window_index == 0)
    {
        setup_window_1(windows[0]); 
        // Serial.printf("%d",windows[0].window_format);
    } 
    else if (window_index == 1)
    {
        setup_window_2(windows[1]);
        // Serial.printf("%d",windows[1].window_format);
    }
    else if (window_index == 2)
    {
        setup_window_3(windows[2]);
        // Serial.printf("%d",windows[2].window_format);
    }
    else if (window_index == 3)
    {
        setup_window_4(windows[3]);
        // Serial.printf("%d",windows[3].window_format);
    }
    else if (window_index == 4)
    {
        setup_window_5(windows[4]);
        // Serial.printf("%d",windows[4].window_format);
    }
    Serial.println(window_index);

    Serial.printf("call set up window format%d\n",windows[window_index].window_format);
}

void WindowManager::update_screens()
{
    update_static_label();
    update_dynamic_label();
}

void WindowManager::update_static_label( )
{
    if (is_static_label_updated)
    {
        tft.fillScreen(COLOR_BLACK);
        if(windows[window_index].window_format == WindowFormat::BIG)//Why it doesn't change
        {
            windows[window_index].print_static_label_big();
        }
        else 
        {
            windows[window_index].print_static_label_small();

            // Serial.println("SMALL");

        }

        is_static_label_updated = false;
    }
    Serial.printf("update_static_label window_format %d\n",windows[window_index].window_format);

}

void WindowManager::update_dynamic_label()
{
    if(windows[window_index].window_format == WindowFormat::BIG)
    {
        windows[window_index].print_dynamic_label_big();
                    // Serial.println("BIG dynamic");

    }
    else
    {
        windows[window_index].print_dynamic_label_small();
                    // Serial.println("SMALL dynamic");

    }
        
        // Serial.println("update dynamic label");
}


       
