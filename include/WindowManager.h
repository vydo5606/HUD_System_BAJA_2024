#pragma once

#include "window.h"


class WindowManager
{
    public:
    Window windows[5];
    int window_index;
    void change_screen(int new_window_index); 
    bool is_static_label_update = false;   
    void update_screen();
        
    
};

extern WindowManager screen;
