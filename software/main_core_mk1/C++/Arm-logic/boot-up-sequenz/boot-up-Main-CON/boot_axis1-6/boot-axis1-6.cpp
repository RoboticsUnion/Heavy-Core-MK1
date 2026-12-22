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

boot_up_axis1_6 bua1_6;

using namespace std;

namespace {
    void print_error(const std::string& key) {
        terminal_out.terminal_custom_output(
            terminal_out.terminal_error_output(key),
            ansi_color_chart::red
        );
        logger.log_to("[INFO] error output");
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
            terminal_out.terminal_custom_output(axis + ": wrong line: " + line, ansi_color_chart::red);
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
                terminal_out.terminal_custom_output(axis + ": " + name + " is missing or invalid", ansi_color_chart::red);
                ok = false;
                continue;
            }

            // - 4. NC or ERR: how important is the part?
            logger.log_to("[WARNING] " + axis + ": " + name + " is not OK");
            terminal_out.terminal_custom_output(axis + ": " + name + " is not OK", ansi_color_chart::yellow);

            if (name != "Temp" && name != "Load") {
                terminal_out.terminal_custom_output(axis + ": " + name + " is not OK", ansi_color_chart::red);
                ok = false;   // - important part, so this is an error
            }
        }

        return ok;
    }
}

bool boot_up_axis1_6::boot_axis() {
    // Discovery phase
    // Send PING command to the axis and wait for response
    if (data_send.send_data_back_CON1("CCS") == false) {   // Check controller status
        print_error("CCS_CHECK_FAILED");
        return false;
    }
    string response = data_rd_b.read_data_back_line_CON1(); // get response

    if (response == "CCS_FAILED") {
        print_error("CCS_CHECK_FAILED");
        logger.log_to("[ERROR] Controller Status: FAILED");
        return false;
    } else if (response == "CCS_OK") {
        terminal_out.terminal_custom_output("Controller Status: OK", ansi_color_chart::green); // - removed "+ response"
        logger.log_to("Controller Status: OK");
    } else {
        print_error("CCS_CHECK_FAILED_UNKNOWN");
        logger.log_to("[ERROR] Controller Status: UNKNOWN RESPONSE");
        return false;
    }

    // Axis discovery and configuration phase
    if (data_send.send_data_back_CON1("HW_CHECK") == false) {   // Check hardware status
        print_error("HW_CHECK_FAILED");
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
        print_error("HW_CHECK_FAILED_AXIS_COUNT");
        logger.log_to("[ERROR] Hardware Check: expected 6 axes, got " + to_string(hw_data.size()));
        terminal_out.terminal_custom_output("[ERROR] Hardware Check: expected 6 axes, got " + to_string(hw_data.size()), ansi_color_chart::red);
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
        print_error("HW_CHECK_FAILED_CRITICAL");
        return false;
    }

    terminal_out.terminal_custom_output("Hardware Check: OK", ansi_color_chart::green); // - new success message
    logger.log_to("Hardware Check: OK");
    return true; // - was missing before

    // Provisioning phase
    // From this section onwards, each axis is configured individually; the preceding section was structured such that everything followed one after another.
    

}