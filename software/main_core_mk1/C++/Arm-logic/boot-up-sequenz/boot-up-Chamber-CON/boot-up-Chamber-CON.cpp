#include "boot-up-Chamber-CON.hpp"
#include "../../../ansi_color_chart/ansi_color_chart.hpp"
#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"

boot_up_Chamber_CON buC;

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

// Placeholder: the chamber boot sequence is not implemented yet.
bool boot_up_Chamber_CON::boot_Chamber_CON() {
    print_error("CHAMBER_BOOT_NOT_IMPLEMENTED");
    return false;
}
