/*
 * Boot-up sequence for axis 1-6
 * ===================================================================================================
 * Step          | Master -> Axis (request)                 | Axis -> Master (response)
 * --------------|------------------------------------------|-----------------------------------------
 * 1. Discovery  | Asks: "Axis X, are you there?" (PING)    | ID and status (PONG_OK / error code)
 * 2. Diagnosis  | "Which sensors are ready?" (CHECK_HW)    | Checks HW, sends bitmask (ENC_OK, ...)
 * 3. Provision  | Sends tolerances, limits (CONFIG_DATA)   | Stores in RAM, CONFIG_ACK, driver on
 * 4. Homing     | Start signal: "Home now!" (START_HOME)   | Runs homing, reports HOMED_OK / HOME_ERR
 * 5. Next axis
 */

#include "boot-axis1-6.hpp"
#include "../../Arm-logic/Serial-Data-logic/Data-send-back/Data-send-back.hpp"
#include "../../Arm-logic/Serial-Data-logic/read-serial-con1-2/read-serial-con1-2.hpp"
#include "../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../Terminal/Terminal-IN/Terminal-IN.hpp"
#include "../ansi_color_chart/ansi_color_chart.hpp"
#include "../../Terminal/Login-Register-Presetloading/usr-manager/usr-manager.hpp"
#include <thread>
#include <chrono>


boot_up_axis1_6 bua1_6;

using namespace std;

namespace {

    void secure() {
        terminal_out.terminal_custom_output("PRESET SEND 1:: OK \n HOMING....", ansi_color_chart::green);
        terminal_out.terminal_custom_output("ATTENTION PLEAS DO NOT INTERRUPT THE HOMING SEQUENCE - THIS ROBOT IS NOT COLLABORATIVE AND DOES NOT SEE YOUR PRESENCE (press enter)", ansi_color_chart::bg_red);
        terminal_in.terminal_read_line();
        return;
    }
    // - New function: checks ONE line, for example
    // - "Axis1:CON:OK,Temp:OK,Load:OK,stepper:OK,encoder:OK,ISC:OK"
    bool check_axis(string line, int number) {
        string axis = "Axis" + to_string(number);

        // - Remove the line ending and add a comma, so EVERY value ends with a comma
        if (!line.empty() && line.back() == '\r') line.pop_back();
        line += ",";

        // - 1. Does the line start with the correct axis number?
        if (line.find(axis + ":") != 0) {
            logger.log_to("[ERROR] " + axis + ": wrong line: " + line);
            terminal_out.print_error("HW_BAD_LINE", axis + ": " + line);
            return false;
        }

        string names[] = { "CON", "Temp", "Load", "stepper", "encoder", "ISC" };
        bool ok = true;

        for (string name : names) {
            // - 2. Part is fine, continue with the next one
            if (line.find(name + ":OK,") != string::npos) continue;

            // - 3. Was anything valid sent at all?
            bool nc  = line.find(name + ":NC,")  != string::npos;
            bool err = line.find(name + ":ERR,") != string::npos;

            if (!nc && !err) {
                logger.log_to("[ERROR] " + axis + ": " + name + " is missing or invalid");
                terminal_out.print_error("HW_PART_INVALID", axis + " " + name);
                ok = false;
                continue;
            }

            // - 4. NC or ERR: how important is the part?
            logger.log_to("[WARNING] " + axis + ": " + name + " is not OK");

            if (name != "Temp" && name != "Load") {
                terminal_out.print_error("HW_PART_NOT_OK", axis + " " + name);
                ok = false;   // - important part, so this is an error
            } else {
                terminal_out.print_warning("warning_HW_part_not_ok", axis + " " + name);
            }
        }

        return ok;
    }
}

bool boot_up_axis1_6::homing_axis(int axis) {
    // Not implemented yet.
    
    return false;

}

