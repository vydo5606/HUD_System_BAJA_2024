#pragma once

#include "window.h"


class WindowManager
{
    public:
    Window windows[5];
    int window_index;
    void change_screen(int new_window_index); 
    void update_screen(int window_index);
};

extern WindowManager screen;
