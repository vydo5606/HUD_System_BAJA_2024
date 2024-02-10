// The function contains all the commands for CAN logic
#pragma once
#include "FlexCAN_T4.h"

// Teensy 4.0, only CAN3 supports FD
extern FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16>can_1; // Declare the can_1 variable
extern FlexCAN_T4<CAN2, RX_SIZE_256, TX_SIZE_16>can_2; // Declare the can_2 variable

extern CAN_message_t r_msg; // Receive message
extern CAN_message_t t_msg; // Transmit message

void CAN_update();
void canSniff(const CAN_message_t &msg);
