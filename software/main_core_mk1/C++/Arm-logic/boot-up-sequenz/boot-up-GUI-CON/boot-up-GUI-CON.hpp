#pragma once
#include <string>

class boot_up_GUI {
private:

public:
    bool boot_GUI();

    std::string version_GUI = "versionHTML 1.2\n";
    std::string version_robot_firmware = "versionRobotcode 0.5\n";
};

extern boot_up_GUI buG;

