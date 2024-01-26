// The function contains all the commands for CAN logic
#pragma once
#include "FlexCAN_T4.h"

extern FlexCAN_T4FD<CAN1, RX_SIZE_256, TX_SIZE_16 > can_1;

void CAN_update();