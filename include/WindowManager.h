#pragma once

#include "window.h"


class WindowManager
{
    public:
    Window windows[5];
    int window_index;
    void change_screen(int new_window_index); 
    bool is_static_label_updated;   
    void update_screen();
    void update_static_label();
    void update_dynamic_label();
           
};

extern WindowManager screen;
