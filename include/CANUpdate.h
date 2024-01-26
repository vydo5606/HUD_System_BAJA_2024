// The function contains all the commands for CAN logic
#pragma once
#include "FlexCAN_T4.h"

// Teensy 4.0, only CAN3 supports FD
extern FlexCAN_T4FD<CAN3, RX_SIZE_256, TX_SIZE_16>can_1; // Declare the can_1 variable

void CAN_update();
void canSniff(const CANFD_message_t &msg);
