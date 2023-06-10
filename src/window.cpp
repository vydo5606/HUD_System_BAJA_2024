#include <Arduino.h>
#include <displayUpTime.h>
#include <SPI_transfer.h>

/*This file is for te different windows of the screen
*/
class TextBox
{
    public:
    String static_label;
    String dynamic_label;
    unsigned int id;

};
class Window 
{
    public:
    TextBox rows[8]; //number start with 1 but when declaring an array start with 0

};

void window_1()
{
    Window screen_1; //array starts at 0

    //1
    screen_1.rows[0].static_label = "Custom Message";
    screen_1.rows[0].dynamic_label = "";
    screen_1.rows[0].id = 0;

    //2
    screen_1.rows[1].static_label = "Custom Message";
    screen_1.rows[1].dynamic_label = "";
    screen_1.rows[1].id = 0;
    
    //3
    screen_1.rows[2].static_label = "Custom Message";
    screen_1.rows[2].dynamic_label = "";
    screen_1.rows[2].id = 0;

    //4
    screen_1.rows[3].static_label = "Custom Message";
    screen_1.rows[3].dynamic_label = "";
    screen_1.rows[3].id = 0;

    //5
    screen_1.rows[4].static_label = "Custom Message";
    screen_1.rows[4].dynamic_label = "";
    screen_1.rows[4].id = 0;

    //6
    screen_1.rows[5].static_label = "Custom Message";
    screen_1.rows[5].dynamic_label = "";
    screen_1.rows[5].id = 0;

    //7
    screen_1.rows[6].static_label = "Custom Message";
    screen_1.rows[6].dynamic_label = "";
    screen_1.rows[6].id = 0;

    //8
    screen_1.rows[7].static_label = "Custom Message";
    screen_1.rows[7].dynamic_label = "";
    screen_1.rows[7].id = 0;

    /*  *   *   *   *
    * Printing Data *
    *   *   *   *   */

    tft.setTextColor(COLOR_CYAN); //space 25 for each

    //1
    tft.setCursor(0,35);
    tft.println(screen_1.rows[0].static_label);
    tft.println(screen_1.rows[0].dynamic_label);

    //2
    tft.setCursor(0,60);
    tft.println(screen_1.rows[1].static_label);
    tft.println(screen_1.rows[1].dynamic_label);

    //3
    tft.setCursor(0,85);
    tft.println(screen_1.rows[2].static_label);
    tft.println(screen_1.rows[2].dynamic_label);

    //4
    tft.setCursor(0,110);
    tft.println(screen_1.rows[3].static_label);
    tft.println(screen_1.rows[3].dynamic_label);

    //5
    tft.setCursor(0,135);
    tft.println(screen_1.rows[4].static_label);
    tft.println(screen_1.rows[4].dynamic_label);

    //6
    tft.setCursor(0,160);
    tft.println(screen_1.rows[5].static_label);
    tft.println(screen_1.rows[5].dynamic_label);

    //7
    tft.setCursor(0,185);
    tft.println(screen_1.rows[6].static_label);
    tft.println(screen_1.rows[6].dynamic_label);

    //8
    tft.setCursor(0,210);
    tft.println(screen_1.rows[7].static_label);
    tft.println(screen_1.rows[7].dynamic_label);
   
};

void window_2()
{
    Window screen_2; //array starts at 0

    //1
    screen_2.rows[0].static_label = "Custom Message";
    screen_2.rows[0].dynamic_label = "";
    screen_2.rows[0].id = 0;

    //2
    screen_2.rows[1].static_label = "Custom Message";
    screen_2.rows[1].dynamic_label = "";
    screen_2.rows[1].id = 0;
    
    //3
    screen_2.rows[2].static_label = "Custom Message";
    screen_2.rows[2].dynamic_label = "";
    screen_2.rows[2].id = 0;

    //4
    screen_2.rows[3].static_label = "Custom Message";
    screen_2.rows[3].dynamic_label = "";
    screen_2.rows[3].id = 0;

    //5
    screen_2.rows[4].static_label = "Custom Message";
    screen_2.rows[4].dynamic_label = "";
    screen_2.rows[4].id = 0;

    //6
    screen_2.rows[5].static_label = "Custom Message";
    screen_2.rows[5].dynamic_label = "";
    screen_2.rows[5].id = 0;

    //7
    screen_2.rows[6].static_label = "Custom Message";
    screen_2.rows[6].dynamic_label = "";
    screen_2.rows[6].id = 0;

    //8
    screen_2.rows[7].static_label = "Custom Message";
    screen_2.rows[7].dynamic_label = "";
    screen_2.rows[7].id = 0;    

    /*  *   *   *   *
    * Printing Data *
    *   *   *   *   */

    tft.setTextColor(COLOR_CYAN);

    //1
    tft.setCursor(0,35);
    tft.println(screen_2.rows[0].static_label);
    tft.println(screen_2.rows[0].dynamic_label);

    //2
    tft.setCursor(0,60);
    tft.println(screen_2.rows[1].static_label);
    tft.println(screen_2.rows[1].dynamic_label);

    //3
    tft.setCursor(0,85);
    tft.println(screen_2.rows[2].static_label);
    tft.println(screen_2.rows[2].dynamic_label);

    //4
    tft.setCursor(0,110);
    tft.println(screen_2.rows[3].static_label);
    tft.println(screen_2.rows[3].dynamic_label);

    //5
    tft.setCursor(0,135);
    tft.println(screen_2.rows[4].static_label);
    tft.println(screen_2.rows[4].dynamic_label);

    //6
    tft.setCursor(0,160);
    tft.println(screen_2.rows[5].static_label);
    tft.println(screen_2.rows[5].dynamic_label);

    //7
    tft.setCursor(0,185);
    tft.println(screen_2.rows[6].static_label);
    tft.println(screen_2.rows[6].dynamic_label);

    //8
    tft.setCursor(0,210);
    tft.println(screen_2.rows[7].static_label);
    tft.println(screen_2.rows[7].dynamic_label);
   
};

