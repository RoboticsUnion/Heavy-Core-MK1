#pragma once
#include <string>

class DataReceiveAsk {
private:
    int discovered_axis;

public:
    bool boot_axis();
    bool homing_axis();

    std::string hw_info_axis1;
    std::string hw_info_axis2;
    std::string hw_info_axis3;
    std::string hw_info_axis4;
    std::string hw_info_axis5;
    std::string hw_info_axis6;
};

extern DataReceiveAsk data_receive_ask;
