#include "Data-send-back.hpp"
#include "../../../ansi_color_chart/ansi_color_chart.hpp"

#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../../Terminal/Terminal-IN/Terminal-IN.hpp"

#include "../Serial-conection/serial-conection.hpp"

#include "../../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"

#include "../../../Terminal/Login-Register-Presetloading/preset-manager/preset-manager.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iterator>
#include <unordered_map>
#include <limits>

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
namespace {
bool send_serial_data(HANDLE handle, const string& contents, const string& invalid_handle_key, const string& write_error_key)
{
    if (handle == INVALID_HANDLE_VALUE || handle == nullptr)
    {
        print_error(invalid_handle_key);
        return false;
    }

    if (contents.size() > (numeric_limits<DWORD>::max)())
    {
        print_error(write_error_key);
        return false;
    }

    DWORD bytes_written = 0;
    const DWORD bytes_to_write = static_cast<DWORD>(contents.size());
    const BOOL success = WriteFile(
        handle,
        contents.data(),
        bytes_to_write,
        &bytes_written,
        nullptr
    );

    if (!success || bytes_written != bytes_to_write)
    {
        print_error(write_error_key);
        return false;
    }

    return true;
}
}

bool data_send_back::send_data_back_GUI(string contents)
{
    return send_serial_data(
        serial.m_hSerialGUI,
        contents,
        "INVALID_GUI_HANDLE",
        "!WRITING_GUI"
    );
}

bool data_send_back::send_data_back_CON1(string contents)
{
    return send_serial_data(
        serial.m_hSerialCON1,
        contents,
        "INVALID_CON1_HANDLE",
        "!WRITING_CON1"
    );
}

bool data_send_back::send_data_back_CON2(string contents)
{
    return send_serial_data(
        serial.m_hSerialCON2,
        contents,
        "INVALID_CON2_HANDLE",
        "!WRITING_CON2"
    );
}