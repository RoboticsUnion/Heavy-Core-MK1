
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

#include <windows.h>

#pragma comment(lib, "OneCore.lib")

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

using namespace std;


TerminalOUT terminal_out;

DeCode de_code;
UserManager usr_manager;

bool run = true;

int main()
{   
   while (true){
    logger.clear_log();

    if(usr_manager.loaded_user.empty() || usr_manager.loaded_password.empty())
    {
        usr_manager.startup_terminal("Not logged in!");
        terminal_out.terminal_custom_output(
            "Menu options:\n1. Register\n2. Login\n3. Delete user\n4. Serial connection test\n5. Serial connection test with GUI data\n7. Command line",
            ansi_color_chart::white
        );
    }
    else
    {
        usr_manager.startup_terminal(usr_manager.loaded_user);
        terminal_out.terminal_custom_output(
            "Menu options:\n1. Register\n2. Login\n3. Delete user\n4. Serial connection test\n5. Serial connection test with GUI data\n7. Command line",
            ansi_color_chart::white
        );
    }

    terminal_out.terminal_custom_output(
        "Menu option:",
        ansi_color_chart::white
    );

    int num = terminal_in.terminal_read_line_int();

    if (num == 1)
    {
        terminal_out.terminal_custom_output(
            "Username:",
            ansi_color_chart::white
        );
        string user_name = terminal_in.terminal_read_line();

        terminal_out.terminal_custom_output(
            "Password:",
            ansi_color_chart::white
        );
        string user_pas = terminal_in.terminal_read_password();

        if (usr_manager.register_user(user_name, user_pas))
        {
            terminal_out.terminal_custom_output(
                "Registration saved successfully.",
                ansi_color_chart::green
            );
        }
    }
    else if (num == 2)
    {
        terminal_out.terminal_custom_output(
            "Username:",
            ansi_color_chart::white
        );
        string user_name = terminal_in.terminal_read_line();

        terminal_out.terminal_custom_output(
            "Password:",
            ansi_color_chart::white
        );
        string password = terminal_in.terminal_read_password();

        if (usr_manager.login_user(user_name, password))
        {
            terminal_out.terminal_custom_output(
                "Login successful.",
                ansi_color_chart::green
            );
        }
    }
    else if (num == 3)
    {
        terminal_out.terminal_custom_output(
            "Username:",
            ansi_color_chart::white
        );
        string user_name = terminal_in.terminal_read_line();

        terminal_out.terminal_custom_output(
            "Password:",
            ansi_color_chart::white
        );
        string password = terminal_in.terminal_read_password();

        if (usr_manager.delete_user(user_name, password))
        {
            terminal_out.terminal_custom_output(
                "User deleted successfully.",
                ansi_color_chart::green
            );
        }
    }
    else if (num == 4)
    {
        // Verfügbare COM-Ports anzeigen
        vector<string> serial_ports = serial.search_for_serial_ports();

        if (serial_ports.empty())
        {
            print_error("NO_SERIAL_PORTS");
            continue;
        }

        for (const string& port : serial_ports)
        {
            terminal_out.terminal_custom_output(
                port,
                ansi_color_chart::white
            );
        }

        // COM-Port auswählen
        terminal_out.terminal_custom_output(
            "COM:",
            ansi_color_chart::white
        );
        string com = terminal_in.terminal_read_line();

        // Baudrate auswählen
        terminal_out.terminal_custom_output(
            "Baud:",
            ansi_color_chart::white
        );
        int baud = terminal_in.terminal_read_line_int();

        // Verbindung herstellen
        terminal_out.terminal_custom_output(
            "[DEBUG] Connecting to serial port...",
            ansi_color_chart::yellow
        );

        string status = serial.serial_conect_GUI(com, baud);
        logger.log_to(status);

        terminal_out.terminal_custom_output(
            "[DEBUG] Connection function returned.",
            ansi_color_chart::yellow
        );

        // Empfangsschleife
        terminal_out.terminal_custom_output(
            "[DEBUG] Waiting for serial data...",
            ansi_color_chart::yellow
        );

        while (true)
        {
            string data = data_prep.read_serial_GUI_per_line();

            if (!data.empty())
            {
                terminal_out.terminal_custom_output(
                    "[GUI DATA] " + data,
                    ansi_color_chart::white
                );
            }

            // CPU nicht unnötig belasten
            Sleep(1);
        }
    }
    
else if (num == 5)
{
    // ==========================================
    // STEP 1: SEARCH FOR AVAILABLE COM PORTS
    // ==========================================

    vector<string> serial_ports = serial.search_for_serial_ports();

    if (serial_ports.empty())
    {
        print_error("NO_SERIAL_PORTS");

        continue;
    }

    terminal_out.terminal_custom_output(
        "Available serial ports:",
        ansi_color_chart::green
    );

    for (const string& port : serial_ports)
    {
        terminal_out.terminal_custom_output(
            port,
            ansi_color_chart::white
        );
    }


    // ==========================================
    // STEP 2: SELECT COM PORT
    // ==========================================

    terminal_out.terminal_custom_output(
        "COM:",
        ansi_color_chart::white
    );

    string com = terminal_in.terminal_read_line();

    // Remove board information, e.g. " | Arduino"
    size_t separator = com.find(" | ");

    if (separator != string::npos)
    {
        com = com.substr(0, separator);
    }

    // Remove accidental whitespace
    size_t first = com.find_first_not_of(" \t\r\n");

    if (first == string::npos)
    {
        print_error("INVALID_COM_PORT");

        continue;
    }

    com = com.substr(first);

    size_t last = com.find_last_not_of(" \t\r\n");
    com.erase(last + 1);

    if (com.rfind("COM", 0) != 0)
    {
        print_error("INVALID_COM_PORT", "Example: COM3");

        continue;
    }


    // ==========================================
    // STEP 3: SELECT BAUDRATE
    // ==========================================

    terminal_out.terminal_custom_output(
        "Baud:",
        ansi_color_chart::white
    );

    int baud = terminal_in.terminal_read_line_int();

    if (baud <= 0)
    {
        print_error("INVALID_BAUDRATE");

        continue;
    }


    // ==========================================
    // STEP 4: CONNECT TO SERIAL PORT
    // ==========================================

    terminal_out.terminal_custom_output(
        "Connecting to serial port...",
        ansi_color_chart::yellow
    );

    string status = serial.serial_conect_GUI(com, baud);

    logger.log_to(status);

    if (status != "Connection was successful!")
    {
        print_error("SERIAL_CONNECT_FAILED", status);

        continue;
    }

    terminal_out.terminal_custom_output(
        "Serial connection established!",
        ansi_color_chart::green
    );


    // ==========================================
    // STEP 5: RECEIVE CODE BLOCK
    // ==========================================

    terminal_out.terminal_custom_output(
        "Waiting for code block (BEGINN ... END)...",
        ansi_color_chart::yellow
    );

    vector<string> code_block =
        data_prep.read_serial_GUI_code_block();


    // ==========================================
    // STEP 6: DISPLAY RECEIVED CODE BLOCK
    // ==========================================

    if (code_block.empty())
    {
        print_error("EMPTY_CODE_BLOCK");

        serial.disconnect_serial_GUI();

        continue;
    }

    terminal_out.terminal_custom_output(
        "Code block received:",
        ansi_color_chart::green
    );

    for (const string& line : code_block)
    {
        terminal_out.terminal_custom_output(
            line,
            ansi_color_chart::white
        );
    }

    terminal_out.terminal_custom_output(
        "Code block complete.",
        ansi_color_chart::green
    );


    // ==========================================
    // STEP 7: DECODE CODE BLOCK
    // ==========================================

    vector<DeCode::CommandResult> parsed;

    try
    {
        parsed = de_code.DeCode_code_blk(code_block);
    }
    catch (const exception& error)
    {
        logger.log_to(
            string("[ERROR] Decoder exception: ") + error.what()
        );

        print_error("DECODER_EXCEPTION", error.what());

        serial.disconnect_serial_GUI();

        continue;
    }

    terminal_out.terminal_custom_output(
        "Parsed commands: " + to_string(parsed.size()),
        ansi_color_chart::yellow
    );


    // ==========================================
    // STEP 8: PROCESS DECODED COMMANDS
    // ==========================================

    bool move_found = false;

    for (size_t i = 0; i < parsed.size(); i++)
    {
        if (holds_alternative<DeCode::MOVE>(parsed[i]))
        {
            const DeCode::MOVE& move =
                get<DeCode::MOVE>(parsed[i]);

            terminal_out.terminal_custom_output(
                "MOVE command #" + to_string(i + 1),
                ansi_color_chart::green
            );

            terminal_out.terminal_custom_output(
                "X: " + to_string(move.X),
                ansi_color_chart::blue
            );

            move_found = true;
        }
    }

    if (!move_found)
    {
        print_error("NO_MOVE_COMMANDS");
    }


    // ==========================================
    // STEP 9: DISCONNECT SERIAL
    // ==========================================

    serial.disconnect_serial_GUI();

    terminal_out.terminal_custom_output(
        "Serial connection closed.",
        ansi_color_chart::green
    );
} else if (num == 6){
    terminal_out.terminal_custom_output(usr_manager.time(), ansi_color_chart::white);
    if(usr_manager.login_user(usr_manager.loaded_user, usr_manager.loaded_password) == true){
        
        for (const auto& item : usr_manager.loaded_preset) {
            terminal_out.terminal_custom_output(item, ansi_color_chart::green);
        }

        if(prset_loader.change_user_preset("rbu-main", "product", "HC-MK1") == true){
            terminal_out.terminal_custom_output("config changed", ansi_color_chart::green);
            
        } else{
            print_error("CONFIG_CHANGE_FAILED");
        }

        
    }
    terminal_out.terminal_custom_output(usr_manager.time(), ansi_color_chart::green);

}

    else if (num == 7)
    {
        terminal_out.terminal_custom_output("Command line. Type exit to go back.", ansi_color_chart::white);
        while (true)
        {
            terminal_out.terminal_standard_output();
            const string line = terminal_in.terminal_read_line();
            if (line == "exit" || !cin) break;
            terminal_interpret.interpret(line);
        }
    }
    else
    {
        print_error("INVALID_MENU_OPTION");
    }

    continue;
}
}



