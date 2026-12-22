#include "Terminal-Interpreter.hpp"
#include "../Terminal-OUT/Terminal-OUT.hpp"
#include "../Terminal-IN/Terminal-IN.hpp"
#include "../Login-Register-Presetloading/usr-manager/usr-manager.hpp"
#include "../Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../../Arm-logic/boot-up-sequenz/quick_functions.hpp"
#include "../../Arm-logic/Serial-Data-logic/Serial-conection/serial-conection.hpp"
#include "../../ansi_color_chart/ansi_color_chart.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <vector>

using namespace std;

extern UserManager usr_manager;    // created in main.cpp
TerminalInterpreter terminal_interpret;

// ============================================================
// PART 1: HELPERS (the same for every command)
// ============================================================
namespace {
    void print_error(const string& key, const string& detail = "") {
        const string extra = detail.empty() ? "" : " (" + detail + ")";
        terminal_out.terminal_custom_output(terminal_out.terminal_error_output(key) + extra, ansi_color_chart::red);
        logger.log_to("[ERROR] " + key + extra);
    }

    // "sudo serial connect" -> {"sudo", "serial", "connect"}
    vector<string> split_words(const string& input) {
        istringstream stream(input);
        vector<string> words;
        string word;
        while (stream >> word) words.push_back(word);
        return words;
    }

    // Asks for the password EVERY time.
    bool check_sudo() {
        if (usr_manager.loaded_user.empty()) {
            print_error("SUDO_NOT_LOGGED_IN");
            return false;
        }
        terminal_out.terminal_custom_output("[sudo] password for " + usr_manager.loaded_user + ":", ansi_color_chart::yellow);
        if (terminal_in.terminal_read_password() != usr_manager.loaded_password) {
            print_error("SUDO_WRONG_PASSWORD");
            return false;
        }
        return true;
    }
}

// ============================================================
// PART 2: COMMANDS (one function per command)
// args = everything that was typed AFTER the command name
// ============================================================
namespace {
    // sudo serial connect [GUI|CON1|CON2]
    void cmd_serial_connect(const vector<string>& args) {
        string target = args.empty() ? "" : args[0];    // empty = all controllers
        for (char& letter : target) letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));

        if (args.size() > 1 || (target != "" && target != "GUI" && target != "CON1" && target != "CON2")) {
            print_error("UNKNOWN_SHELL_COMMAND", "usage: sudo serial connect [GUI|CON1|CON2]");
            return;
        }

        // An open port cannot be opened twice, so close it first.
        if (target == "" || target == "GUI")  serial.disconnect_serial_GUI();
        if (target == "" || target == "CON1") serial.disconnect_serial_CON1();
        if (target == "" || target == "CON2") serial.disconnect_serial_CON2();

        // All controllers
        if (target == "") {
            try {
                if (!qf.fast_conection()) return;
            }
            catch (const exception&) {
                print_error("INVALID_BAUDRATE");
                return;
            }
        }
        // One controller
        else {
            terminal_out.terminal_custom_output("Enter " + target + " COM port:", ansi_color_chart::white);
            const string port = terminal_in.terminal_read_line();
            terminal_out.terminal_custom_output("Enter " + target + " baud rate:", ansi_color_chart::white);
            const int baud = terminal_in.terminal_read_line_int();

            string status;
            if (target == "GUI")       status = serial.serial_conect_GUI(port, baud);
            else if (target == "CON1") status = serial.serial_conect_CON1(port, baud);
            else                       status = serial.serial_conect_CON2(port, baud);

            // The connect function prints its own error message.
            if (status != "Connection was successful!") return;
        }

        terminal_out.terminal_custom_output("Serial connection ready.", ansi_color_chart::green);
    }

    void cmd_clock(const vector<string>& args) { // there are no args ?
        if (!args.empty()) {
            print_error("UNKNOWN_SHELL_COMMAND", "usage: clock");
            return;
        }
        terminal_out.terminal_custom_output(usr_manager.time(), ansi_color_chart::white);
    }

    void cmd_disconnect(const vector<string>& args) {
        string target = args.empty() ? "" : args[0];    // empty = all controllers
        for (char& letter : target) letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));

        if (args.size() > 1 || (target != "" && target != "GUI" && target != "CON1" && target != "CON2")) {
            print_error("UNKNOWN_SHELL_COMMAND", "usage: sudo serial connect [GUI|CON1|CON2]");
            return;
        }

        // All controllers
        if (target == "") {
            
            serial.disconnect_serial_GUI();
            serial.disconnect_serial_CON1();
            serial.disconnect_serial_CON2();
        }
        // One controller
        else {
            if(target == "GUI"){
                serial.disconnect_serial_GUI();
            }
            else if(target == "CON1"){
                serial.disconnect_serial_CON1();
            }
            else{
                serial.disconnect_serial_CON2(); 
            }
        }

        terminal_out.terminal_custom_output("Serial disconection finished.", ansi_color_chart::green);
    }
}

// ============================================================
// PART 3: COMMAND LIST (add one line for every new command)
// ============================================================
namespace {
    struct Command {
        string name;                              // what the user types
        bool needs_sudo;                          // ask for the password?
        void (*run)(const vector<string>& args);  // function from part 2
    };

    const vector<Command> COMMANDS = {
        { "serial connect", true, cmd_serial_connect },
        { "clock", false, cmd_clock },
    };
}

// ============================================================
// PART 4: INTERPRETER (never has to be changed)
// ============================================================
void TerminalInterpreter::output(string text) {
    terminal_out.terminal_custom_output(text, ansi_color_chart::white);
}

void TerminalInterpreter::interpret(string input) {
    vector<string> words = split_words(input);
    if (words.empty()) return;

    // Was "sudo" typed? Remember it and remove the word.
    const bool sudo = words[0] == "sudo";
    if (sudo) words.erase(words.begin());

    // Look for the command in the list.
    for (const Command& command : COMMANDS) {
        const vector<string> name = split_words(command.name);

        // Do the first words match the command name?
        if (words.size() < name.size() || !equal(name.begin(), name.end(), words.begin())) continue;

        if (command.needs_sudo) {
            if (!sudo) {
                print_error("SUDO_REQUIRED");
                return;
            }
            if (!check_sudo()) return;
        }

        // Cut off the command name, the rest are the arguments.
        command.run(vector<string>(words.begin() + name.size(), words.end()));
        return;
    }

    print_error("UNKNOWN_SHELL_COMMAND", input);
}