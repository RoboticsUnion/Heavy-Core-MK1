#include "usr-manager.hpp"
#include "../../../ansi_color_chart/ansi_color_chart.hpp"
#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../usr-manager/usr-manager.hpp"
#include "../logging-system/logging-system.hpp"

#include <ctime>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

#include "../nlohmann/json.hpp"
using json = nlohmann::json;
using namespace std;

namespace {
    std::string resolve_database_path(const std::string& preferred_path) {
        const std::vector<std::string> candidates = {
            preferred_path,
            "../Terminal/Login-Register-Presetloading/preset-user.json"
        };

        for (const auto& candidate : candidates) {
            std::ifstream probe(candidate, std::ios::binary);
            if (probe.is_open()) {
                return candidate;
            }
        }

        // If the JSON file has not been created yet, use the location that
        // matches the current project working directory.
        std::ifstream project_root_marker("Terminal/Terminal-OUT/error_list.txt");
        if (project_root_marker.is_open()) {
            return preferred_path;
        }
        logger.log_to("[INFO] Database path resolve");
        return "../Terminal/Login-Register-Presetloading/preset-user.json";
    }

    std::string to_lower(std::string text) {
        std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
            return std::tolower(c);
        });
        return text;
        logger.log_to("[INFO] string to lower");
    }
 
    bool check_database(const string& user_name, const string& password, const string& db_file, nlohmann::json& db) {
        if (user_name.empty()) {
            terminal_out.print_error("error_empty_username");
            return false;
        }
        if (password.empty()) {
            terminal_out.print_error("error_empty_password");
            return false;
        }

        std::string user_name_lower = to_lower(user_name);
        const std::string database_path = resolve_database_path(db_file);
        db = {{"users", nlohmann::json::object()}};

        std::ifstream file(database_path, std::ios::binary);
        if (file.is_open()) {
            const std::string contents((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            file.close();

            // An existing but empty file is a valid first-run state.
            if (contents.find_first_not_of(" \t\r\n") != std::string::npos) {
                try {
                    db = nlohmann::json::parse(contents);
                }
                catch (const nlohmann::json::parse_error& e) {
                    terminal_out.print_error("err_reading_json_login", std::string(e.what()) + ", database path: " + database_path);
                    return false;
                }
            }
        }
        
        logger.log_to("[DEBUG] Database path: " + database_path);
        logger.log_to("[DEBUG] Username to find: " + user_name_lower);
        logger.log_to("[DEBUG] Loaded JSON:\n" + db.dump(4));
        logger.log_to("[DEBUG] Contains david: " + db["users"].contains("david"));

        if (!db.is_object()) {
            terminal_out.print_error("err_invalid_json_structure_login", "database path: " + database_path);
            return false;
        }
        if (!db.contains("users")) {
            db["users"] = nlohmann::json::object();
        }
        if (!db["users"].is_object()) {
            terminal_out.print_error("err_invalid_json_structure_login", "database path: " + database_path);
            return false;
        }

        if (!db["users"].contains(user_name_lower)) {
            terminal_out.print_error("usr_!exist");
            return false;
        }
        
        auto& user_data = db["users"][user_name_lower];

        if (!user_data.is_object() ||
            !user_data.contains("password") ||
            !user_data["password"].is_string()) {
            terminal_out.print_error("err_invalid_json_structure_login");
            return false;
        }

        std::string password_read = user_data["password"].get<std::string>();

        if (password_read != password) {
            terminal_out.print_error("wrong_pas");
            return false;
        }


        return true; // Validierung erfolgreich abgeschlossen
    }
}

void UserManager::startup_terminal(string user_name) {
    terminal_out.terminal_custom_output(UserManager::robotics_union, ansi_color_chart::blue);
    string output = "Logged-in user: " + user_name;
    terminal_out.terminal_custom_output(output, ansi_color_chart::white);
    logger.log_to("[INFO] Startup terminal function");
}

string UserManager::time() {
    const time_t now = std::time(nullptr);
    const tm* local_time = std::localtime(&now);
    char buffer[80] = {};

    if (local_time == nullptr || strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", local_time) == 0) {
        return "unknown";
    }
    return string(buffer);
    logger.log_to("[INFO] Time function");
}

bool UserManager::register_user(string user_name, string password) {
    if (user_name.empty()) {
        terminal_out.print_error("error_empty_username");
        return false;
    }
    if (password.empty()) {
        terminal_out.print_error("error_empty_password");
        return false;
    }

    string user_name_lower = to_lower(user_name); // fixed: every user name is stored in lower case

    const string database_path = resolve_database_path(db_file);
    json db = {{"users", json::object()}};

    ifstream file(database_path, ios::binary);
    if (file.is_open()) {
        const string contents((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        file.close();

        // An existing but empty file is a valid first-run state.
        if (contents.find_first_not_of(" \t\r\n") != string::npos) {
            try {
                db = json::parse(contents);
            }
            catch (const json::parse_error& e) {
                terminal_out.print_error("err_reading_json_login", std::string(e.what()) + ", database path: " + database_path);
                return false;
            }
        }
    }

    if (!db.is_object()) {
        terminal_out.print_error("err_invalid_json_structure_login", "database path: " + database_path);
        return false;
    }
    if (!db.contains("users")) {
        db["users"] = json::object();
    }
    if (!db["users"].is_object()) {
        terminal_out.print_error("err_invalid_json_structure_login", "database path: " + database_path);
        return false;
    }
    if (db["users"].contains(user_name_lower)) { // fixed: existing users are not overwritten
        terminal_out.print_error("usr_exist");
        return false;
    }

    db["users"][user_name_lower] = {
        {"password", password},
        {"created_at", time()},
        {"presets", {
            {"standard_l1_lenght", 210},
            {"standard_l2_lenght", 210},
            {"standard_l3_lenght", 210},
            {"standard_l4_lenght", 210},
            {"standard_l5_lenght", 210},
            {"standard_l6_lenght", 210},
            {"product", "####"},
            {"axis_1_speed", 50},
            {"axis_2_speed", 50},
            {"axis_3_speed", 50},
            {"axis_4_speed", 50},
            {"axis_5_speed", 50},
            {"axis_6_speed", 50},
            {"axis_1_acceleration", 50},
            {"axis_2_acceleration", 50},
            {"axis_3_acceleration", 50},
            {"axis_4_acceleration", 50},
            {"axis_5_acceleration", 50},
            {"axis_6_acceleration", 50},
            {"axis_1_deceleration", 50},
            {"axis_2_deceleration", 50},
            {"axis_3_deceleration", 50},
            {"axis_4_deceleration", 50},
            {"axis_5_deceleration", 50},
            {"axis_6_deceleration", 50},
            {"axis_1_max_speed", 50},
            {"axis_2_max_speed", 50},
            {"axis_3_max_speed", 50},
            {"axis_4_max_speed", 50},
            {"axis_5_max_speed", 50},
            {"axis_6_max_speed", 50},
            {"axis_1_min_angle", -180},
            {"axis_2_min_angle", -180},
            {"axis_3_min_angle", -180},
            {"axis_4_min_angle", -180},
            {"axis_5_min_angle", -180},
            {"axis_6_min_angle", -180},
            {"axis_1_max_angle", 180},
            {"axis_2_max_angle", 180},
            {"axis_3_max_angle", 180},
            {"axis_4_max_angle", 180},
            {"axis_5_max_angle", 180},
            {"axis_6_max_angle", 180},
            {"axis_1_ΔISTR_max", 0.20},
            {"axis_2_ΔISTR_max", 0.20},
            {"axis_3_ΔISTR_max", 0.20},
            {"axis_4_ΔISTR_max", 0.20},
            {"axis_5_ΔISTR_max", 0.20},
            {"axis_6_ΔISTR_max", 0.20},
            {"axis_1_ΔISTR_min", 0.20},
            {"axis_2_ΔISTR_min", 0.20},
            {"axis_3_ΔISTR_min", 0.20},
            {"axis_4_ΔISTR_min", 0.20},
            {"axis_5_ΔISTR_min", 0.20},
            {"axis_6_ΔISTR_min", 0.20},
            {"axis_1_x_ofset", 0},
            {"axis_2_x_ofset", 0},
            {"axis_3_x_ofset", 0},
            {"axis_4_x_ofset", 0},
            {"axis_5_x_ofset", 0},
            {"axis_6_x_ofset", 0},
            {"axis_1_y_ofset", 0},
            {"axis_2_y_ofset", 0},
            {"axis_3_y_ofset", 0},
            {"axis_4_y_ofset", 0},
            {"axis_5_y_ofset", 0},
            {"axis_6_y_ofset", 0},
            {"axis_1_z_ofset", 0},
            {"axis_2_z_ofset", 0},
            {"axis_3_z_ofset", 0},
            {"axis_4_z_ofset", 0},
            {"axis_5_z_ofset", 0},
            {"axis_6_z_ofset", 0},
            {"axis_1_endstop_min_angle", -180},
            {"axis_2_endstop_min_angle", -180},
            {"axis_3_endstop_min_angle", -180},
            {"axis_4_endstop_min_angle", -180},
            {"axis_5_endstop_min_angle", -180},
            {"axis_6_endstop_min_angle", -180},
            {"axis_1_endstop_max_angle", 180},
            {"axis_2_endstop_max_angle", 180},
            {"axis_3_endstop_max_angle", 180},
            {"axis_4_endstop_max_angle", 180},
            {"axis_5_endstop_max_angle", 180},
            {"axis_6_endstop_max_angle", 180},
            {"axis_1_homing_speed", 10.0},
            {"axis_2_homing_speed", 10.0},
            {"axis_3_homing_speed", 10.0},
            {"axis_4_homing_speed", 10.0},
            {"axis_5_homing_speed", 10.0},
            {"axis_6_homing_speed", 10.0},
            {"axis_1_homing_direction", -1},
            {"axis_2_homing_direction", -1},
            {"axis_3_homing_direction", -1},
            {"axis_4_homing_direction", -1},
            {"axis_5_homing_direction", -1},
            {"axis_6_homing_direction", -1},
            {"axis_1_homing_offset", 0.0},
            {"axis_2_homing_offset", 0.0},
            {"axis_3_homing_offset", 0.0},
            {"axis_4_homing_offset", 0.0},
            {"axis_5_homing_offset", 0.0},
            {"axis_6_homing_offset", 0.0},
            {"axis_1_steps_per_rev", 200},
            {"axis_2_steps_per_rev", 200},
            {"axis_3_steps_per_rev", 200},
            {"axis_4_steps_per_rev", 200},
            {"axis_5_steps_per_rev", 200},
            {"axis_6_steps_per_rev", 200},
            {"axis_1_microsteps", 16},
            {"axis_2_microsteps", 16},
            {"axis_3_microsteps", 16},
            {"axis_4_microsteps", 16},
            {"axis_5_microsteps", 16},
            {"axis_6_microsteps", 16},
            {"axis_1_gear_ratio", 1.0},
            {"axis_2_gear_ratio", 1.0},
            {"axis_3_gear_ratio", 1.0},
            {"axis_4_gear_ratio", 1.0},
            {"axis_5_gear_ratio", 1.0},
            {"axis_6_gear_ratio", 1.0},
            {"axis_1_max_current", 1.0},
            {"axis_2_max_current", 1.0},
            {"axis_3_max_current", 1.0},
            {"axis_4_max_current", 1.0},
            {"axis_5_max_current", 1.0},
            {"axis_6_max_current", 1.0},
            {"axis_1_max_motor_temp", 60.0},
            {"axis_2_max_motor_temp", 60.0},
            {"axis_3_max_motor_temp", 60.0},
            {"axis_4_max_motor_temp", 60.0},
            {"axis_5_max_motor_temp", 60.0},
            {"axis_6_max_motor_temp", 60.0},
            {"axis_1_max_load", 100.0},
            {"axis_2_max_load", 100.0},
            {"axis_3_max_load", 100.0},
            {"axis_4_max_load", 100.0},
            {"axis_5_max_load", 100.0},
            {"axis_6_max_load", 100.0}

        }}
    };

    ofstream out(database_path, ios::out | ios::trunc);
    if (!out.is_open()) {
        terminal_out.print_error("err_writing_json_login", "database path: " + database_path);
        return false;
    }

    out << db.dump(4) << '\n';
    out.flush();
    const bool write_succeeded = out.good();
    out.close();

    if (!write_succeeded || out.fail()) {
        terminal_out.print_error("err_writing_json_login", "database path: " + database_path);
        return false;
    }

    logger.log_to("[INFO] User registration");

    usr_manager.login_user(to_lower(user_name), password);
    return true;
}

bool UserManager::login_user(string user_name, string password) {
    json db;

    if(!check_database(user_name, password, db_file, db)) {
        logger.log_to("[ERROR] database/data error");
        return false;
    }

    string user_name_lower = to_lower(user_name);

    logger.log_to("[INFO] Login function");

    config.standard_l1_length = stod(presetLoader.load_user_preset(to_lower(user_name), "standard_l1_lenght"));
    config.standard_l2_length = stod(presetLoader.load_user_preset(to_lower(user_name), "standard_l2_lenght"));
    config.standard_l3_length = stod(presetLoader.load_user_preset(to_lower(user_name), "standard_l3_lenght"));
    config.standard_l4_length = stod(presetLoader.load_user_preset(to_lower(user_name), "standard_l4_lenght"));
    config.standard_l5_length = stod(presetLoader.load_user_preset(to_lower(user_name), "standard_l5_lenght"));
    config.standard_l6_length = stod(presetLoader.load_user_preset(to_lower(user_name), "standard_l6_lenght"));
    config.product = presetLoader.load_user_preset(to_lower(user_name), "product");

    config.axis_1_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_speed"));
    config.axis_2_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_speed"));
    config.axis_3_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_speed"));
    config.axis_4_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_speed"));
    config.axis_5_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_speed"));
    config.axis_6_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_speed"));

    config.axis_1_acceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_acceleration"));
    config.axis_2_acceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_acceleration"));
    config.axis_3_acceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_acceleration"));
    config.axis_4_acceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_acceleration"));
    config.axis_5_acceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_acceleration"));
    config.axis_6_acceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_acceleration"));

    config.axis_1_deceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_deceleration"));
    config.axis_2_deceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_deceleration"));
    config.axis_3_deceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_deceleration"));
    config.axis_4_deceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_deceleration"));
    config.axis_5_deceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_deceleration"));
    config.axis_6_deceleration = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_deceleration"));

    config.axis_1_max_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_speed"));
    config.axis_2_max_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_speed"));
    config.axis_3_max_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_speed"));
    config.axis_4_max_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_speed"));
    config.axis_5_max_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_speed"));
    config.axis_6_max_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_speed"));

    config.axis_1_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_min_angle"));
    config.axis_2_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_min_angle"));
    config.axis_3_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_min_angle"));
    config.axis_4_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_min_angle"));
    config.axis_5_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_min_angle"));
    config.axis_6_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_min_angle"));

    config.axis_1_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_angle"));
    config.axis_2_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_angle"));
    config.axis_3_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_angle"));
    config.axis_4_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_angle"));
    config.axis_5_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_angle"));
    config.axis_6_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_angle"));

    config.axis_1_delta_istr_max = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_ΔISTR_max"));
    config.axis_2_delta_istr_max = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_ΔISTR_max"));
    config.axis_3_delta_istr_max = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_ΔISTR_max"));
    config.axis_4_delta_istr_max = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_ΔISTR_max"));
    config.axis_5_delta_istr_max = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_ΔISTR_max"));
    config.axis_6_delta_istr_max = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_ΔISTR_max"));

    config.axis_1_delta_istr_min = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_ΔISTR_min"));
    config.axis_2_delta_istr_min = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_ΔISTR_min"));
    config.axis_3_delta_istr_min = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_ΔISTR_min"));
    config.axis_4_delta_istr_min = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_ΔISTR_min"));
    config.axis_5_delta_istr_min = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_ΔISTR_min"));
    config.axis_6_delta_istr_min = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_ΔISTR_min"));

    config.axis_1_x_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_x_ofset"));
    config.axis_2_x_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_x_ofset"));
    config.axis_3_x_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_x_ofset"));
    config.axis_4_x_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_x_ofset"));
    config.axis_5_x_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_x_ofset"));
    config.axis_6_x_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_x_ofset"));

    config.axis_1_y_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_y_ofset"));
    config.axis_2_y_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_y_ofset"));
    config.axis_3_y_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_y_ofset"));
    config.axis_4_y_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_y_ofset"));
    config.axis_5_y_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_y_ofset"));
    config.axis_6_y_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_y_ofset"));

    config.axis_1_z_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_z_ofset"));
    config.axis_2_z_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_z_ofset"));
    config.axis_3_z_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_z_ofset"));
    config.axis_4_z_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_z_ofset"));
    config.axis_5_z_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_z_ofset"));
    config.axis_6_z_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_z_ofset"));

    config.axis_1_endstop_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_endstop_min_angle"));
    config.axis_2_endstop_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_endstop_min_angle"));
    config.axis_3_endstop_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_endstop_min_angle"));
    config.axis_4_endstop_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_endstop_min_angle"));
    config.axis_5_endstop_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_endstop_min_angle"));
    config.axis_6_endstop_min_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_endstop_min_angle"));

    config.axis_1_endstop_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_endstop_max_angle"));
    config.axis_2_endstop_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_endstop_max_angle"));
    config.axis_3_endstop_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_endstop_max_angle"));
    config.axis_4_endstop_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_endstop_max_angle"));
    config.axis_5_endstop_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_endstop_max_angle"));
    config.axis_6_endstop_max_angle = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_endstop_max_angle"));

    config.axis_1_homing_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_homing_speed"));
    config.axis_2_homing_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_homing_speed"));
    config.axis_3_homing_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_homing_speed"));
    config.axis_4_homing_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_homing_speed"));
    config.axis_5_homing_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_homing_speed"));
    config.axis_6_homing_speed = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_homing_speed"));

    config.axis_1_homing_direction = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_homing_direction"));
    config.axis_2_homing_direction = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_homing_direction"));
    config.axis_3_homing_direction = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_homing_direction"));
    config.axis_4_homing_direction = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_homing_direction"));
    config.axis_5_homing_direction = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_homing_direction"));
    config.axis_6_homing_direction = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_homing_direction"));

    config.axis_1_homing_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_homing_offset"));
    config.axis_2_homing_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_homing_offset"));
    config.axis_3_homing_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_homing_offset"));
    config.axis_4_homing_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_homing_offset"));
    config.axis_5_homing_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_homing_offset"));
    config.axis_6_homing_offset = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_homing_offset"));

    config.axis_1_steps_per_rev = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_steps_per_rev"));
    config.axis_2_steps_per_rev = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_steps_per_rev"));
    config.axis_3_steps_per_rev = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_steps_per_rev"));
    config.axis_4_steps_per_rev = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_steps_per_rev"));
    config.axis_5_steps_per_rev = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_steps_per_rev"));
    config.axis_6_steps_per_rev = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_steps_per_rev"));

    config.axis_1_microsteps = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_microsteps"));
    config.axis_2_microsteps = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_microsteps"));
    config.axis_3_microsteps = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_microsteps"));
    config.axis_4_microsteps = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_microsteps"));
    config.axis_5_microsteps = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_microsteps"));
    config.axis_6_microsteps = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_microsteps"));

    config.axis_1_gear_ratio = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_gear_ratio"));
    config.axis_2_gear_ratio = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_gear_ratio"));
    config.axis_3_gear_ratio = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_gear_ratio"));
    config.axis_4_gear_ratio = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_gear_ratio"));
    config.axis_5_gear_ratio = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_gear_ratio"));
    config.axis_6_gear_ratio = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_gear_ratio"));

    config.axis_1_max_current = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_current"));
    config.axis_2_max_current = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_current"));
    config.axis_3_max_current = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_current"));
    config.axis_4_max_current = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_current"));
    config.axis_5_max_current = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_current"));
    config.axis_6_max_current = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_current"));

    config.axis_1_max_motor_temp = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_motor_temp"));
    config.axis_2_max_motor_temp = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_motor_temp"));
    config.axis_3_max_motor_temp = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_motor_temp"));
    config.axis_4_max_motor_temp = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_motor_temp"));
    config.axis_5_max_motor_temp = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_motor_temp"));
    config.axis_6_max_motor_temp = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_motor_temp"));

    config.axis_1_max_load = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_load"));
    config.axis_2_max_load = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_load"));
    config.axis_3_max_load = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_load"));
    config.axis_4_max_load = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_load"));
    config.axis_5_max_load = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_load"));
    config.axis_6_max_load = stod(presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_load"));

    loaded_user = to_lower(user_name);
    loaded_password = password;

    usr_manager.startup_terminal(usr_manager.loaded_user);

    return true;

}

bool UserManager::delete_user(string user_name, string password) {
    json db;

    if (!check_database(user_name, password, db_file, db)) {
        logger.log_to("[ERROR] database/data error");
        return false;
    }

    const string user_name_lower = to_lower(user_name);
    const string database_path = resolve_database_path(db_file);

    if (db["users"].erase(user_name_lower) == 0) {
        logger.log_to("[ERROR] delete user");
        return false;
    }

    ofstream file(database_path, ios::binary | ios::trunc);

    if (!file.is_open()) {
        terminal_out.print_error("err_writing_json_login");
        logger.log_to("[ERROR] err_writing_json_login");
        return false;
    }

    file << db.dump(4) << '\n';
    file.flush();

    const bool write_succeeded = file.good();
    file.close();

    if (!write_succeeded || file.fail()) {
        terminal_out.print_error("err_writing_json_login");
        logger.log_to("[ERROR] err_writing_json_login");
        return false;
    }

    //Clear and log out current user after deletion
    loaded_user = "";
    loaded_password = "";
    config = axis_config{}; // clear config
    

    logger.log_to("[INFO] User delete function");
    return true;
}
