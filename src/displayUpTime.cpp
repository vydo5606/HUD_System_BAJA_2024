/*
 * Purpose: The program contains the function for counting time when the display 
 * starts to work. The program is from an example in Arduino's library. It sets the
 * cursor, text color, and prints the time out in the "days, hours, minutes, upSeconds" 
 * format
*/
#include <Adafruit_ST7789.h> 

#include "DisplayUpTime.h"
#include "DisplayCustomization.h"

// declare size of working string buffers. Basic strlen("d hh:mm:ss") = 10
const size_t    MaxString               = 16;

// the string being displayed on the SSD1331 (initially empty)
char oldTimeString[MaxString]           = { 0 };

void displayUpTime() 
{

    // Calculate seconds, truncated to the nearest whole second
    unsigned long upSeconds = millis() / 1000;

    // Calculate days, truncated to nearest whole day
    unsigned long days = upSeconds / 86400;

    // The remaining hhmmss are
    upSeconds = upSeconds % 86400;

    // Calculate hours, truncated to the nearest whole hour
    unsigned long hours = upSeconds / 3600;

    // The remaining mmss are
    upSeconds = upSeconds % 3600;

    // Calculate minutes, truncated to the nearest whole minute
    unsigned long minutes = upSeconds / 60;

    // The remaining ss are
    upSeconds = upSeconds % 60;

    // Allocate a buffer
    char newTimeString[MaxString] = { 0 };

    // Construct the string representation
    sprintf
    (
        newTimeString,
        "%lu %02lu:%02lu:%02lu",
        days, hours, minutes, upSeconds
    );

    // Has the time string changed since the last tft update?
    if (strcmp(newTimeString, oldTimeString) != 0) 
    {

        // Home the cursor
        tft.setCursor(0, 10);

        // Change the text color to the background color
        tft.setTextColor(Display_Backround_Color);

        // Redraw the old value to erase
        tft.print(oldTimeString);

        // Home the cursor
        tft.setCursor(0, 10);
        
        // Change the text color to foreground color
        tft.setTextColor(COLOR_RED);
    
        // Draw the new time value
        tft.print(newTimeString);
    
        // Remember the new value
        strcpy(oldTimeString, newTimeString);
    }
}