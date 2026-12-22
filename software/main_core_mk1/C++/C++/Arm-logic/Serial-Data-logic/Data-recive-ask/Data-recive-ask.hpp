#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <regex>

class DataReciveAsk {
    private:
        bool read_sensor_data(int sensor_id); // reads one line from the serial port
        bool read_all_sensor_data(); // reads a complete code block from the serial port into a vector, line by line
        
    public:
        double motor1_temp_value_a1 = -273.15; // The value -273.15 is the lowest possible value for a temperature sensor in Celsius, indicating that the sensor is not providing valid data. This value is used as a default or error state to signify that the temperature reading is not available or has failed.
        double motor1_temp_value_a2 = -273.15;
        double motor2_temp_value_a2 = -273.15;
        double motor1_temp_value_a3 = -273.15;
        double motor1_temp_value_a4 = -273.15;
        double motor1_temp_value_a5 = -273.15;
        double motor1_temp_value_a6 = -273.15;

        double chamber_temp1 = -273.15;
        double chamber_temp2 = -273.15;
        double chamber_temp3 = -273.15;
};


extern DataReciveAsk data_recive_ask;

