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

    // Prints the message for an error key from error_list.txt and logs it.
    void print_error(const std::string& key, const std::string& detail = "") {
        const std::string extra = detail.empty() ? "" : " (" + detail + ")";
        terminal_out.terminal_custom_output(
            terminal_out.terminal_error_output(key) + extra,
            ansi_color_chart::red
        );
        logger.log_to("[ERROR] " + key + extra);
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
            print_error("error_empty_username");
            return false;
        }
        if (password.empty()) {
            print_error("error_empty_password");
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
                    print_error("err_reading_json_login", std::string(e.what()) + ", database path: " + database_path);
                    return false;
                }
            }
        }
        
        logger.log_to("[DEBUG] Database path: " + database_path);
        logger.log_to("[DEBUG] Username to find: " + user_name_lower);
        logger.log_to("[DEBUG] Loaded JSON:\n" + db.dump(4));
        logger.log_to("[DEBUG] Contains david: " + db["users"].contains("david"));

        if (!db.is_object()) {
            print_error("err_invalid_json_structure_login", "database path: " + database_path);
            return false;
        }
        if (!db.contains("users")) {
            db["users"] = nlohmann::json::object();
        }
        if (!db["users"].is_object()) {
            print_error("err_invalid_json_structure_login", "database path: " + database_path);
            return false;
        }

        if (!db["users"].contains(user_name_lower)) {
            print_error("usr_!exist");
            return false;
        }
        
        auto& user_data = db["users"][user_name_lower];

        if (!user_data.is_object() ||
            !user_data.contains("password") ||
            !user_data["password"].is_string()) {
            print_error("err_invalid_json_structure_login");
            return false;
        }

        std::string password_read = user_data["password"].get<std::string>();

        if (password_read != password) {
            print_error("wrong_pas");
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
        print_error("error_empty_username");
        return false;
    }
    if (password.empty()) {
        print_error("error_empty_password");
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
                print_error("err_reading_json_login", std::string(e.what()) + ", database path: " + database_path);
                return false;
            }
        }
    }

    if (!db.is_object()) {
        print_error("err_invalid_json_structure_login", "database path: " + database_path);
        return false;
    }
    if (!db.contains("users")) {
        db["users"] = json::object();
    }
    if (!db["users"].is_object()) {
        print_error("err_invalid_json_structure_login", "database path: " + database_path);
        return false;
    }
    if (db["users"].contains(user_name_lower)) { // fixed: existing users are not overwritten
        print_error("usr_exist");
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
        print_error("err_writing_json_login", "database path: " + database_path);
        return false;
    }

    out << db.dump(4) << '\n';
    out.flush();
    const bool write_succeeded = out.good();
    out.close();

    if (!write_succeeded || out.fail()) {
        print_error("err_writing_json_login", "database path: " + database_path);
        return false;
    }

    logger.log_to("[INFO] User registration");
    loaded_user = to_lower(user_name); // save the loaded user and password for later use
    loaded_password = password;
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

    loaded_user = to_lower(user_name);
    loaded_password = password;


    loaded_preset = {
        presetLoader.load_user_preset(to_lower(user_name), "standard_l1_lenght"),
        presetLoader.load_user_preset(to_lower(user_name), "standard_l2_lenght"),
        presetLoader.load_user_preset(to_lower(user_name), "standard_l3_lenght"),
        presetLoader.load_user_preset(to_lower(user_name), "standard_l4_lenght"),
        presetLoader.load_user_preset(to_lower(user_name), "standard_l5_lenght"),
        presetLoader.load_user_preset(to_lower(user_name), "standard_l6_lenght"),
        presetLoader.load_user_preset(to_lower(user_name), "product"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_speed"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_acceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_acceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_acceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_acceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_acceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_acceleration"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_deceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_deceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_deceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_deceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_deceleration"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_deceleration"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_speed"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_min_angle"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_angle"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_ΔISTR_max"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_ΔISTR_max"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_ΔISTR_max"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_ΔISTR_max"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_ΔISTR_max"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_ΔISTR_max"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_ΔISTR_min"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_ΔISTR_min"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_ΔISTR_min"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_ΔISTR_min"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_ΔISTR_min"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_ΔISTR_min"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_x_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_x_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_x_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_x_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_x_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_x_ofset"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_y_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_y_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_y_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_y_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_y_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_y_ofset"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_z_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_z_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_z_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_z_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_z_ofset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_z_ofset"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_endstop_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_endstop_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_endstop_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_endstop_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_endstop_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_endstop_min_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_endstop_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_endstop_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_endstop_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_endstop_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_endstop_max_angle"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_endstop_max_angle"),

        presetLoader.load_user_preset(to_lower(user_name), "axis_1_homing_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_homing_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_homing_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_homing_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_homing_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_homing_speed"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_homing_direction"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_homing_direction"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_homing_direction"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_homing_direction"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_homing_direction"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_homing_direction"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_homing_offset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_homing_offset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_homing_offset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_homing_offset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_homing_offset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_homing_offset"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_steps_per_rev"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_steps_per_rev"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_steps_per_rev"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_steps_per_rev"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_steps_per_rev"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_steps_per_rev"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_microsteps"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_microsteps"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_microsteps"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_microsteps"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_microsteps"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_microsteps"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_gear_ratio"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_gear_ratio"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_gear_ratio"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_gear_ratio"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_gear_ratio"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_gear_ratio"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_current"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_current"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_current"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_current"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_current"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_current"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_motor_temp"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_motor_temp"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_motor_temp"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_motor_temp"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_motor_temp"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_motor_temp"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_1_max_load"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_2_max_load"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_3_max_load"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_4_max_load"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_5_max_load"),
        presetLoader.load_user_preset(to_lower(user_name), "axis_6_max_load")
    };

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
        print_error("err_writing_json_login");
        logger.log_to("[ERROR] err_writing_json_login");
        return false;
    }

    file << db.dump(4) << '\n';
    file.flush();

    const bool write_succeeded = file.good();
    file.close();

    if (!write_succeeded || file.fail()) {
        print_error("err_writing_json_login");
        logger.log_to("[ERROR] err_writing_json_login");
        return false;
    }

    //Clear and log out current user after deletion
    string loaded_user = "";
    string loaded_password = "";
    loaded_preset.clear();
    

    logger.log_to("[INFO] User delete function");
    return true;
}
