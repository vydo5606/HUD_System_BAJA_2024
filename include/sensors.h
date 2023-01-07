#ifndef SENSORS_h
#define SENSORS_h
#define NUM_OF_SENS 7
//#include "DataSaver.h"


    void poll_sensors(void);
    void populate_sensor_info(void);

    //NOTE:
    //#################################
    //for future additions any variable 
    //initialized using the array format
    //needs to be in the same order here
    //and in the index initializing the 
    //sensor 


    struct Sensor{
        String name;             //identifyer for all print statment references
        String units;            //units associated with the sensor value
        uint8_t pin;             //pin number of sensor input (parsed from pins.h file)
        uint64_t sample_period;  //interval each sensor will be polled in ms
        void (*read_value)(int); //function used to read the value of each sensor
        
        int8_t min_reading;      //min value the sensor can measure not raw output but converted measurment ie inches
        uint16_t max_reading;    //min value the sensor can measure not raw output but converted measurment ie inches
        uint8_t min_voltage;     //min value the sensor can ouput in V
        float max_voltage;       //max value the sensor can ouput in V
        bool enable;             //enable for measuring each sensor

        String data_file_name;                  //file name that the sensor data will be saved to
        //double cache[storage::cache_length];    //number of values stored before writing to sd card
        uint8_t cache_counter;                  //counter to track cache size
        
        double value;                       //value of most recent reading
        volatile uint32_t counter;          //counter to incriment interupt based sensors (not used by all sensors)
        uint64_t start_time;                //time of last sensor reading
        volatile uint64_t interupt_start;   //time interupt based sensors most recently started 
        volatile uint64_t interupt_stop;    //time interupt based sensors most recently finished
                
    };



    extern Sensor sensors[NUM_OF_SENS];    
#endif