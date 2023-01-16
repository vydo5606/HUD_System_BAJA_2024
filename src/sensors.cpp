#include "Arduino.h"
#include "dyno_framework.h"
#include "sensors.h"
#include "pins.h"
//#include "DataSaver.h"

//Sensor sensors[NUM_OF_SENS] = {0};

//Function headers
//========================================================= 
void read_rpm_sensor(int);
void read_rpm1(int);
void read_rpm2(int);
void read_tps(int);
void read_belt_temp(int);
void read_belt_diameter_primary(int);
void read_belt_diameter_secondary(int);
void read_belt_speed(int);

void isr_secondary_rpm(void);
void isr_engine_rpm(void);
void isr_belt_start(void);
void isr_belt_stop(void);

/**
 * @brief initializes all sensor requirements for pinmodes, functions, interupts and information
 * 
 */
void populate_sensor_info(void){
        
    sensors[0] = Sensor{
        .name = "RPM2",
        .units = "RPM",
        .pin = pins::inductive_secindary_rpm,
        .sample_period = 1000,
        .read_value = read_rpm2,
        .min_reading = 0,
        .max_reading = 0,
        .min_voltage = 0,
        .max_voltage = 0,
        .enable = true,      
    };

    sensors[1] = Sensor{
        .name = "RPM1",
        .units = "RPM",
        .pin = pins::engine_rpm,
        .sample_period = 200,
        .read_value = read_rpm1,
        .min_reading = 0,
        .max_reading = 0,
        .min_voltage = 0,
        .max_voltage = 0,
        .enable = true
    };

     sensors[2] = Sensor{
        .name = "TPS",
        .units = "%",
        .pin = pins::tps,
        .sample_period = 1000,
        .read_value = read_adc,
        .min_reading = 100,
        .max_reading = 0,
        .min_voltage = 0,
        .max_voltage = 5, //need to fix this conversion not fully 0-100%
        .enable = true
    }; 

    sensors[3] = Sensor{
        .name = "TEMP",
        .units = "°C",
        .pin = pins::belt_temp,
        .sample_period = 4000,
        .read_value = read_adc,
        .min_reading = -18,
        .max_reading = 202,
        .min_voltage = 0,
        .max_voltage = 3.3,  
        .enable = true
    }; 

    sensors[4] = Sensor{
        .name = "DIAM1",
        .units = "mm", 
        .pin = pins::belt_diameter_primary,
        .sample_period = 1500,
        .read_value = read_adc,
        .min_reading = 50,
        .max_reading = 400,
        .min_voltage = 0,
        .max_voltage = 3.3,
        .enable = true
    };

    sensors[5] = Sensor{
        .name = "DIAM2",
        .units = "mm",
        .pin = pins::belt_diameter_secondary,
        .sample_period = 1500,
        .read_value = read_adc,
        .min_reading = 50,
        .max_reading = 400,
        .min_voltage = 0,
        .max_voltage = 3.3,
        .enable = true
    };  

    sensors[6] = Sensor{
        .name = "BELT_SPEED",
        .units = "mph",
        .pin = pins::belt_speed,
        .sample_period = 1500,
        .read_value = read_belt_speed,
        .min_reading = 50,
        .max_reading = 400,
        .min_voltage = 0,
        .max_voltage = 3.3,
        .enable = true
    }; 

    //initialize all sensor interupt counters to 0 and initialize all pins as input
    for (uint8_t i = 0; i < NUM_OF_SENS; i++){
        sensors[i].value = 0;
        sensors[i].cache_counter = 0;              //counter to track cache size
        sensors[i].counter = 0;
        sensors[i].interupt_stop = 0;
        sensors[i].interupt_start = 0;
                
        pinMode(sensors[i].pin, INPUT);
    }
    
    pinMode(pins::led_blue,OUTPUT);
    pinMode(pins::led_red,OUTPUT);
    pinMode(pins::intr_test_pin, OUTPUT);
    attachInterrupt(digitalPinToInterrupt(sensors[0].pin), isr_secondary_rpm, FALLING); //secondary RPM ISR initialization
    attachInterrupt(digitalPinToInterrupt(sensors[1].pin), isr_engine_rpm,    FALLING); //engine RPM ISR initialization
    attachInterrupt(digitalPinToInterrupt(sensors[6].pin), isr_belt_start,    FALLING); //belt speed ISR 1/2 initialization
    attachInterrupt(digitalPinToInterrupt(sensors[6].pin), isr_belt_stop,     RISING);  //belt speed ISR 2/2 initialization
    
    //initialize all sensor reference times to current clock time after initialization (must be the last lines of initialization code)
    uint64_t start = millis();
    for (uint8_t i = 0; i < NUM_OF_SENS; i++){
        sensors[i].start_time = start;
    }
}

