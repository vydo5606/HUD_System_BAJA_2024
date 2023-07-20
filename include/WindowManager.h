#pragma once

#include "window.h"


class WindowManager
{
    public:
    Window windows[5];
    void change_screen(int new_window_index);// Change window_index
    void update_screens();// Contain both static label update and dynamic label update
    
    private:
    int window_index;
    bool is_static_label_updated = true;
    void update_static_label(); // Render the static label when the window index changes.
                                // If no index changes, keep the same window.
    void update_dynamic_label();// Render the dynamic label based on the window index 
    void call_setup_window_X();
           
};