void window_3()
{
    Window screen_3; //array starts at 0

    //1
    screen_3.rows[0].static_label = "Custom Message";
    screen_3.rows[0].dynamic_label = "";
    screen_3.rows[0].id = 0;

    //2
    screen_3.rows[1].static_label = "Custom Message";
    screen_3.rows[1].dynamic_label = "";
    screen_3.rows[1].id = 0;
    
    //3
    screen_3.rows[2].static_label = "Custom Message";
    screen_3.rows[2].dynamic_label = "";
    screen_3.rows[2].id = 0;

    //4
    screen_3.rows[3].static_label = "Custom Message";
    screen_3.rows[3].dynamic_label = "";
    screen_3.rows[3].id = 0;

    //5
    screen_3.rows[4].static_label = "Custom Message";
    screen_3.rows[4].dynamic_label = "";
    screen_3.rows[4].id = 0;

    //6
    screen_3.rows[5].static_label = "Custom Message";
    screen_3.rows[5].dynamic_label = "";
    screen_3.rows[5].id = 0;

    //7
    screen_3.rows[6].static_label = "Custom Message";
    screen_3.rows[6].dynamic_label = "";
    screen_3.rows[6].id = 0;

    //8
    screen_3.rows[7].static_label = "Custom Message";
    screen_3.rows[7].dynamic_label = "";
    screen_3.rows[7].id = 0;    

    /*  *   *   *   *
    * Printing Data *
    *   *   *   *   */

    tft.setTextColor(COLOR_CYAN);

    //1
    tft.setCursor(0,35);
    tft.println(screen_3.rows[0].static_label);
    tft.println(screen_3.rows[0].dynamic_label);

    //2
    tft.setCursor(0,60);
    tft.println(screen_3.rows[1].static_label);
    tft.println(screen_3.rows[1].dynamic_label);

    //3
    tft.setCursor(0,85);
    tft.println(screen_3.rows[2].static_label);
    tft.println(screen_3.rows[2].dynamic_label);

    //4
    tft.setCursor(0,110);
    tft.println(screen_3.rows[3].static_label);
    tft.println(screen_3.rows[3].dynamic_label);

    //5
    tft.setCursor(0,135);
    tft.println(screen_3.rows[4].static_label);
    tft.println(screen_3.rows[4].dynamic_label);

    //6
    tft.setCursor(0,160);
    tft.println(screen_3.rows[5].static_label);
    tft.println(screen_3.rows[5].dynamic_label);

    //7
    tft.setCursor(0,185);
    tft.println(screen_3.rows[6].static_label);
    tft.println(screen_3.rows[6].dynamic_label);

    //8
    tft.setCursor(0,210);
    tft.println(screen_3.rows[7].static_label);
    tft.println(screen_3.rows[7].dynamic_label);
   
};

