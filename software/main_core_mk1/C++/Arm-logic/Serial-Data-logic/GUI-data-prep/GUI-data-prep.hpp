#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <regex>

class DataPrep {
    public:
        
        std::string read_serial_GUI_per_line(); // reads line from serial port one line

        std::vector<std::string> read_serial_GUI_code_block(); // reads line from serial port complete code block in vector line to line

        bool check_incoming_data_validate(const std::string& raw_incoming_data_per_line); // returns the proofed data input is raw data line

        std::vector<std::string> code_save_slot_1; // save slot 1 for a code block only variable should been loaded when you login out of json

        std::vector<std::string> code_save_slot_2; // save slot 2 for a code block only variable should been loaded when you login out of json

        std::vector<std::string> code_save_slot_3; // save slot 3 for a code block only variable should been loaded when you login out of json

        std::vector<std::string> error_return_code_blk; // return variable for existing errors in the code blk

        int error_count = 0; // variable for the errors that are in the code blk

        std::string error_buffer;


    private:
        std::vector<std::string> g_code_buffer; //buffer for the g-code data that is being read from the serial port

        std::string current_line = ""; //current line of data that is being read from the serial port
        
       
        const std::unordered_map<std::string, std::regex> COMMAND_GRAMMAR = {

            // Commands without arguments
            {"XSTOPX", std::regex(R"(^\s*$)")},
            {"XENDX",  std::regex(R"(^\s*$)")},

            // Enable / Disable motors and controllers
            {"ENAM", std::regex(
                R"(^\s*(ALL|[1-6]([,\s]+[1-6])*)\s*$)"
            )},
            {"DISM", std::regex(
                R"(^\s*(ALL|[1-6]([,\s]+[1-6])*)\s*$)"
            )},
            {"ENAC", std::regex(
                R"(^\s*(ALL|[1-6]([,\s]+[1-6])*)\s*$)"
            )},
            {"DISC", std::regex(
                R"(^\s*(ALL|[1-6]([,\s]+[1-6])*)\s*$)"
            )},

            // Movement: exactly six numeric values
            {"MOVE", std::regex(
                R"(^\s*-?[0-9]+(\.[0-9]+)?([,\s]+-?[0-9]+(\.[0-9]+)?){5}\s*$)"
            )},

            // Relative movement
            {"MOVEREL", std::regex(
                R"(^\s*-?[0-9]+(\.[0-9]+)?([,\s]+-?[0-9]+(\.[0-9]+)?){5}\s*$)"
            )},

            // Chamber commands
            {"CHAMBER", std::regex(
                R"(^\s*(FAN (ON|OFF|SPEED\+|SPEED-|AUTO)|LIGHTS (ON|OFF)|PSU (ON|OFF)|READ - (HUM|PRESS|TEMP|CONTROLER TEMP))\s*$)"
            )},

            // Single joint movement: Joint number + angle
            {"SJM", std::regex(
                R"(^\s*[1-7][,\s]+-?[0-9]+(\.[0-9]+)?\s*$)"
            )},

            // Repeat: six movement values + repeat count + three additional values
            {"REPEAT", std::regex(
                R"(^\s*-?[0-9]+(\.[0-9]+)?([,\s]+-?[0-9]+(\.[0-9]+)?){5}[,\s]+[1-9][0-9]*([,\s]+-?[0-9]+(\.[0-9]+)?){3}\s*$)"
            )},

            // Settings
            {"SET", std::regex(
                R"(^\s*(?:(SPEED|ACCEL|DECEL)\[(100|[1-9][0-9]?)\]|HOME\[[0-6]\]|CONFIG-NOW)\s*$)"
            )},

            // Standalone HOME command
            {"HOME", std::regex(
                R"(^\s*\[[0-6]\]\s*$)"
            )},

            // ROUND: RAD + radius + direction + angle
            {"ROUND", std::regex(
                R"(^\s*RAD\s+([1-9]|[1-9][0-9]|[1-9][0-9][0-9]|1000)\s*[+-]\s*([0-9]|[1-9][0-9]|[12][0-9][0-9]|3[0-5][0-9]|360)\s*$)"
            )},

            // STAND: Positive delay
            {"STAND", std::regex(
                R"(^\s*[1-9][0-9]{0,5}\s*$)"
        )}
};


};

extern DataPrep data_prep;

