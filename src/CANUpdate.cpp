
/*
 *The file contains 3 functions for the CAN bus
 * void CAN_msg_setup(): Setting up the necessary mailboxes to receive 15 msg
 * void CAN_read(): Reading CAN msg from the ECU
 * void CAN_transmit(): Transmitting msg from the screen to the ECU
 * void canSniff(const CAN_message_t &msg): print out the information of the msg
*/ 

#include "CANUpdate.h"
#include "Arduino.h"
#include "Window.h"

String CAN_convert_to_string(const CAN_message_t &msg, String hex_to_string);

void CAN_msg_setup() 
{
  bool can_setup_status = false;
  can_bus.setMBFilter(REJECT_ALL); // Block all the data before setting the filter
  can_bus.setMB(MB0, RX, STD); // receiving, standard frame
  can_setup_status = can_bus.setMBFilterRange(MB0, 0x1, 0x5);// Can't use msg 0
  if (can_setup_status != 1)
  {
    Serial.println("MB0 Setup Failed");
  }
  else 
  {
    Serial.println("MB0 Passed\n");
  }
  
  can_bus.setMB(MB1, RX, STD); // receiving, standard frame
  can_setup_status = can_bus.setMBFilterRange(MB1, 0x6, 0x10);
  if (can_setup_status != 1)
  {
    Serial.println("MB1 Setup Failed");
  }
  else 
  {
    Serial.println("MB1 Passed\n");
  }

  can_bus.setMB(MB2, RX, STD); // receiving, standard frame
  can_setup_status = can_bus.setMBFilterRange(MB2, 0x11, 0x15);
  if (can_setup_status != 1)
  {
    Serial.println("MB2 Setup Failed");
  }
  else 
  {
    Serial.println("MB2 Passed\n");
  }
  CAN_read();
}

void CAN_read() //Read and print out message on specific mailboxes
{
  if(can_bus.read(in_msg) != 0)
  {
    canSniff(in_msg);
  }
}

void CAN_read_engine_speed(Window& CAN_msg_display)
{
  String blank;
  String engine_speed;
  if(can_bus.read(in_msg) != 0)
  {
    if(in_msg.id == 0x1)
    {
      engine_speed = CAN_convert_to_string(in_msg, blank);
      CAN_msg_display.rows[0].dynamic_label = engine_speed;
    }
  }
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

// Convert the message from CAN bus to a string value
String CAN_convert_to_string(const CAN_message_t &msg, String hex_to_string)
{
  hex_to_string = "";
  for ( uint8_t i = 0; i < msg.len; i++ ) 
  {
    hex_to_string = hex_to_string + msg.buf[i];
  } 

  return hex_to_string;
  
}


