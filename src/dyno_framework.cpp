#include "Arduino.h"
#include "dyno_framework.h"
#include "sensors.h"
//#include "DataSaver.h"
#include "pins.h"

//DataSaver logger;

void init_dyno_framework(void){

    populate_sensor_info();
    Serial.println("Sensors populated");
    
}

void poll_sensors(){
    uint32_t now = 0;
    // itterate through all the sensors and check if the elapsed time is larger than the sampling period
    // for (uint8_t i = 0; i < NUM_OF_SENS; i++){
    for (uint8_t i = 1; i < 2; i++){
        now = millis();

        if (!sensors[i].enable);
        
        else if(abs(now - sensors[i].start_time) >= sensors[i].sample_period){
            sensors[i].read_value(i);
            //logger.cache_sensor_value(i); 
        }
        else if(abs(now - sensors[i].start_time) > 100000){
            Serial.println("Error program timed out sensors");
            Serial.println("Dyo_Framework_Line");  
            while(1);
        }
    }
}


