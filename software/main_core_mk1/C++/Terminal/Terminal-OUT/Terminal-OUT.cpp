#include "Terminal-OUT.hpp"

#include "../../ansi_color_chart/ansi_color_chart.hpp"
#include "../Login-Register-Presetloading/logging-system/logging-system.hpp"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
    vector<string> read_error_file(const string& path) {
        ifstream in(path);
        vector<string> messages;
        if (!in.is_open()) {
            return messages;
        }

        string line;
        while (getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (!line.empty()) {
                messages.push_back(line);
            }
        }
        return messages;
    }

    vector<string> load_default_errors() {
        // The executable may be started from the project root or Main_runtime.
        const vector<string> candidates = {
            "Terminal/Terminal-OUT/error_list.txt",
            "../Terminal/Terminal-OUT/error_list.txt"
        };
        for (const auto& path : candidates) {
            vector<string> messages = read_error_file(path);
            if (!messages.empty()) {
                return messages;
            }
        }
        return {};
    }

    vector<string> load_default_warnings() {
        const vector<string> candidates = {
            "Terminal/Terminal-OUT/warning_list.txt",
            "../Terminal/Terminal-OUT/warning_list.txt"
        };
        for (const auto& path : candidates) {
            vector<string> messages = read_error_file(path);
            if (!messages.empty()) {
                return messages;
            }
        }
        return {};
    }
}

vector<string> TerminalOUT::errors = load_default_errors();
vector<string> TerminalOUT::warnings = load_default_warnings();

void TerminalOUT::terminal_standard_output() {
    cout << standard_output;
}

void TerminalOUT::terminal_custom_output(string content, string color) {
    cout << color << content << "\n" << ansi_color_chart::reset;
}

vector<string> TerminalOUT::load_error_message(const string config_file_name) {
    vector<string> messages = read_error_file(config_file_name);

    // Use known project-relative fallbacks when the supplied relative path
    // does not match the current working directory.
    if (messages.empty()) {
        const vector<string> candidates = {
            "Terminal/Terminal-OUT/error_list.txt",
            "../Terminal/Terminal-OUT/error_list.txt"
        };
        for (const auto& path : candidates) {
            messages = read_error_file(path);
            if (!messages.empty()) {
                break;
            }
        }
    }

    if (messages.empty()) {
        cerr << "Error: Could not load error definitions. Tried: "
             << config_file_name
             << ", Terminal/Terminal-OUT/error_list.txt, and "
             << "../Terminal/Terminal-OUT/error_list.txt.\n";
        wait_for_enter();
        return errors;
    }

    errors = messages;
    return errors;
}

string TerminalOUT::terminal_error_output(string error_reason) {
    for (const auto& error : errors) {
        const size_t delimiter = error.find(" -");
        const string key = (delimiter != string::npos)
            ? error.substr(0, delimiter)
            : error;

        if (key == error_reason) {
            return error;
        }
    }

    return ansi_color_chart::red + "Error not found: '" + error_reason +
           "'. Check Terminal/Terminal-OUT/error_list.txt." +
           ansi_color_chart::reset;
}

vector<string> TerminalOUT::load_warning_message(const string config_file_name) {
    vector<string> messages = read_error_file(config_file_name);

    if (messages.empty()) {
        messages = load_default_warnings();
    }

    if (messages.empty()) {
        cerr << "Error: Could not load warning definitions. Tried: "
             << config_file_name
             << ", Terminal/Terminal-OUT/warning_list.txt, and "
             << "../Terminal/Terminal-OUT/warning_list.txt.\n";
        wait_for_enter();
        return warnings;
    }

    warnings = messages;
    return warnings;
}

string TerminalOUT::terminal_warning_output(string warning_reason) {
    for (const auto& warning : warnings) {
        const size_t delimiter = warning.find(" -");
        const string key = (delimiter != string::npos)
            ? warning.substr(0, delimiter)
            : warning;

        if (key == warning_reason) {
            return warning;
        }
    }

    return ansi_color_chart::yellow + "Warning not found: '" + warning_reason +
           "'. Check Terminal/Terminal-OUT/warning_list.txt." +
           ansi_color_chart::reset;
}

void TerminalOUT::print_error(const string& key, const string& detail, bool write_log) {
    const string extra = detail.empty() ? "" : " (" + detail + ")";
    terminal_custom_output(terminal_error_output(key) + extra, ansi_color_chart::red);
    if (write_log) {
        logger.log_to("[ERROR] " + key + extra);
    }
    wait_for_enter();
}

void TerminalOUT::print_warning(const string& key, const string& detail, bool write_log) {
    const string extra = detail.empty() ? "" : " (" + detail + ")";
    terminal_custom_output(terminal_warning_output(key) + extra, ansi_color_chart::yellow);
    if (write_log) {
        logger.log_to("[WARNING] " + key + extra);
    }
    wait_for_enter();
}

void TerminalOUT::wait_for_enter() {
    cout << "Press Enter to continue..." << flush;
    string ignored;
    getline(cin, ignored);
}
