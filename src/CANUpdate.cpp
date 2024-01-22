// Just for the CAN logic

// A function that updates CAN logic at 10 Hz (to read and transmit)

#include "CANUpdate.h"
#include <FlexCAN_T4.h>

// Set up CANFD mode
FlexCAN_T4FD<CAN1, RX_SIZE_256, TX_SIZE_16> can_1;
CANFD_message_t message;
static CANFD_message_t bus_message; // 
unsigned long l_time = 0;

void CAN_update()
{
    can_1.begin();
    unsigned long c_time = millis();
    while (c_time - l_time > 100) // Set the frequency at 10 Hz: 1000/10 = 100
    {
        if (can_1.read(message))
        {
            Serial.println("Reading meassage");
            can_1.write(bus_message);
        }
        l_time = c_time;
    } 
}


