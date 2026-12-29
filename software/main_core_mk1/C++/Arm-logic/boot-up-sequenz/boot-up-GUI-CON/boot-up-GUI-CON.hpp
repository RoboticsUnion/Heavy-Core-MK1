#pragma once
#include <string>

class boot_up_GUI {
private:

public:
    bool boot_GUI();

    std::string version_GUI = "versionHTML 1.0\n";
    std::string version_robot_firmware = "versionRobotcode 1.0 BETA\n";
};

extern boot_up_GUI buG;

