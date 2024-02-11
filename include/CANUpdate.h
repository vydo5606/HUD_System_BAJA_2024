// The function contains all the commands for CAN logic
#pragma once
#include "FlexCAN_T4.h"

// Teensy 4.0, only CAN3 supports FD
extern FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16>can_r; // Declare the can_r 
extern FlexCAN_T4<CAN2, RX_SIZE_256, TX_SIZE_16>can_t; // Declare the can_t

extern CAN_message_t in_msg; // Message to read
extern CAN_message_t out_msg; // Message to write

void CAN_read();
void CAN_transmit();
void canSniff(const CAN_message_t &msg);
