#define NOMINMAX

#include "Terminal-Interpreter.hpp"
#include "../Terminal-OUT/Terminal-OUT.hpp"
#include "../Terminal-IN/Terminal-IN.hpp"
#include "../Login-Register-Presetloading/usr-manager/usr-manager.hpp"
#include "../Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../../Arm-logic/boot-up-sequenz/quick_functions.hpp"
#include "../../Arm-logic/Serial-Data-logic/Serial-conection/serial-conection.hpp"
#include "../../ansi_color_chart/ansi_color_chart.hpp"

// all other project headers
#include "../Run_saved_codes/run_saved_codes.hpp"
#include "../Login-Register-Presetloading/preset-manager/preset-manager.hpp"
#include "../../Arm-logic/boot-up-sequenz/boot-up-Chamber-CON/boot-up-Chamber-CON.hpp"
#include "../../Arm-logic/boot-up-sequenz/boot-up-GUI-CON/boot-up-GUI-CON.hpp"
#include "../../Arm-logic/boot-up-sequenz/boot-up-Main-CON/boot_axis1-6/boot-axis1-6.hpp"
#include "../../Arm-logic/DialogiXMove_dekodierer/DialogiXMove_dekodierer.hpp"
#include "../../Arm-logic/IK-logic/IK-calculations/IK-calculations.hpp"
#include "../../Arm-logic/IK-logic/IK-prep/IK-prep.hpp"
#include "../../Arm-logic/Serial-Data-logic/Data-send-back/Data-send-back.hpp"
#include "../../Arm-logic/Serial-Data-logic/Data-recive-ask/Data-recive-ask.hpp"
#include "../../Arm-logic/Serial-Data-logic/GUI-data-prep/GUI-data-prep.hpp"
#include "../../Arm-logic/Serial-Data-logic/read-serial-con1-2/read-serial-con1-2.hpp"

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
            terminal_out.print_error("SUDO_NOT_LOGGED_IN");
            return false;
        }
        terminal_out.terminal_custom_output("[sudo] password for " + usr_manager.loaded_user + ":", ansi_color_chart::yellow);
        if (terminal_in.terminal_read_password() != usr_manager.loaded_password) {
            terminal_out.print_error("SUDO_WRONG_PASSWORD");
            return false;
        }
        return true;
    }

    void say(const string& text, const string& color = ansi_color_chart::white) {
        terminal_out.terminal_custom_output(text, color);
    }

    void result(bool ok) {
        say(ok ? "Result: OK" : "Result: FAILED", ok ? ansi_color_chart::green : ansi_color_chart::red);
    }

    void usage(const string& text) {
        terminal_out.print_error("UNKNOWN_SHELL_COMMAND", "usage: " + text);
    }

    void show_lines(const vector<string>& lines) {
        if (lines.empty()) say("(empty)", ansi_color_chart::yellow);
        for (const string& line : lines) say(line);
    }

    string join(const vector<string>& args, size_t start = 0) {
        string text;
        for (size_t i = start; i < args.size(); i++) text += (i > start ? " " : "") + args[i];
        return text;
    }

    string upper(string text) {
        for (char& c : text) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        return text;
    }

    // GUI, CON1 or CON2; prints a warning if not connected
    bool port_ready(const string& target);

    string ask_password() {
        say("Password:");
        return terminal_in.terminal_read_password();
    }

    static bool is_open(HANDLE handle, const string& name)
    {
    if (handle != INVALID_HANDLE_VALUE) return true;
    terminal_out.terminal_custom_output(name + " is not connected. Use: sudo serial connect.", ansi_color_chart::yellow);
    if(name == "GUI"){
        terminal_out.print_warning("warning_GUI_ser_disc");
    } else if(name == "CON1"){
        terminal_out.print_warning("warning_CON1_ser_disc");
    } else {
        terminal_out.print_warning("warning_CON2_ser_disc");
    }

    return false;
    }

    bool port_ready(const string& target) {
        if (target == "GUI")  return is_open(serial.m_hSerialGUI, "GUI");
        if (target == "CON1") return is_open(serial.m_hSerialCON1, "CON1");
        return is_open(serial.m_hSerialCON2, "CON2");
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
            terminal_out.print_error("UNKNOWN_SHELL_COMMAND", "usage: sudo serial connect [GUI|CON1|CON2]");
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
                terminal_out.print_error("INVALID_BAUDRATE");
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
            terminal_out.print_error("UNKNOWN_SHELL_COMMAND", "usage: clock");
            return;
        }
        terminal_out.terminal_custom_output(usr_manager.time(), ansi_color_chart::white);
    }

    void cmd_disconnect(const vector<string>& args) {
        string target = args.empty() ? "" : args[0];    // empty = all controllers
        for (char& letter : target) letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));

        if (args.size() > 1 || (target != "" && target != "GUI" && target != "CON1" && target != "CON2")) {
            terminal_out.print_error("UNKNOWN_SHELL_COMMAND", "usage: sudo serial disconnect [GUI|CON1|CON2]");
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

    void cmd_recieve_run_IK(const vector<string>& args) {
        if (!args.empty()) {
            terminal_out.print_error("UNKNOWN_SHELL_COMMAND", "usage: IK run");
            return;
        }
        if (!is_open(serial.m_hSerialGUI, "GUI")) return;
        if (!is_open(serial.m_hSerialCON1, "CON1")) return;

        const vector<string> block = data_prep.read_serial_GUI_code_block();
        ik.load_block(de_code.DeCode_code_blk(block));
        if (ik.run()) {
        terminal_out.terminal_custom_output("IK run finished.", ansi_color_chart::green);
        }
    }

    void echo(const vector<string>& args){
        if (args.empty()) { usage("echo <text>"); return; }
        say(join(args));
    }

    void delete_usr(const vector<string>& args){
        if (args.size() != 1) { usage("sudo user delete <name>"); return; }
        result(usr_manager.delete_user(args[0], ask_password()));
    }

    void register_usr(const vector<string>& args){
        if (args.size() != 1) { usage("user register <name>"); return; }
        result(usr_manager.register_user(args[0], ask_password()));
    }

    void login_usr(const vector<string>& args){
        if (args.size() != 1) { usage("user login <name>"); return; }
        result(usr_manager.login_user(args[0], ask_password()));
    }

    void run_saved_codes(const vector<string>& args){ // saved_code_blk 1 2 3
        const string slot = args.size() == 1 ? args[0] : "";
        if (slot != "1" && slot != "2" && slot != "3") { usage("sudo code slot <1-3>"); return; }
        if (!port_ready("CON1")) return;

        // rscb only loads the block, ik.run() moves the arm
        const bool loaded = slot == "1" ? rscb.run_saved_code_blk1()
                          : slot == "2" ? rscb.run_saved_code_blk2()
                                        : rscb.run_saved_code_blk3();
        if (loaded) result(ik.run());
    }

    void print_preset_cuurent_usr(const vector<string>& args){
        if (args.size() != 1) { usage("preset show <name>"); return; }
        if (usr_manager.loaded_user.empty()) { terminal_out.print_error("NO_USER_LOGGED_IN"); return; }
        const string value = usr_manager.presetLoader.load_user_preset(usr_manager.loaded_user, args[0]);
        say(value.empty() ? "(not found)" : args[0] + " = " + value);
    }

    void change_prest_current_usr(const vector<string>& args){
        if (args.size() < 2) { usage("sudo preset set <name> <value>"); return; }
        if (usr_manager.loaded_user.empty()) { terminal_out.print_error("NO_USER_LOGGED_IN"); return; }
        result(usr_manager.presetLoader.change_user_preset(usr_manager.loaded_user, args[0], join(args, 1)));
        say("Use 'sudo preset load' to apply the new values.", ansi_color_chart::yellow);
    }

    void read_raw_serial(const vector<string>& args){ // reads serial of port choice GUI, CON1, CON2 and gives raw data
        const string target = args.empty() ? "" : upper(args[0]);
        const bool block = args.size() == 2 && upper(args[1]) == "BLOCK";
        if ((target != "GUI" && target != "CON1" && target != "CON2") || (args.size() != 1 && !block)) {
            usage("serial read GUI|CON1|CON2 [block]");
            return;
        }
        if (!port_ready(target)) return;

        // the GUI functions also validate the data
        if (target == "GUI") {
            if (block) show_lines(data_prep.read_serial_GUI_code_block());
            else       say(data_prep.read_serial_GUI_per_line());
        }
        else if (target == "CON1") {
            if (block) show_lines(data_rd_b.read_data_back_blk_CON1());
            else       say(data_rd_b.read_data_back_line_CON1());
        }
        else {
            if (block) show_lines(data_rd_b.read_data_back_blk_CON2());
            else       say(data_rd_b.read_data_back_line_CON2());
        }
    }

    void send_raw_serial(const vector<string>& args){ // same as aboth but with sending
        const string target = args.empty() ? "" : upper(args[0]);
        if (args.size() < 2 || (target != "GUI" && target != "CON1" && target != "CON2")) {
            usage("sudo serial send GUI|CON1|CON2 <text>");
            return;
        }
        if (!port_ready(target)) return;

        const string text = join(args, 1) + "\n";
        if (target == "GUI")       result(data_send.send_data_back_GUI(text));
        else if (target == "CON1") result(data_send.send_data_back_CON1(text));
        else                       result(data_send.send_data_back_CON2(text));
    }

    void read_sensor_data(const vector<string>& args){ //
        // 1-7 motor temperatures (CON1), 8-10 chamber temp / pressure / humidity (CON2)
        const string what = args.size() == 1 ? upper(args[0]) : "";
        int first = 1, last = 10;
        if (what != "ALL") {
            int id = 0;
            for (int i = 1; i <= 10; i++) if (what == to_string(i)) id = i;
            if (id == 0) { usage("sensor <1-10|all>"); return; }
            first = last = id;
        }

        for (int id = first; id <= last; id++) {
            if (!port_ready(id <= 7 ? "CON1" : "CON2")) return;
            if (!data_recive_ask.read_sensor_data(id)) return;

            const DataReciveAsk& d = data_recive_ask;
            const double values[] = { d.motor1_temp_value_a1, d.motor1_temp_value_a2, d.motor2_temp_value_a2,
                                      d.motor1_temp_value_a3, d.motor1_temp_value_a4, d.motor1_temp_value_a5,
                                      d.motor1_temp_value_a6, d.chamber_temp1, d.chamber_pres, d.chamber_humid };
            say("Sensor " + to_string(id) + ": " + to_string(values[id - 1]));
        }
    }

    void boot_up_GUI_CON(const vector<string>& args){
        if (port_ready("GUI")) result(buG.boot_GUI());
    }

    void boot_up_CHAMBER_CON(const vector<string>& args){
        if (port_ready("CON2")) result(buC.boot_Chamber_CON());
    }

    void boot_up_axis1_6(const vector<string>& args){
        if (port_ready("CON1")) result(bua1_6.boot_axis());
    }

    void fast_boot(const vector<string>& args){
        result(qf.fast_boot());
    }

    void dialogixmove_terminal_editor(const vector<string>& args){ // should make an in terminal based light coder where you can wrie and edit our code and send ist directly to con 1 with the ik calculations made an gui data prep check
        vector<string> lines;
        say("DialogiXMove editor. Type code lines. :list  :del (last line)  :clear  :run  :quit", ansi_color_chart::yellow);

        while (true) {
            say(to_string(lines.size() + 1) + ">");
            const string line = terminal_in.terminal_read_line();
            if (!cin || line == ":quit") return;

            if (line == ":list")       show_lines(lines);
            else if (line == ":del")   { if (!lines.empty()) lines.pop_back(); }
            else if (line == ":clear") lines.clear();
            else if (line == ":run") {
                if (lines.empty() || !port_ready("CON1")) continue;
                ik.load_block(de_code.DeCode_code_blk(lines));
                result(ik.run());
            }
            else if (!line.empty() && data_prep.check_incoming_data_validate(line)) lines.push_back(line);
        }
    }

    void conection_status(const vector<string>& args){
        say(string("GUI:  ") + (serial.m_hSerialGUI  != INVALID_HANDLE_VALUE ? "open" : "closed"));
        say(string("CON1: ") + (serial.m_hSerialCON1 != INVALID_HANDLE_VALUE ? "open" : "closed"));
        say(string("CON2: ") + (serial.m_hSerialCON2 != INVALID_HANDLE_VALUE ? "open" : "closed"));
    }

    void manual_homing(const vector<string>& args){ // should home like in the home funktion 0 = all axis 1-6 individual only use if the function is iplemnetd
        int axis = -1;
        for (int i = 0; i <= 6; i++) if (args.size() == 1 && args[0] == to_string(i)) axis = i;
        if (axis < 0) { usage("sudo home <0-6>   (0 = all axes)"); return; }
        if (!port_ready("CON1")) return;

        // homing_axis() returns false until it is implemented
        for (int a = (axis == 0 ? 1 : axis); a <= (axis == 0 ? 6 : axis); a++) {
            if (!bua1_6.homing_axis(a)) {
                say("Homing of axis " + to_string(a) + " failed or is not implemented yet.", ansi_color_chart::red);
                return;
            }
        }
        result(true);
    }

    void validate_code(const vector<string>& args){ // manual validating code
        if (args.empty()) { usage("code check <code line>"); return; }
        result(data_prep.check_incoming_data_validate(join(args)));
    }

    void show_savd_code_blk(const vector<string>& args){ //
        say("Slot 1:", ansi_color_chart::yellow); show_lines(data_prep.code_save_slot_1);
        say("Slot 2:", ansi_color_chart::yellow); show_lines(data_prep.code_save_slot_2);
        say("Slot 3:", ansi_color_chart::yellow); show_lines(data_prep.code_save_slot_3);
    }

    void Load_preset(const vector<string>& args){
        // logging in again reads all preset values into usr_manager.config
        if (usr_manager.loaded_user.empty()) { terminal_out.print_error("NO_USER_LOGGED_IN"); return; }
        const string name = usr_manager.loaded_user, password = usr_manager.loaded_password;
        result(usr_manager.login_user(name, password));
    }

    void run_code_blk(const vector<string>& args){ // should run the code blks
        run_saved_codes(args);
    }

    void cmd_serial_ports(const vector<string>&) { show_lines(serial.search_for_serial_ports()); }
    void cmd_serial_check(const vector<string>&) { show_lines(serial.check_serial_available()); }
    void cmd_serial_clear(const vector<string>&) { if (port_ready("CON1")) data_rd_b.clear_CON1(); }
    void cmd_log_clear(const vector<string>&)    { result(logger.clear_log()); }

    void cmd_code_decode(const vector<string>& args) {
        if (args.empty()) { usage("code decode <code line>"); return; }
        say("Parsed commands: " + to_string(de_code.DeCode_code_line(join(args)).size()));
    }

    void cmd_ik_send(const vector<string>& args) {
        if (args.empty()) { usage("sudo ik send <line>"); return; }
        if (port_ready("CON1")) result(ik_calc::send(join(args)));
    }

    void clear_log(const vector<string>& args){
        logger.clear_log();
    }

    void log_to(const vector<string>& args){
        if (args.empty()) { usage("log_to <line>"); return; }
        logger.log_to(args[0]);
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

    void cmd_help(const vector<string>&);    // defined below the list

    const vector<Command> COMMANDS = {
        { "serial connect", true, cmd_serial_connect },
        { "serial disconnect", true, cmd_disconnect },
        { "serial status", false, conection_status },
        { "serial ports", false, cmd_serial_ports },
        { "serial check", false, cmd_serial_check },
        { "serial read", false, read_raw_serial },
        { "serial send", true, send_raw_serial },
        { "serial clear", false, cmd_serial_clear },
        { "sensor", false, read_sensor_data },
        { "boot fast", true, fast_boot },
        { "boot gui", true, boot_up_GUI_CON },
        { "boot chamber", true, boot_up_CHAMBER_CON },
        { "boot axis", true, boot_up_axis1_6 },
        { "home", true, manual_homing },
        { "IK run", true, cmd_recieve_run_IK },
        { "ik send", true, cmd_ik_send },
        { "editor", true, dialogixmove_terminal_editor },
        { "code check", false, validate_code },
        { "code decode", false, cmd_code_decode },
        { "code slots", false, show_savd_code_blk },
        { "code slot", true, run_saved_codes },
        { "code run", true, run_code_blk },
        { "user register", false, register_usr },
        { "user login", false, login_usr },
        { "user delete", true, delete_usr },
        { "preset show", false, print_preset_cuurent_usr },
        { "preset set", true, change_prest_current_usr },
        { "preset load", true, Load_preset },
        { "log clear", true, cmd_log_clear },
        { "clock", false, cmd_clock },
        { "echo", false, echo },
        { "help", false, cmd_help },
        { "log", false, log_to},
        { "clear_log", true, clear_log}
    };

    void cmd_help(const vector<string>&) {
        for (const Command& command : COMMANDS)
            say((command.needs_sudo ? "sudo " : "     ") + command.name);
    }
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
                terminal_out.print_error("SUDO_REQUIRED");
                return;
            }
            if (!check_sudo()) return;
        }

        // Cut off the command name, the rest are the arguments.
        try {
            command.run(vector<string>(words.begin() + name.size(), words.end()));
        }
        catch (const exception& error) {
            logger.log_to(string("[ERROR] Command line: ") + error.what());
            say(string("Error: ") + error.what(), ansi_color_chart::red);
        }
        return;
    }

    terminal_out.print_error("UNKNOWN_SHELL_COMMAND", input);
}