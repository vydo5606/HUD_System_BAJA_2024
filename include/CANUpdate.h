// The function contains all the commands for CAN logic
#pragma once
#include "FlexCAN_T4.h"
#include "WindowManager.h"

// Teensy 4.0, only CAN3 supports FD
extern FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16>can_bus; // Declare the can_bus

extern CAN_message_t in_msg; // Message to read
extern CAN_message_t out_msg; // Message to write

void CAN_msg_setup();
void CAN_read(WindowManager& CAN_window_manager);
void canSniff(const CAN_message_t &msg);
