
/*
 *The file contains 3 functions for the CAN bus
 * void CAN_msg_setup(): Setting up the necessary mailboxes to receive 15 msg
 * void CAN_read(): Reading CAN msg from the ECU
 * void CAN_transmit(): Transmitting msg from the screen to the ECU
 * void canSniff(const CAN_message_t &msg): print out the information of the msg
*/ 

#include "CANUpdate.h"
#include "Arduino.h"

unsigned long last_time = 0;
bool is_CAN_active = true;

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
}

//Read and print out message 
void CAN_read(WindowManager& CAN_window_manager) 
{
    unsigned long current_time = millis();
    if (can_bus.read(in_msg) != 0)
    {

        if (is_CAN_active)
        {
            CAN_window_manager.windows[2].rows[0].dynamic_label = "CAN Bus processing";
            is_CAN_active = false;
        }
        switch(in_msg.id)
        {
            case 0x1:
            {
                // float eng_speed = (uint32_t)in_msg.buf[0] | (uint32_t)in_msg.buf[1] << 8 | (uint32_t)in_msg.buf[2] << 16 | (uint32_t)in_msg.buf[3] << 24;
                float eng_speed = *(float*)(&in_msg.buf[0]);
                Serial.println(in_msg.buf[0], HEX);
                Serial.println(in_msg.buf[1], HEX);
                Serial.println(in_msg.buf[2], HEX);
                Serial.println(in_msg.buf[3], HEX);
                Serial.println(in_msg.len);

                Serial.print("msg length \n");
                                Serial.println(eng_speed);

                CAN_window_manager.windows[0].rows[0].dynamic_label = String(eng_speed);
                break;
            }

            case 0x2:
            {
                float veh_speed = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[0].rows[1].dynamic_label = String(veh_speed);
                break;
            }

            case 0x3:
            {
                float thr_eng_speed = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[0].rows[2].dynamic_label = String(thr_eng_speed);
                break;
            }

            case 0x4:
            {
                float thr_veh_speed = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[0].rows[3].dynamic_label = String(thr_veh_speed);
                break;
            }

            case 0x5:
            {
                float sys_vol = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[0].dynamic_label = String(sys_vol);
                break;
            }

            case 0x6:
            {
                float sys_err = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[1].dynamic_label = String(sys_err);
                break;
            }

            case 0x7:
            {
                float ECVT_err = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[2].dynamic_label = String(ECVT_err);               
                break;
            }

            case 0x8:
            {
                float shift_pos = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[3].dynamic_label = String(shift_pos);
                break;
            }

            case 0x9:
            {
                float encoder_pos = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[4].dynamic_label = String(encoder_pos);
                break;
            }

            case 0x10:
            {
                float shift_mod = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[5].dynamic_label = String(shift_mod);
                break;
            }

            case 0x11:
            {
                float ECU_temp = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[6].dynamic_label = String(ECU_temp);
                break;
            }

            case 0x12:
            {
                float free_fall = in_msg.buf[0] | in_msg.buf[1] << 8 | in_msg.buf[2] << 16| in_msg.buf[3] << 24;
                CAN_window_manager.windows[1].rows[7].dynamic_label = String(free_fall);
                break;
            }
        }
        last_time = current_time;
    }
    else
    {
        unsigned long CAN_no_act_time = current_time - last_time;
        if (CAN_no_act_time > 20000 && is_CAN_active == false) // No CAN message received in 20 s
        {
            CAN_window_manager.windows[2].rows[0].dynamic_label = "CAN Bus fail";
            is_CAN_active = true;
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



