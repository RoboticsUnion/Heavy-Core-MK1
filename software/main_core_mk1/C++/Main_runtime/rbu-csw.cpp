#include <vector>
#include <string>
#include <iostream>

#include "../Arm-logic/Serial-Data-logic/Serial-conection/serial-conection.hpp"
#include "../Arm-logic/Serial-Data-logic/GUI-data-prep/GUI-data-prep.hpp"
#include "../ansi_color_chart/ansi_color_chart.hpp"
#include "../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../Terminal/Terminal-IN/Terminal-IN.hpp"
#include "../Terminal/Login-Register-Presetloading/usr-manager/usr-manager.hpp"
#include "../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../Arm-logic/DialogiXMove_dekodierer/DialogiXMove_dekodierer.hpp"
#include "../Arm-logic/Serial-Data-logic/Data-send-back/Data-send-back.hpp"
#include "../Arm-logic/Serial-Data-logic/read-serial-con1-2/read-serial-con1-2.hpp"
#include "../Terminal/Login-Register-Presetloading/preset-manager/preset-manager.hpp"

#include "../Terminal/Terminal-Interpreter/Terminal-Interpreter.hpp"

#include "../Arm-logic/boot-up-sequenz/quick_functions.hpp"
#include "../Arm-logic/boot-up-sequenz/boot-up-Chamber-CON/boot-up-Chamber-CON.hpp"
#include "../Arm-logic/boot-up-sequenz/boot-up-GUI-CON/boot-up-GUI-CON.hpp"
#include "../Arm-logic/boot-up-sequenz/boot-up-Main-CON/boot_axis1-6/boot-axis1-6.hpp"
#include "../Arm-logic/IK-logic/IK-prep/IK-prep.hpp"
#include "../Terminal/Run_saved_codes/run_saved_codes.hpp"

#include <windows.h>

#pragma comment(lib, "OneCore.lib")

// global objects
TerminalOUT terminal_out;
run_saved_code_blk rscb;
DeCode de_code;
UserManager usr_manager;
IK_prep ik;

int main()
{
    logger.clear_log();
    usr_manager.startup_terminal("Not logged in!");
    terminal_out.terminal_custom_output("Type help for all commands, exit to quit.", ansi_color_chart::white);

    std::string line;
    while (true)
    {   
        
        terminal_out.terminal_standard_output();
        line = terminal_in.terminal_read_line();
        if (!std::cin || line == "exit") break;
        terminal_interpret.interpret(line);
    }
}