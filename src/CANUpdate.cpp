
/*
 *The file contains 3 functions for the CAN bus
 * void CAN_msg_setup(): Setting up the necessary mailboxes to receive 15 msg
 * void CAN_read(): Reading CAN msg from the ECU
 * void CAN_transmit(): Transmitting msg from the screen to the ECU
 * void canSniff(const CAN_message_t &msg): print out the information of the msg
*/ 

#include "CANUpdate.h"
#include "Arduino.h"

void CAN_msg_setup() 
{
  bool can_setup_status = false;
  // can_bus.setMBFilter(REJECT_ALL); // Block all the data before setting the filter
  can_setup_status = can_bus.setMBFilterRange(MB0, 0x1, 0x5);// Can't use msg 0
  if (can_setup_status != 1)
  {
    Serial.println("MB0 Setup Failed");
  }
  else {
    Serial.println("MB0 Passed\n");
  }

  can_setup_status = can_bus.setMBFilterRange(MB1, 0x6, 0x10);
  if (can_setup_status != 1)
  {
    Serial.println("MB1 Setup Failed");
  }
  else {
    Serial.println("MB1 Passed\n");
  }
  can_setup_status = can_bus.setMBFilterRange(MB2, 0x11, 0x15);
  if (can_setup_status != 1)
  {
    Serial.println("MB2 Setup Failed");
  }
  else {
        Serial.println("MB2 Passed\n");

  }
  CAN_read();
}

void CAN_read() //Read and print out message on specific mailboxes
{
  // can_bus.read(in_msg);
  can_bus.onReceive(MB0, canSniff); 
  can_bus.onReceive(MB1, canSniff);
  can_bus.onReceive(MB2, canSniff);
}

void CAN_transmit()
{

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


