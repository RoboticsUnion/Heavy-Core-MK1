#pragma once
#include <string>

class boot_up_axis1_6 {
private:
    int discovered_axis;

    std::string output_home_warning = R"(
================================================================
                  AXIS BOOT PREPARATION
================================================================

WARNING: This is NOT a collaborative robot!
It cannot detect people or obstacles and will not stop on contact.

DO NOT TOUCH the robot while it is powered or moving.

BEFORE HOMING:
  - Keep children and pets away from the robot.
  - Make sure nobody is inside the working area.
  - Remove tools, cables and loose objects from the range of motion.
  - Check that the robot base is securely mounted.
  - Check that all endstops are connected and working.
  - Keep the emergency stop or power switch within reach.

DO NOT START HOMING:
  - if any endstop is disconnected
  - if any endstop is damaged or defective
  - if any wiring is loose or damaged
  - if any mechanical part is loose or blocked

HOMING SEQUENCE:
  The axes are homed one after another.
  This process may take a long time. Please be patient and
  keep watching the robot until homing is complete.

IN CASE OF UNEXPECTED MOVEMENT OR NOISE:
  Stop the robot immediately and disconnect the power.
  Secure the arm against falling, as it may drop without power.

================================================================
)";

public:
    bool boot_axis();
    bool homing_axis(int axis);

    std::string hw_info_axis1;
    std::string hw_info_axis2;
    std::string hw_info_axis3;
    std::string hw_info_axis4;
    std::string hw_info_axis5;
    std::string hw_info_axis6;
};

extern boot_up_axis1_6 bua1_6;
