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
    tft.setCursor(5,100);
    tft.println(rows[2].static_label);
    tft.setCursor(160,100);
    tft.println(rows[3].static_label);
    tft.setTextSize(2);
    tft.setCursor(5,200);
    tft.println(rows[4].static_label);
    tft.setCursor(160,200);
    tft.println(rows[5].static_label);
}

void Window::print_static_label_small()
{
    int cord_y = 0;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_CYAN);

    for (int i = 0; i < 8; i++)
    {
        tft.setCursor(0,cord_y);
        tft.println(rows[i].static_label);   
        cord_y= cord_y + 30;
    }
}

void Window::print_dynamic_label_big()
{
    int cord_y = 30;
    tft.setTextColor(COLOR_GREEN);
    tft.setTextSize(5);
    tft.setCursor(5, cord_y);
    tft.fillRect(5, cord_y, 150, 30, COLOR_BLACK);
    tft.println(rows[0].dynamic_label);
    tft.setCursor(160, cord_y);
    tft.fillRect(160, cord_y, 150, 30, COLOR_BLACK);
    tft.println(rows[1].dynamic_label);
    tft.setTextSize(5);
    tft.setCursor(5,120);
    tft.fillRect(5, 120, 150, 30, COLOR_BLACK);
    tft.println(rows[2].dynamic_label);
    tft.setCursor(160,120);
    tft.fillRect(160, 120, 150, 30, COLOR_BLACK);
    tft.println(rows[3].dynamic_label);
    tft.setTextSize(2);
    tft.setCursor(5,220);
    tft.fillRect(5, 220, 150, 30, COLOR_BLACK);
    tft.println(rows[4].dynamic_label);
    tft.setCursor(160,220);
    tft.fillRect(160, 220, 150, 30, COLOR_BLACK);
    tft.println(rows[5].dynamic_label);
}

void Window::print_dynamic_label_small()
{   
    int cord_y = 0;
    int cord_x = 200;
    tft.setTextSize(2);
    tft.setTextColor(COLOR_GREEN);

    for (int i = 0; i<8; i++)
    {
        tft.setCursor(cord_x,cord_y);
        tft.fillRect(cord_x, cord_y, 150, 30, COLOR_BLACK);
        tft.println(rows[i].dynamic_label);
        cord_y = cord_y + 30;
    }
}