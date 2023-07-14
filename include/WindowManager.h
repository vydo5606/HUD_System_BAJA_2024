#pragma once

#include "window.h"


class WindowManager
{
    public:
    Window windows[5];
    void change_screen(int new_window_index);// change window_index
    void update_screens();//contain both static label update and dynamic label update
    
    private:
    int window_index;
    bool is_static_label_updated = true;
    void update_static_label(); //render the static label when the window index changes.
                                //if no index changes, keep the same window.
    void update_dynamic_label();//render the dynamic label based on the window index 
           
};

extern WindowManager screen;
