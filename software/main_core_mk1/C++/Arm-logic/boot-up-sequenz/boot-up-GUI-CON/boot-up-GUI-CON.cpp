#include "boot-up-GUI-CON.hpp"
#include "../../Arm-logic/Serial-Data-logic/Data-send-back/Data-send-back.hpp"
#include "../../Arm-logic/Serial-Data-logic/read-serial-con1-2/read-serial-con1-2.hpp"
#include "../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../Terminal/Terminal-IN/Terminal-IN.hpp"
#include "../ansi_color_chart/ansi_color_chart.hpp"
#include "../Arm-logic/Serial-Data-logic/Serial-conection/serial-conection.hpp"

using namespace std;

boot_up_GUI buG;

namespace{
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

// Boot up the GUI and Arduino, sends zero values

bool boot_up_GUI::boot_GUI() {
    logger.log_to("[DEBUG] GUI Booting ...");
    terminal_out.terminal_custom_output("Booting GUI, please wait...", ansi_color_chart::white);

    if(serial.check_serial_GUI() == false){
        // only a warning should be printed
        return false;
    }

    if (!data_send.send_data_back_GUI(version_GUI)) {
        print_error("GUI_BOOT_ERR");
        logger.log_to("[ERROR] GUI Boot: FAILED - GUI version could not be sent");
        return false;
    }

    if (!data_send.send_data_back_GUI(version_robot_firmware)) {
        print_error("GUI_BOOT_ERR");
        logger.log_to("[ERROR] GUI Boot: FAILED - Robot firmware version could not be sent");
        return false;
    }

    // dummy data 
    const char* dummy_data[] = {
        "CHAMBER TEMP:0\n",
        "CHAMBER HUM:0\n",
        "CHAMBER PRESS:0\n",
        "CHAMBER CONTROLER TEMP:0\n",
        "AXIS:1,0,0,0,0\n",
        "AXIS:2,0,0,0,0,0\n",
        "AXIS:3,0,0,0\n",
        "AXIS:4,0,0,0,0\n",
        "AXIS:5,0,0,0\n",
        "AXIS:6,0,0,0,0\n"
    };

    for (const char* line : dummy_data) {
        if (!data_send.send_data_back_GUI(line)) {
            print_error("GUI_BOOT_ERR");
            // line enthält schon das \n, die Meldung zeigt also genau die fehlgeschlagene Zeile
            logger.log_to(std::string("[ERROR] GUI Boot: FAILED - Dummy data could not be sent: ") + line);
            return false;
        }
    }

    logger.log_to("[DEBUG] GUI Boot: OK");
    terminal_out.terminal_custom_output("GUI boot finished, waiting 2 sec ", ansi_color_chart::green);
    return true;
}