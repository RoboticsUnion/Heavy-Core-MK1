#include "Data-recive-ask.hpp"

#include "../../../ansi_color_chart/ansi_color_chart.hpp"

#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../../Terminal/Terminal-IN/Terminal-IN.hpp"

#include "../../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"

#include "../../../Terminal/Login-Register-Presetloading/preset-manager/preset-manager.hpp"

#include "../read-serial-con1-2/read-serial-con1-2.hpp"
#include "../Data-send-back/Data-send-back.hpp"

DataReciveAsk data_recive_ask;

data_send_back data_send;

using namespace std;

#include <cmath>
#include <regex>
#include <string>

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

bool DataReciveAsk::read_sensor_data(int sensor_id) {
    if (sensor_id < 1) {
        print_error("DataReciveAsk_Invalid_sensor_ID");
        logger.log_to("[ERROR] DataReciveAsk: Invalid sensor ID.");
        return false;
    }

    const std::string request = "data_get " + std::to_string(sensor_id);

    if (sensor_id <= 7) {
        if (!data_send.send_data_back_CON1(request)) {
            print_error("DataReciveAsk_Failed_to_send_request_to_sensor");
            logger.log_to("[ERROR] DataReciveAsk: Failed to send request to sensor " + std::to_string(sensor_id));
            return false;
        }
        terminal_out.terminal_custom_output("Requesting data from sensor " + std::to_string(sensor_id) + " via CON1.", ansi_color_chart::white);
        logger.log_to("Requesting data from sensor " + std::to_string(sensor_id) + " via CON1.");

    } else {
        if (!data_send.send_data_back_CON2(request)) {
            print_error("DataReciveAsk_Failed_to_send_request_to_sensor");
            logger.log_to("[ERROR] DataReciveAsk: Failed to send request to sensor " + std::to_string(sensor_id));
            return false;
        }
        terminal_out.terminal_custom_output("Requesting data from sensor " + std::to_string(sensor_id) + " via CON2.", ansi_color_chart::white);
        logger.log_to("Requesting data from sensor " + std::to_string(sensor_id) + " via CON2.");
    }

    // Accepts lines such as: send_data 3 21.5 or send_data "3" "21.5".
    static const std::regex response_pattern(
    R"rx(^\s*send_data\s+"?(\d+)"?\s+"?([+-]?(?:\d+(?:\.\d*)?|\.\d+))"?\s*$)rx"
    );

    while (true) {
        std::string line;

        if (sensor_id <= 7) {
            line = data_rd_b.read_data_back_line_CON1();
        } else {
            line = data_rd_b.read_data_back_line_CON2();
        }

        // An empty line indicates a read error or a failed read.
        if (line.empty()) {
            print_error("DataReciveAsk_Failed_to_read_data_from_sensor");
            logger.log_to("[ERROR] DataReciveAsk: Failed to read data from sensor " + std::to_string(sensor_id));
            return false;
        }

        std::smatch match;

        // Ignore lines that do not match the expected response format.
        if (!std::regex_match(line, match, response_pattern)) {
            print_error("DataReciveAsk_Invalid_response_format_from_sensor");
            logger.log_to("[ERROR] DataReciveAsk: Invalid response format from sensor " + std::to_string(sensor_id));
            continue;
        }

        try {
            const int received_id = std::stoi(match[1].str());

            // Ignore valid responses belonging to a different sensor.
            if (received_id != sensor_id) {
                print_error("DataReciveAsk_Unexpected_sensor_ID_in_response");
                logger.log_to("[ERROR] DataReciveAsk: Unexpected sensor ID in response.");
                continue;
            }

            const double value = std::stod(match[2].str());

            // Reject invalid floating-point values.
            if (!std::isfinite(value)) {
                print_error("DataReciveAsk_Invalid_temperature_value_from_sensor");
                logger.log_to("[ERROR] DataReciveAsk: Invalid temperature value from sensor " + std::to_string(sensor_id));
                return false;
            }

            // Store sensors 1-7 in their corresponding fields.
            switch (sensor_id) {
                case 1: motor1_temp_value_a1 = value; break;
                case 2: motor1_temp_value_a2 = value; break;
                case 3: motor2_temp_value_a2 = value; break;
                case 4: motor1_temp_value_a3 = value; break;
                case 5: motor1_temp_value_a4 = value; break;
                case 6: motor1_temp_value_a5 = value; break;
                case 7: motor1_temp_value_a6 = value; break;
                case 8: chamber_temp1 = value; break;
                case 9: chamber_temp2 = value; break;
                case 10: chamber_temp3 = value; break;

                // Store sensor IDs above 7 in the map.
                default:
                    print_error("DataReciveAsk_Invalid_sensor_ID");
                    logger.log_to("[ERROR] DataReciveAsk: Sensor ID " + std::to_string(sensor_id) + " is not supported.");
                    break;
            }

            return true;
        } catch (const std::exception&) {
            // Ignore responses containing an invalid sensor ID or value.
            continue;
        }
    }
}

bool DataReciveAsk::read_all_sensor_data() {
    terminal_out.terminal_custom_output("reading sensor data...", ansi_color_chart::white);
    const std::string request = "data_get_all";
    if (!data_send.send_data_back_CON1(request)) {
        print_error("DataReciveAsk_Failed_to_send_request_to_sensor");
        logger.log_to("[ERROR] DataReciveAsk: Failed to send request to sensor 1");
        return false;
    }
    vector<string> vector_data_Con1 = data_rd_b.read_data_back_blk_CON1();
    if (!data_send.send_data_back_CON2(request)) {
        print_error("DataReciveAsk_Failed_to_send_request_to_sensor");
        logger.log_to("[ERROR] DataReciveAsk: Failed to send request to sensor 2");
        return false;
    }
    vector<string> vector_data_CON2 = data_rd_b.read_data_back_blk_CON2();

    motor1_temp_value_a1 = stod(vector_data_Con1[0]);
    motor1_temp_value_a2 = stod(vector_data_Con1[1]);
    motor2_temp_value_a2 = stod(vector_data_Con1[2]);
    motor1_temp_value_a3 = stod(vector_data_Con1[3]);
    motor1_temp_value_a4 = stod(vector_data_Con1[4]);
    motor1_temp_value_a5 = stod(vector_data_Con1[5]);
    motor1_temp_value_a6 = stod(vector_data_Con1[6]);
    chamber_temp1 = stod(vector_data_CON2[0]);
    chamber_temp2 = stod(vector_data_CON2[1]);
    chamber_temp3 = stod(vector_data_CON2[2]);

    return true;
}