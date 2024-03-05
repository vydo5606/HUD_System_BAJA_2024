
/*
 *The file contains 3 functions for the CAN bus
 * void CAN_msg_setup(): Setting up the necessary mailboxes to receive 15 msg
 * void CAN_read(): Reading CAN msg from the ECU
 * void CAN_transmit(): Transmitting msg from the screen to the ECU
 * void canSniff(const CAN_message_t &msg): print out the information of the msg
*/ 

#include "CANUpdate.h"

void CAN_msg_setup() 
{
  can_bus.setMBFilter(REJECT_ALL); // Block all the data before setting the filter
  can_bus.setMBFilterRange(MB0, 0x1, 0x5);
  can_bus.setMBFilterRange(MB1, 0x6, 0x10);
  can_bus.setMBFilterRange(MB2, 0x11, 0x15);
}

void CAN_read()
{
  if (can_bus.read(in_msg) == 0) // Check to see if there is message in the r_msg
  {
    Serial.println("Message from CAN bus not is not received");
  }
  else
  {
    Serial.print("Receiving message from CAN");
    can_bus.write(out_msg); // Testing: write the in_msg in the out_msg
    canSniff(in_msg); // Print out the message
  }
    
}

void CAN_transmit()
{
  can_bus.write(out_msg); // Transmit (write) message
  canSniff(out_msg);
}

// General callback print out function from the website
void canSniff(const CAN_message_t &msg) 
{
  Serial.print("MB "); Serial.print(msg.mb);
  Serial.print("  OVERRUN: "); Serial.print(msg.flags.overrun);
  Serial.print("  LEN: "); Serial.print(msg.len);
  Serial.print(" EXT: "); Serial.print(msg.flags.extended);
  Serial.print(" TS: "); Serial.print(msg.timestamp);
  Serial.print(" ID: "); Serial.print(msg.id, HEX);
  Serial.print(" Buffer: ");
  for ( uint8_t i = 0; i < msg.len; i++ ) 
  {
    Serial.print(msg.buf[i], HEX); Serial.print(" ");
  } 
  Serial.println();
}


