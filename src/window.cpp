/*
 * Purpose: This file sets up different windows of the display. Each window use the
 * PASSING BY REFERENCE  "Windows&" for the sample variable window. Each setup_window_X
 * defines the format window and row's data (static and dynamic labels, row's id). 
 * The file also has the printing function for labels which sets up the cursor's position,
 * text's size and colors.
 */
#include <Adafruit_ST7789.h> 

#include "DisplayUpTime.h"
#include "Window.h"
#include "DisplayCustomization.h"

void Window::print_static_label_big()
{
    int cord_y = 0;
    tft.setTextColor(COLOR_CYAN);
    tft.setTextSize(2);
    tft.setCursor(5,cord_y);
    tft.println(rows[0].static_label);
    tft.setCursor(160, cord_y);
    tft.println(rows[1].static_label);
    tft.setCursor(35,155);
    tft.println(rows[2].static_label);
    tft.setCursor(165,155);
    tft.println(rows[3].static_label);
}

void Window::print_static_label_small()
{
    int cord_y = 0;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_CYAN);
    tft.setCursor(0,cord_y);
    tft.println(rows[0].static_label);

    for (int i=0; i<8; i++)
    {
        cord_y=cord_y+30;
        tft.setCursor(0,cord_y);
        tft.println(rows[i].static_label);    
    }
}

void Window::print_dynamic_label_big()
{
    int cord_y = 30;
    tft.setTextColor(COLOR_GREEN);
    tft.setTextSize(15);
    tft.setCursor(35, cord_y);
    tft.println(rows[0].dynamic_label);
    tft.setCursor(200, cord_y);
    tft.println(rows[1].dynamic_label);
    tft.setTextSize(7);
    tft.setCursor(35,180);
    tft.println(rows[2].dynamic_label);
    tft.setCursor(165,180);
    tft.println(rows[3].dynamic_label);

}

void Window::print_dynamic_label_small()
{   
    int cord_y = 0;
    int cord_x = 220;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_GREEN);
    tft.setCursor(cord_x,cord_y);
    tft.println(rows[0].dynamic_label);

    for (int i=0; i<8; i++)
    {
        cord_y=cord_y+30;
        tft.setCursor(cord_x,cord_y);
        tft.println(rows[i].dynamic_label);
        
    }
}