bool boot_up_axis1_6::boot_axis() {

    // HERE WE MUST ADD AN PREPERATION TEXT

    terminal_out.terminal_custom_output(output_home_warning, ansi_color_chart::yellow);

    // Discovery phase
    // Send PING command to the axis and wait for response
    if (data_send.send_data_back_CON1("CCS") == false) {   // Check controller status
        terminal_out.print_error("CCS_CHECK_FAILED");
        return false;
    }
    string response = data_rd_b.read_data_back_line_CON1(); // get response

    if (response == "CCS_FAILED") {
        terminal_out.print_error("CCS_CHECK_FAILED");
        logger.log_to("[ERROR] Controller Status: FAILED");
        return false;
    } else if (response == "CCS_OK") {
        terminal_out.terminal_custom_output("Controller Status: OK", ansi_color_chart::green); // - removed "+ response"
        logger.log_to("Controller Status: OK");
    } else {
        terminal_out.print_error("CCS_CHECK_FAILED_UNKNOWN");
        logger.log_to("[ERROR] Controller Status: UNKNOWN RESPONSE");
        return false;
    }

    // Axis discovery and configuration phase
    if (data_send.send_data_back_CON1("HW_CHECK") == false) {   // Check hardware status
        terminal_out.print_error("HW_CHECK_FAILED");
        return false;
    }

    vector<string> hw_data = data_rd_b.read_data_back_blk_CON1();

    // Clean up previous hardware info
    hw_info_axis1.clear();
    hw_info_axis2.clear();
    hw_info_axis3.clear();
    hw_info_axis4.clear();
    hw_info_axis5.clear();
    hw_info_axis6.clear();
    discovered_axis = 0; // - reset the counter too

    // - The switch was replaced: there must be exactly 6 lines
    if (hw_data.size() != 6) {
        terminal_out.print_error("HW_CHECK_FAILED_AXIS_COUNT", "expected 6 axes, got " + to_string(hw_data.size()));
        return false;
    }

    // - Store the lines (counting starts at 0)
    hw_info_axis1 = hw_data[0];
    hw_info_axis2 = hw_data[1];
    hw_info_axis3 = hw_data[2];
    hw_info_axis4 = hw_data[3];
    hw_info_axis5 = hw_data[4];
    hw_info_axis6 = hw_data[5];
    discovered_axis = 6;

    // - Check every line
    bool all_ok = true;
    for (int i = 0; i < 6; i++) {
        if (!check_axis(hw_data[i], i + 1)) all_ok = false;
    }

    if (!all_ok) {
        terminal_out.print_error("HW_CHECK_FAILED_CRITICAL");
        return false;
    }

    terminal_out.terminal_custom_output("Hardware Check: OK", ansi_color_chart::green); // - new success message
    logger.log_to("Hardware Check: OK");

    // Provisioning phase
    // From this section onwards, each axis is configured individually; the preceding section was structured such that everything followed one after another.
    
    data_send.send_data_back_CON1("Axis1 SPR"); // SPR - Start Preset Recieve

    this_thread::sleep_for(std::chrono::milliseconds(200));

    #define SEND(feld) do { \
        data_send.send_data_back_CON1(to_string(usr_manager.config.feld)); \
        std::this_thread::sleep_for(std::chrono::milliseconds(20)); \
    } while (0)

    #define SEND_AXIS(n)                     \
        SEND(axis_##n##_acceleration);       \
        SEND(axis_##n##_deceleration);       \
        SEND(axis_##n##_delta_istr_max);     \
        SEND(axis_##n##_delta_istr_min);     \
        SEND(axis_##n##_endstop_max_angle);  \
        SEND(axis_##n##_endstop_min_angle);  \
        SEND(axis_##n##_gear_ratio);         \
        SEND(axis_##n##_homing_direction);   \
        SEND(axis_##n##_homing_offset);      \
        SEND(axis_##n##_homing_speed);       \
        SEND(axis_##n##_max_angle);          \
        SEND(axis_##n##_max_current);        \
        SEND(axis_##n##_max_load);           \
        SEND(axis_##n##_max_motor_temp);     \
        SEND(axis_##n##_max_speed);          \
        SEND(axis_##n##_microsteps);         \
        SEND(axis_##n##_min_angle);          \
        SEND(axis_##n##_speed);              \
        SEND(axis_##n##_steps_per_rev);      \
        SEND(axis_##n##_x_offset);           \
        SEND(axis_##n##_y_offset);           \
        SEND(axis_##n##_z_offset)


    SEND_AXIS(1);
    data_send.send_data_back_CON1("CRC1 22");
    if(data_rd_b.read_data_back_line_CON1() == "ERR"){
        terminal_out.print_error("boot_axis_return_err");
        return false;
    }

    this_thread::sleep_for(std::chrono::milliseconds(200));

    secure();

    // homing
    if(bua1_6.homing_axis(1) == false){
        terminal_out.print_error("err_homing");
        return false;
    }

    terminal_out.terminal_custom_output("HOMING FINISHED AXIS 1", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(200));

    SEND_AXIS(2);
    data_send.send_data_back_CON1("CRC1 22");
    if(data_rd_b.read_data_back_line_CON1() == "ERR"){
        terminal_out.print_error("boot_axis_return_err");
        return false;
    }
    this_thread::sleep_for(std::chrono::milliseconds(200));

    secure();

    // homing
    if(bua1_6.homing_axis(2) == false){
        terminal_out.print_error("err_homing");
        return false;
    }

    terminal_out.terminal_custom_output("HOMING FINISHED AXIS 1", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(200));

    SEND_AXIS(3);
    data_send.send_data_back_CON1("CRC1 22");
    if(data_rd_b.read_data_back_line_CON1() == "ERR"){
        terminal_out.print_error("boot_axis_return_err");
        return false;
    }
    this_thread::sleep_for(std::chrono::milliseconds(200));

    secure();

    if(bua1_6.homing_axis(3) == false){
        terminal_out.print_error("err_homing");
        return false;
    }
    terminal_out.terminal_custom_output("HOMING FINISHED AXIS 1", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(200));

    SEND_AXIS(4);
    data_send.send_data_back_CON1("CRC1 22");
    if(data_rd_b.read_data_back_line_CON1() == "ERR"){
        terminal_out.print_error("boot_axis_return_err");
        return false;
    }
    this_thread::sleep_for(std::chrono::milliseconds(200));

    secure();

    if(bua1_6.homing_axis(4) == false){
        terminal_out.print_error("err_homing");
        return false;
    }

    terminal_out.terminal_custom_output("HOMING FINISHED AXIS 1", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(200));

    SEND_AXIS(5);
    data_send.send_data_back_CON1("CRC1 22");
    if(data_rd_b.read_data_back_line_CON1() == "ERR"){
        terminal_out.print_error("boot_axis_return_err");
        return false;
    }
    this_thread::sleep_for(std::chrono::milliseconds(200));

    secure();

    if(bua1_6.homing_axis(5) == false){
        terminal_out.print_error("err_homing");
        return false;
    }

    terminal_out.terminal_custom_output("HOMING FINISHED AXIS 1", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(200));

    SEND_AXIS(6);
    data_send.send_data_back_CON1("CRC1 22");
    if(data_rd_b.read_data_back_line_CON1() == "ERR"){
        terminal_out.print_error("boot_axis_return_err");
        return false;
    }
    this_thread::sleep_for(std::chrono::milliseconds(200));

    secure();

    // homing
    if(bua1_6.homing_axis(6) == false){
        terminal_out.print_error("err_homing");
        return false;
    }

    terminal_out.terminal_custom_output("HOMING FINISHED AXIS 1", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(200));

    terminal_out.terminal_custom_output("AXIS WERE BOOTED!", ansi_color_chart::green);

    return true;

}