/**
 * @brief calculates the RPM for interupt incrimentation based sensors
 * used for sensors 0(secondary RPM) and 1(engine RPM)
 * 
 * @param i the sensor number of the desired rpm
 */
void read_rpm_sensor(int i){
    sensors[i].value = ((float)sensors[i].counter)/(((float)sensors[i].sample_period))*60*1000;
    Serial.println(millis());
}

void read_rpm1(int i){
    read_rpm_sensor(i);
    // Serial.print(sensors[i].name);Serial.print(" time: ");Serial.println(sensors[i].interupt_start-sensors[i].interupt_stop);
    // Serial.print(sensors[i].name);Serial.print(": ");Serial.print(sensors[i].value);Serial.print(" ");Serial.println(sensors[i].units);
    // Serial.print(sensors[i].name);Serial.print(" counter: ");Serial.println(sensors[i].counter);
    sensors[i].counter = 0;
    sensors[i].start_time = millis();
}

void read_rpm2(int i){
    read_rpm_sensor(i);
    sensors[i].value = ((float)sensors[i].value)/20;// how to draw data, replace the i with #sensor
    Serial.print(sensors[i].name);Serial.print(": ");Serial.print(sensors[i].value);Serial.print(" ");Serial.println(sensors[i].units);
    Serial.print(sensors[i].name);Serial.print(" counter: ");Serial.println(sensors[i].counter);
    sensors[i].counter = 0;
    sensors[i].start_time = millis();
}

/**
 * @brief converts the analog reading to a voltage from 0V to 5V (this function should only be envoked by a sensor callback function never the user)
 *        the 0-5V signal will then be converted to the sensors measurment units (I.E 50 - 400 mm)
 * 
 * @param i desired sensor to read and convert
 */
void read_5v_ADC_sensor(int i){
    sensors[i].value = analogRead(sensors[i].pin)*(5.0/1023.0);//using float data types since decimal value
    sensors[i].value = ((sensors[i].value - sensors[i].min_voltage)* (sensors[i].max_reading - sensors[i].min_reading) / (sensors[i].max_voltage - sensors[i].min_voltage)) + sensors[i].min_reading; 
}

/**
 * @brief reads the analog value from the sensor and converts to a the range of the sensor (need to adjust TPS it isnt 0-100%)
 * 
 * @param i sensor ID for the belt temp sensor
 */
void read_adc(int i){
    read_5v_ADC_sensor(i);
    Serial.print(sensors[i].name);Serial.print(": ");Serial.print(sensors[i].value);Serial.print(" ");Serial.println(sensors[i].units);
    sensors[i].start_time = millis();
}



/**
 * @brief calculates the belt speed based on the amount of time a given length of belt takes to pass the sensor
 * 
 * @param i sensor ID for the belt speed sensor 
 */
void read_belt_speed(int i){
    sensors[i].value =  100 / (sensors[i].interupt_stop - sensors[i].interupt_start); //the 100 will need to be updated to the length of belt that is reflective
    Serial.print(sensors[i].name);Serial.print(": ");Serial.print(sensors[i].value);Serial.print(" ");Serial.println(sensors[i].units);
    // sensors[i].interupt_stop = 0;
    // sensors[i].interupt_start = 0;
    sensors[i].start_time = millis();    
}



/**
 * @brief Interupt routine that is triggered every time the secondary RPM sensor falls low (assuming an active low sensor)
 * 
 */
void isr_secondary_rpm(void){
    sensors[0].counter = sensors[0].counter+1;
}

/**
 * @brief Interupt routine that is triggered every time the engine RPM sensor falls low (assuming an active low sensor)
 * 
 */
void isr_engine_rpm(void){
    digitalWrite(pins::intr_test_pin, HIGH);
    sensors[1].counter = sensors[1].counter+1;
    digitalWrite(pins::intr_test_pin, LOW);

}

/**
 * @brief Interupt routine that is triggered every time the belt reflector sensor goes low (assuming an active low sensor)
 * 
 */
void isr_belt_start(void){
    sensors[6].interupt_start = millis();
}

/**
 * @brief Interupt routine that is triggered every time the belt reflector  sensor goes high (ssuming an active low sensor)
 * 
 */
void isr_belt_stop(void){
    sensors[6].interupt_stop = millis();
}