void window_4()
{
    Window screen_4; //array starts at 0

    //1
    screen_4.rows[0].static_label = "Custom Message";
    screen_4.rows[0].dynamic_label = "";
    screen_4.rows[0].id = 0;

    //2
    screen_4.rows[1].static_label = "Custom Message";
    screen_4.rows[1].dynamic_label = "";
    screen_4.rows[1].id = 0;
    
    //3
    screen_4.rows[2].static_label = "Custom Message";
    screen_4.rows[2].dynamic_label = "";
    screen_4.rows[2].id = 0;

    //4
    screen_4.rows[3].static_label = "Custom Message";
    screen_4.rows[3].dynamic_label = "";
    screen_4.rows[3].id = 0;

    //5
    screen_4.rows[4].static_label = "Custom Message";
    screen_4.rows[4].dynamic_label = "";
    screen_4.rows[4].id = 0;

    //6
    screen_4.rows[5].static_label = "Custom Message";
    screen_4.rows[5].dynamic_label = "";
    screen_4.rows[5].id = 0;

    //7
    screen_4.rows[6].static_label = "Custom Message";
    screen_4.rows[6].dynamic_label = "";
    screen_4.rows[6].id = 0;

    //8
    screen_4.rows[7].static_label = "Custom Message";
    screen_4.rows[7].dynamic_label = "";
    screen_4.rows[7].id = 0;   

    /*  *   *   *   *
    * Printing Data *
    *   *   *   *   */

    tft.setTextColor(COLOR_CYAN);

    //1
    tft.setCursor(0,35);
    tft.println(screen_4.rows[0].static_label);
    tft.println(screen_4.rows[0].dynamic_label);

    //2
    tft.setCursor(0,60);
    tft.println(screen_4.rows[1].static_label);
    tft.println(screen_4.rows[1].dynamic_label);

    //3
    tft.setCursor(0,85);
    tft.println(screen_4.rows[2].static_label);
    tft.println(screen_4.rows[2].dynamic_label);

    //4
    tft.setCursor(0,110);
    tft.println(screen_4.rows[3].static_label);
    tft.println(screen_4.rows[3].dynamic_label);

    //5
    tft.setCursor(0,135);
    tft.println(screen_4.rows[4].static_label);
    tft.println(screen_4.rows[4].dynamic_label);

    //6
    tft.setCursor(0,160);
    tft.println(screen_4.rows[5].static_label);
    tft.println(screen_4.rows[5].dynamic_label);

    //7
    tft.setCursor(0,185);
    tft.println(screen_4.rows[6].static_label);
    tft.println(screen_4.rows[6].dynamic_label);

    //8
    tft.setCursor(0,210);
    tft.println(screen_4.rows[7].static_label);
    tft.println(screen_4.rows[7].dynamic_label);
   
};

void window_5()
{
    Window screen_5; //array starts at 0

    //1
    screen_5.rows[0].static_label = "Custom Message";
    screen_5.rows[0].dynamic_label = "";
    screen_5.rows[0].id = 0;

    //2
    screen_5.rows[1].static_label = "Custom Message";
    screen_5.rows[1].dynamic_label = "";
    screen_5.rows[1].id = 0;
    
    //3
    screen_5.rows[2].static_label = "Custom Message";
    screen_5.rows[2].dynamic_label = "";
    screen_5.rows[2].id = 0;

    //4
    screen_5.rows[3].static_label = "Custom Message";
    screen_5.rows[3].dynamic_label = "";
    screen_5.rows[3].id = 0;

    //5
    screen_5.rows[4].static_label = "Custom Message";
    screen_5.rows[4].dynamic_label = "";
    screen_5.rows[4].id = 0;

    //6
    screen_5.rows[5].static_label = "Custom Message";
    screen_5.rows[5].dynamic_label = "";
    screen_5.rows[5].id = 0;

    //7
    screen_5.rows[6].static_label = "Custom Message";
    screen_5.rows[6].dynamic_label = "";
    screen_5.rows[6].id = 0;

    //8
    screen_5.rows[7].static_label = "Custom Message";
    screen_5.rows[7].dynamic_label = "";
    screen_5.rows[7].id = 0;
    
    /*  *   *   *   *
    * Printing Data *
    *   *   *   *   */

    tft.setTextColor(COLOR_CYAN); //space 25 for each

    //1
    tft.setCursor(0,35);
    tft.println(screen_5.rows[0].static_label);
    tft.println(screen_5.rows[0].dynamic_label);

    //2
    tft.setCursor(0,60);
    tft.println(screen_5.rows[1].static_label);
    tft.println(screen_5.rows[1].dynamic_label);

    //3
    tft.setCursor(0,85);
    tft.println(screen_5.rows[2].static_label);
    tft.println(screen_5.rows[2].dynamic_label);

    //4
    tft.setCursor(0,110);
    tft.println(screen_5.rows[3].static_label);
    tft.println(screen_5.rows[3].dynamic_label);

    //5
    tft.setCursor(0,135);
    tft.println(screen_5.rows[4].static_label);
    tft.println(screen_5.rows[4].dynamic_label);

    //6
    tft.setCursor(0,160);
    tft.println(screen_5.rows[5].static_label);
    tft.println(screen_5.rows[5].dynamic_label);

    //7
    tft.setCursor(0,185);
    tft.println(screen_5.rows[6].static_label);
    tft.println(screen_5.rows[6].dynamic_label);

    //8
    tft.setCursor(0,210);
    tft.println(screen_5.rows[7].static_label);
    tft.println(screen_5.rows[7].dynamic_label);
   
};