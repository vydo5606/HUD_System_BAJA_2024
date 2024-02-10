// Just for the CAN logic

// A function that updates CAN logic at 10 Hz (to read and transmit)

#include "CANUpdate.h"

void CAN_read()
{
  if (can_1.read(can_msg) == 0) // Check to see if there is message in the r_msg
  {
    Serial.println("Message from CAN bus not is not received");
  }
  else
  {
    Serial.print("Receiving message from CAN");
    can_2.write(can_msg); // Write the message on can 2
    canSniff(can_msg); // Print out the message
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


