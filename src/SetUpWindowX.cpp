/*
 * Purpose: This file sets up all the windows that the screen can render. 
 * Each window has 8 "rows" of data. Each row has row's id, static label, dynamic label
 * setup_windows() includes all 5 setups windows
*/
#include "Window.h"
#include "SetUpWindowX.h"
void setup_window_1(Window& window)
{
    window.window_format = WindowFormat::BIG;

    //1
    window.rows[0].static_label = "Engine Speed";
    window.rows[0].dynamic_label = "df";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "Vehicle Speed";
    window.rows[1].dynamic_label = "hlk";
    window.rows[1].id = 1;   

    //3
    window.rows[2].static_label = "Throttle ES";
    window.rows[2].dynamic_label = "srt";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Throttle VS";
    window.rows[3].dynamic_label = "ijl";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "CAN status";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //5
    window.rows[5].static_label = "Battery";
    window.rows[5].dynamic_label = "kj";
    window.rows[5].id = 5;
}

void setup_window_2(Window& window)
{
    window.window_format = WindowFormat::SMALL;
 
    //1
    window.rows[0].static_label = "System Voltage";
    window.rows[0].dynamic_label = "";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "System Error";
    window.rows[1].dynamic_label = "";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "ECVT Error";
    window.rows[2].dynamic_label = "";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Shift Position";
    window.rows[3].dynamic_label = "";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "Encoder Position";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "Shift Mode";
    window.rows[5].dynamic_label = "";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "ECU Temperature";
    window.rows[6].dynamic_label = "";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "Free Fall";
    window.rows[7].dynamic_label = "";
    window.rows[7].id = 7;
}

void setup_window_3(Window& window)
{
    window.window_format = WindowFormat::SMALL;

    //1
    window.rows[0].static_label = "CAN Bus Status";
    window.rows[0].dynamic_label = "";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "Belt Speed";
    window.rows[1].dynamic_label = "";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "Belt Slip";
    window.rows[2].dynamic_label = "";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Fan Current";
    window.rows[3].dynamic_label = "";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "TBD";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "TBD";
    window.rows[5].dynamic_label = "";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "TBD";
    window.rows[6].dynamic_label = "";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "TBD";
    window.rows[7].dynamic_label = "";
    window.rows[7].id = 7;
}

void setup_window_4(Window& window)
{
    window.window_format = WindowFormat::SMALL;

    //1
    window.rows[0].static_label = "Run Time";
    window.rows[0].dynamic_label = "";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "LCD CU Error";
    window.rows[1].dynamic_label = "";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "Button 1";
    window.rows[2].dynamic_label = "";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "Button 2";
    window.rows[3].dynamic_label = "";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "Button 3";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "Button 4";
    window.rows[5].dynamic_label = "";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "Button 5";
    window.rows[6].dynamic_label = "";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "Input 5";
    window.rows[7].dynamic_label = "";
    window.rows[7].id = 7;
}

void setup_window_5(Window& window)
{
    window.window_format = WindowFormat::SMALL;

    //1
    window.rows[0].static_label = "TBD";
    window.rows[0].dynamic_label = "";
    window.rows[0].id = 0;

    //2
    window.rows[1].static_label = "TBD";
    window.rows[1].dynamic_label = "";
    window.rows[1].id = 1;
    
    //3
    window.rows[2].static_label = "TBD";
    window.rows[2].dynamic_label = "";
    window.rows[2].id = 2;

    //4
    window.rows[3].static_label = "TBD";
    window.rows[3].dynamic_label = "";
    window.rows[3].id = 3;

    //5
    window.rows[4].static_label = "TBD";
    window.rows[4].dynamic_label = "";
    window.rows[4].id = 4;

    //6
    window.rows[5].static_label = "TBD";
    window.rows[5].dynamic_label = "";
    window.rows[5].id = 5;

    //7
    window.rows[6].static_label = "TBD";
    window.rows[6].dynamic_label = "";
    window.rows[6].id = 6;

    //8
    window.rows[7].static_label = "TBD";
    window.rows[7].dynamic_label = "";
    window.rows[7].id = 7;
}

void setup_windows(Window& window)
{
    setup_window_1(window);
    setup_window_2(window);
    setup_window_3(window);
    setup_window_4(window);
    setup_window_5(window);
} 