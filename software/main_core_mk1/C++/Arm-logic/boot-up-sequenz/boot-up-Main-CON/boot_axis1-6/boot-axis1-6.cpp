/*
 * Boot-Up Sequenz für Achse 1-6
 * ===================================================================================================
 * Schritt       | Master -> Achse (Request)                | Achse -> Master (Response)
 * --------------|------------------------------------------|-----------------------------------------
 * 1. Discovery  | Fragt: "Achse X, bist du da?" (PING)     | ID und Status (PONG_OK / Fehlercode)
 * 2. Diagnose   | "Welche Sensorik ist bereit?" (CHECK_HW) | Prüft HW, sendet Bitmaske (ENC_OK, ...)
 * 3. Provision. | Sendet Toleranzen, Limits (CONFIG_DATA)  | Speichert im RAM, CONFIG_ACK, Treiber an
 * 4. Homing     | Startsignal: "Jetzt homen!" (START_HOME) | Fährt Homing, meldet HOMED_OK / HOME_ERR
 * 5. Nächste Achse
 */

#include "boot-axis1-6.hpp"
#include "../../Arm-logic/Serial-Data-logic/Data-send-back/Data-send-back.hpp"
#include "../../Arm-logic/Serial-Data-logic/read-serial-con1-2/read-serial-con1-2.hpp"
#include "../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../Terminal/Terminal-IN/Terminal-IN.hpp"
#include "../ansi_color_chart/ansi_color_chart.hpp"

DataReceiveAsk data_receive_ask;

using namespace std;

namespace{
    void print_error(const std::string& key) {
        terminal_out.terminal_custom_output(
            terminal_out.terminal_error_output(key),
            ansi_color_chart::red
        );
        logger.log_to("[INFO] error output");
    }
}

bool DataReceiveAsk::boot_axis() {
    // Discovery Phase
    // Send PING command to the axis and wait for response
    if(data_send.send_data_back_CON1("CCS") == false){   // Check Controler Status
        print_error("CCS_CHECK_FAILED");
        return false;
    } 
    string response = data_rd_b.read_data_back_line_CON1(); // get response

    if(response == "CCS_FAILED"){
        print_error("CCS_CHECK_FAILED");
        logger.log_to("[ERROR] Controler Status: FAILED");
        return false;
    }else if(response == "CCS_OK"){
        terminal_out.terminal_custom_output("Controler Status: OK" + response, ansi_color_chart::green);
        logger.log_to("Controler Status: OK");
    }else{
        print_error("CCS_CHECK_FAILED_UNKNOWN");
        logger.log_to("[ERROR] Controler Status: UNKNOWN RESPONSE");
        return false;
    }

    // axis discovery and configuration phase
    if(data_send.send_data_back_CON1("HW_CHECK") == false){   // Check Hardware Status
        print_error("HW_CHECK_FAILED");
        return false;
    }

    vector<string> hw_data = data_rd_b.read_data_back_blk_CON1();

    // clean up previous hardware info
    hw_info_axis1.clear();
    hw_info_axis2.clear();
    hw_info_axis3.clear();
    hw_info_axis4.clear();
    hw_info_axis5.clear();
    hw_info_axis6.clear();

    switch(hw_data.size()){
        case 0:
            print_error("HW_CHECK_FAILED_NO_RESPONSE");
            logger.log_to("[ERROR] Hardware Check: NO RESPONSE");
            return false;
            break;
        case 1:
            print_error("HW_CHECK_FAILED_NO_RESPONSE");
            logger.log_to("[ERROR] Hardware Check: NO RESPONSE");
            return false;
            break;
        case 2:
            print_error("HW_CHECK_FAILED_NO_RESPONSE");
            logger.log_to("[ERROR] Hardware Check: NO RESPONSE");
            return false;
            break;
        case 3:
            terminal_out.terminal_custom_output("3 Axis were discoverd by the main controler", ansi_color_chart::green);
            // Process the hardware data for 3 axes
            hw_info_axis1 = hw_data[0];
            hw_info_axis2 = hw_data[1];
            hw_info_axis3 = hw_data[2];
            discovered_axis = 3;
            break;
        case 4:
            terminal_out.terminal_custom_output("4 Axis were discoverd by the main controler", ansi_color_chart::green);
            // Process the hardware data for 4 axes
            hw_info_axis1 = hw_data[0];
            hw_info_axis2 = hw_data[1];
            hw_info_axis3 = hw_data[2];
            hw_info_axis4 = hw_data[3];
            discovered_axis = 4;
            break;
        case 5:
            terminal_out.terminal_custom_output("5 Axis were discoverd by the main controler", ansi_color_chart::green);
            // Process the hardware data for 5 axes
            hw_info_axis1 = hw_data[0];
            hw_info_axis2 = hw_data[1];
            hw_info_axis3 = hw_data[2];
            hw_info_axis4 = hw_data[3];
            hw_info_axis5 = hw_data[4];
            discovered_axis = 5;
            break;
        case 6:
            terminal_out.terminal_custom_output("6 Axis were discoverd by the main controler", ansi_color_chart::green);
            // Process the hardware data for 6 axes
            hw_info_axis1 = hw_data[0]; // Build = "Axis1:CON:OK,Temp:OK,Load:OK,stepper:OK,encoder:OK,ISC:OK" // ISC - Internals Signal Check
            hw_info_axis2 = hw_data[1];// Build = "Axis1:CON:OK,Temp:NC,Load:OK,stepper:ERR,encoder:OK,ISC:OK" // ISC - Internals Signal Check // NC - Not Connected // ERR - Error // OK - Okay // ERR - Error // OK - Okay    
            hw_info_axis3 = hw_data[2];
            hw_info_axis4 = hw_data[3];
            hw_info_axis5 = hw_data[4];
            hw_info_axis6 = hw_data[5];
            discovered_axis = 6;
            break;
        default:
            print_error("HW_CHECK_FAILED_TOO_MANY_AXES");
            logger.log_to("[ERROR] Hardware Check: TOO MANY AXES");
            return false;
            break;

        
        
    }


}