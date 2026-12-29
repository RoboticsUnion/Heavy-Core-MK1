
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

using namespace std;


TerminalOUT terminal_out;

run_saved_code_blk rscb;

DeCode de_code;
UserManager usr_manager;
IK_prep ik;

bool run = true;

// ============================================================
// ALL FUNCTIONS MENU (menu option 6)
// ============================================================
static void say(const string& text, const string& color = ansi_color_chart::white)
{
    terminal_out.terminal_custom_output(text, color);
}

static string ask(const string& question)
{
    say(question);
    return terminal_in.terminal_read_line();
}

static void result(bool ok)
{
    say(ok ? "Result: OK" : "Result: FAILED", ok ? ansi_color_chart::green : ansi_color_chart::red);
}

static void show_lines(const vector<string>& lines)
{
    if (lines.empty()) say("(empty)", ansi_color_chart::yellow);
    for (const string& line : lines) say(line);
}

// Reading from a closed port would only fail, so check first.
static bool is_open(HANDLE handle, const string& name)
{
    if (handle != INVALID_HANDLE_VALUE) return true;
    say(name + " is not connected. Use option 1 first.", ansi_color_chart::yellow);
    return false;
}

static void all_functions_menu()
{
    while (true)
    {
        say("\nAll functions:\n"
            " --- Connection ---\n"
            " 1. Connect all (GUI, CON1, CON2)\n"
            " 2. Disconnect all\n"
            " 3. Connection status\n"
            " --- Boot ---\n"
            "10. Fast boot\n"
            "11. Boot GUI\n"
            "12. Boot chamber controller\n"
            "13. Boot axis 1-6\n"
            "14. Homing one axis\n"
            " --- Serial data ---\n"
            "20. Send to GUI\n"
            "21. Send to CON1\n"
            "22. Send to CON2\n"
            "23. Read line from CON1\n"
            "24. Read line from CON2\n"
            "25. Read block from CON1\n"
            "26. Read block from CON2\n"
            "27. Read line from GUI\n"
            " --- Code ---\n"
            "30. Validate code line\n"
            "31. Decode code line\n"
            "32. IK test run (receive code block from GUI)\n"
            "33. Show saved code blocks\n"
            " --- User ---\n"
            "40. Load preset\n"
            "41. Change preset\n"
            "42. Show time\n"
            "43. Run code blk 1\n"
            "44. Run code blk 2\n"
            "45. Run code blk 3\n"
            
            " 0. Back");

        say("Function:");
        const int choice = terminal_in.terminal_read_line_int();
        if (choice == 0 || !cin) return;

        try
        {
            switch (choice)
            {
            case 1: result(qf.fast_conection()); break;
            case 2: result(qf.fast_disconection()); break;
            case 3:
                say(string("GUI:  ") + (serial.m_hSerialGUI != INVALID_HANDLE_VALUE ? "open" : "closed"));
                say(string("CON1: ") + (serial.m_hSerialCON1 != INVALID_HANDLE_VALUE ? "open" : "closed"));
                say(string("CON2: ") + (serial.m_hSerialCON2 != INVALID_HANDLE_VALUE ? "open" : "closed"));
                break;

            case 10: result(qf.fast_boot()); break;
            case 11: result(buG.boot_GUI()); break;
            case 12: result(buC.boot_Chamber_CON()); break;
            case 13:
                if (is_open(serial.m_hSerialCON1, "CON1")) result(bua1_6.boot_axis());
                break;
            case 14:
            {
                say("Axis (1-6):");
                const int axis = terminal_in.terminal_read_line_int();
                if (axis < 1 || axis > 6) say("Invalid axis.", ansi_color_chart::red);
                else result(bua1_6.homing_axis(axis));
                break;
            }

            case 20: result(data_send.send_data_back_GUI(ask("Text:") + "\n")); break;
            case 21: result(data_send.send_data_back_CON1(ask("Text:") + "\n")); break;
            case 22: result(data_send.send_data_back_CON2(ask("Text:") + "\n")); break;
            case 23:
                if (is_open(serial.m_hSerialCON1, "CON1")) say(data_rd_b.read_data_back_line_CON1());
                break;
            case 24:
                if (is_open(serial.m_hSerialCON2, "CON2")) say(data_rd_b.read_data_back_line_CON2());
                break;
            case 25:
                if (is_open(serial.m_hSerialCON1, "CON1")) show_lines(data_rd_b.read_data_back_blk_CON1());
                break;
            case 26:
                if (is_open(serial.m_hSerialCON2, "CON2")) show_lines(data_rd_b.read_data_back_blk_CON2());
                break;
            case 27:
                if (is_open(serial.m_hSerialGUI, "GUI")) say(data_prep.read_serial_GUI_per_line());
                break;

            case 30: result(data_prep.check_incoming_data_validate(ask("Code line:"))); break;
            case 31:
            {
                const auto parsed = de_code.DeCode_code_line(ask("Code line:"));
                say("Parsed commands: " + to_string(parsed.size()), ansi_color_chart::yellow);
                break;
            }
            case 32:
            {
                if (!is_open(serial.m_hSerialGUI, "GUI")) break;

                const vector<string> block = data_prep.read_serial_GUI_code_block();
                
                ik.load_block(de_code.DeCode_code_blk(block));

                if (!is_open(serial.m_hSerialCON1, "CON1")) break;
                if (ik.run()) say("IK run finished.", ansi_color_chart::green);
                break;
            }
            case 33:
                say("Slot 1:", ansi_color_chart::yellow); show_lines(data_prep.code_save_slot_1);
                say("Slot 2:", ansi_color_chart::yellow); show_lines(data_prep.code_save_slot_2);
                say("Slot 3:", ansi_color_chart::yellow); show_lines(data_prep.code_save_slot_3);
                break;

            case 40:
            case 41:
            {
                if (usr_manager.loaded_user.empty())
                {
                    say("Please login first.", ansi_color_chart::yellow);
                    break;
                }
                const string name = ask("Preset name:");
                if (choice == 40)
                    say(usr_manager.presetLoader.load_user_preset(usr_manager.loaded_user, name));
                else
                    result(usr_manager.presetLoader.change_user_preset(usr_manager.loaded_user, name, ask("New value:")));
                break;
            }
            case 42: say(usr_manager.time()); break;
            case 43: rscb.run_saved_code_blk1(); break;
            case 44: rscb.run_saved_code_blk2(); break;
            case 45: rscb.run_saved_code_blk3(); break;

            default: terminal_out.print_error("INVALID_MENU_OPTION"); break;
            }
        }
        catch (const exception& error)
        {
            // e.g. a baud rate or value that is not a number
            logger.log_to(string("[ERROR] Function menu: ") + error.what());
            say(string("Error: ") + error.what(), ansi_color_chart::red);
        }
    }
}

