#include "../../../ansi_color_chart/ansi_color_chart.hpp"
#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"

#include "logging-system.hpp"
Logging logger;
#include "../usr-manager/usr-manager.hpp"

#include <fstream>
#include <string>

using namespace std;


string Logging::log_to(string contents)
{
    UserManager usr_manager;

    ofstream output_file(log_txt_path, ios::app);

    if (!output_file.is_open()) {
        terminal_out.print_error("!log_open", "", false);
        return "ERROR: Could not open log file.";
    }

    string time_stamp = usr_manager.time();

    string log_final = "[" + time_stamp + "] " + contents;

    output_file << log_final << '\n';

    if (!output_file.good()) {
        terminal_out.print_error("!write_log", "", false);
        return "ERROR: Could not write to log file.";
    }

    return "OK";
}

bool Logging::clear_log() {
    std::ofstream file(log_txt_path, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        terminal_out.print_error("!log_open_del", "", false);
        return false;
    }
    file.close();
    return true;
}
