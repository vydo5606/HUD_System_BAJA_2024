// Just for the CAN logic

// A function that updates CAN logic at 10 Hz (to read and transmit)

#include "CANUpdate.h"
#include <FlexCAN_T4.h>

// Set up CANFD mode
FlexCAN_T4FD<CAN1, RX_SIZE_256, TX_SIZE_16> can_1;

void CAN_update()
{
    can_1.begin();
    //can_1.setBaudRate(250000);

}


