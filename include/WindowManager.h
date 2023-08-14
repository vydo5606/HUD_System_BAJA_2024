/*
 * Purpose: This is the header file for the WindowManager.cpp. The WindowManager class
 * manages all the 5 windows in the program. Details for each function can be found in the
 * .cpp version
*/
#pragma once

#include "Window.h"

class WindowManager
{
    public:
    void change_screen(int new_window_index);// Change window_index
    void call_setup_window_X();// Set up the window to the correct format
    void update_screens();// Contain both static label update and dynamic label update

    private:
    static const int number_windows = 5;// Define the number of windows
    Window windows[number_windows];
    int window_index;
    bool is_static_label_updated = true;
    void update_static_label(); // Render the static label when the window index changes.
                                // If no index changes, keep the same window.
    void update_dynamic_label();// Render the dynamic label based on the window index        
};