// quick functions for connecting the serial ports GUI, CON1 (MAIN), CON2 (CHAMBER)

#include "quick_functions.hpp"
#include "../Arm-logic/boot-up-sequenz/boot-up-Chamber-CON/boot-up-Chamber-CON.hpp"
#include "../Arm-logic/boot-up-sequenz/boot-up-GUI-CON/boot-up-GUI-CON.hpp"
#include "../Arm-logic/boot-up-sequenz/boot-up-Main-CON/boot_axis1-6/boot-axis1-6.hpp"
#include "../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../Terminal/Terminal-IN/Terminal-IN.hpp"
#include "../ansi_color_chart/ansi_color_chart.hpp"
#include "../Arm-logic/Serial-Data-logic/Serial-conection/serial-conection.hpp"
#include <thread>
#include <chrono>
#include <string>
#include <vector>

namespace {
    // Prints the message for an error key from error_list.txt and logs it.
    void print_error(const std::string& key, const std::string& detail = "") {
        const std::string extra = detail.empty() ? "" : " (" + detail + ")";
        terminal_out.terminal_custom_output(
            terminal_out.terminal_error_output(key) + extra,
            ansi_color_chart::red
        );
        logger.log_to("[ERROR] " + key + extra);
    }
}

quick_functions qf;

using namespace std;

bool quick_functions::fast_boot() {
    terminal_out.terminal_custom_output("Starting fast boot sequence...", ansi_color_chart::white);

    if (!buG.boot_GUI()) {
        logger.log_to("[ERROR] GUI Boot: FAILED");
        print_error("GUI_BOOT_ERR");
        return false;
    }

    terminal_out.terminal_custom_output("GUI Boot successful. Waiting 2 seconds...", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(2000)); // Wait for GUI to boot

    if (!buC.boot_Chamber_CON()) {
        logger.log_to("[ERROR] Chamber CON Boot: FAILED");
        print_error("CHAMBER_BOOT_ERR");
        return false;
    }

    terminal_out.terminal_custom_output("Chamber CON Boot successful. Waiting 2 seconds...", ansi_color_chart::green);

     this_thread::sleep_for(std::chrono::milliseconds(2000)); // Wait for GUI to boot

    if (!bua1_6.boot_axis()) {
        logger.log_to("[ERROR] Axis Boot: FAILED");
        print_error("AXIS_BOOT_ERR");
        return false;
    }

    terminal_out.terminal_custom_output("Axis Boot successful. Waiting 2 seconds...", ansi_color_chart::green);

    this_thread::sleep_for(std::chrono::milliseconds(2000)); // Wait for GUI to boot

    terminal_out.terminal_custom_output("Fast boot sequence completed successfully.", ansi_color_chart::green);

    return true;
}

bool quick_functions::fast_conection() {
    logger.log_to("[DEBUG] Starting fast connection sequence...");
    terminal_out.terminal_custom_output("Starting fast connection sequence...", ansi_color_chart::white);

    terminal_out.terminal_custom_output("Searching for serial ports...", ansi_color_chart::white);
    vector<string> serial_ports = serial.search_for_serial_ports();

    for(int i = 0; i < serial_ports.size(); i++) {
        terminal_out.terminal_custom_output("SERIAL- " + serial_ports[i], ansi_color_chart::white);
        logger.log_to("[DEBUG] SERIAL- " + serial_ports[i]);
    }

    terminal_out.terminal_custom_output("Enter GUI COM port:", ansi_color_chart::white);
    string GUI_port = terminal_in.terminal_read_line();
    terminal_out.terminal_custom_output("Enter GUI baud rate:", ansi_color_chart::white);
    string GUI_baudrate = terminal_in.terminal_read_line();

    logger.log_to("[DEBUG] GUI Port: " + GUI_port + ", Baudrate: " + GUI_baudrate);

    terminal_out.terminal_custom_output("Enter CON1(MAIN) COM port:", ansi_color_chart::white);
    string CON1_port = terminal_in.terminal_read_line();
    terminal_out.terminal_custom_output("Enter CON1(MAIN) baud rate:", ansi_color_chart::white);
    string CON1_baudrate = terminal_in.terminal_read_line();

    logger.log_to("[DEBUG] CON1 Port: " + CON1_port + ", Baudrate: " + CON1_baudrate);

    terminal_out.terminal_custom_output("Enter CON2(CHAMBER) COM port:", ansi_color_chart::white);
    string CON2_port = terminal_in.terminal_read_line();
    terminal_out.terminal_custom_output("Enter CON2(CHAMBER) baud rate:", ansi_color_chart::white);
    string CON2_baudrate = terminal_in.terminal_read_line();

    logger.log_to("[DEBUG] CON2 Port: " + CON2_port + ", Baudrate: " + CON2_baudrate);

    if(serial.serial_conect_GUI(GUI_port, stoi(GUI_baudrate)) == "Connection was successful!") {
        terminal_out.terminal_custom_output("GUI connection successful!", ansi_color_chart::green);
        logger.log_to("[DEBUG] GUI connection successful!");
    } else {
        print_error("SERIAL_CONNECT_FAILED", "GUI");
        logger.log_to("[DEBUG] GUI connection failed!");
        return false;
    }
    if(serial.serial_conect_CON1(CON1_port, stoi(CON1_baudrate)) == "Connection was successful!") {
        terminal_out.terminal_custom_output("CON1 connection successful!", ansi_color_chart::green);
        logger.log_to("[DEBUG] CON1 connection successful!");
    } else {
        print_error("SERIAL_CONNECT_FAILED", "CON1");
        logger.log_to("[DEBUG] CON1 connection failed!");
        return false;
    }
    if(serial.serial_conect_CON2(CON2_port, stoi(CON2_baudrate)) == "Connection was successful!") {
        terminal_out.terminal_custom_output("CON2 connection successful!", ansi_color_chart::green);
        logger.log_to("[DEBUG] CON2 connection successful!");
    } else {
        print_error("SERIAL_CONNECT_FAILED", "CON2");
        logger.log_to("[DEBUG] CON2 connection failed!");
        return false;
    }

    return true;
}

bool quick_functions::fast_disconection() {
    logger.log_to("[DEBUG] Starting fast disconnection sequence...");
    terminal_out.terminal_custom_output("Starting fast disconnection sequence...", ansi_color_chart::white);

    serial.disconnect_serial_GUI();
    serial.disconnect_serial_CON1();
    serial.disconnect_serial_CON2();

    terminal_out.terminal_custom_output("All serial connections disconnected.", ansi_color_chart::green);
    logger.log_to("[DEBUG] All serial connections disconnected.");

    return true;
}