int main()
{   
   while (true){
    logger.clear_log();

    if(usr_manager.loaded_user.empty() || usr_manager.loaded_password.empty())
    {
        usr_manager.startup_terminal("Not logged in!");
        terminal_out.terminal_custom_output(
            "Menu options:\n1. Register\n2. Login\n3. Delete user\n4. Serial connection test\n5. Serial connection test with GUI data\n6. All functions\n7. Command line",
            ansi_color_chart::white
        );
    }
    else
    {
        usr_manager.startup_terminal(usr_manager.loaded_user);
        terminal_out.terminal_custom_output(
            "Menu options:\n1. Register\n2. Login\n3. Delete user\n4. Serial connection test\n5. Serial connection test with GUI data\n6. All functions\n7. Command line",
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
            terminal_out.print_error("NO_SERIAL_PORTS");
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
        terminal_out.print_error("NO_SERIAL_PORTS");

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
        terminal_out.print_error("INVALID_COM_PORT");

        continue;
    }

    com = com.substr(first);

    size_t last = com.find_last_not_of(" \t\r\n");
    com.erase(last + 1);

    if (com.rfind("COM", 0) != 0)
    {
        terminal_out.print_error("INVALID_COM_PORT", "Example: COM3");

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
        terminal_out.print_error("INVALID_BAUDRATE");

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
        terminal_out.print_error("SERIAL_CONNECT_FAILED", status);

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
        terminal_out.print_error("EMPTY_CODE_BLOCK");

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

        terminal_out.print_error("DECODER_EXCEPTION", error.what());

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
        terminal_out.print_error("NO_MOVE_COMMANDS");
    }


    // ==========================================
    // STEP 9: DISCONNECT SERIAL
    // ==========================================

    serial.disconnect_serial_GUI();

    terminal_out.terminal_custom_output(
        "Serial connection closed.",
        ansi_color_chart::green
    );
} 

    else if (num == 6)
    {
        all_functions_menu();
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
        terminal_out.print_error("INVALID_MENU_OPTION");
    }

    continue;
}
}



