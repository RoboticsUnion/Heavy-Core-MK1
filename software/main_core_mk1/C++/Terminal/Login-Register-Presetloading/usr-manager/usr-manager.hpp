#pragma once
#include <string>
#include "../preset-manager/preset-manager.hpp"

class UserManager {
    public:
        void startup_terminal(std::string user_name);
        bool login_user(std::string user_name, std::string password); 
        bool register_user(std::string user_name, std::string password); 
        bool delete_user(std::string user_name, std::string password); 

        std::string time();

        

        PresetLoader presetLoader;

        std::string loaded_user;
        std::string loaded_password;

        struct axis_config {
            std::string product;

            // Link lengths
            double standard_l1_length{}, standard_l2_length{}, standard_l3_length{}, standard_l4_length{}, standard_l5_length{}, standard_l6_length{};

            // Motion
            double axis_1_speed{}, axis_2_speed{}, axis_3_speed{}, axis_4_speed{}, axis_5_speed{}, axis_6_speed{};
            double axis_1_acceleration{}, axis_2_acceleration{}, axis_3_acceleration{}, axis_4_acceleration{}, axis_5_acceleration{}, axis_6_acceleration{};
            double axis_1_deceleration{}, axis_2_deceleration{}, axis_3_deceleration{}, axis_4_deceleration{}, axis_5_deceleration{}, axis_6_deceleration{};
            double axis_1_max_speed{}, axis_2_max_speed{}, axis_3_max_speed{}, axis_4_max_speed{}, axis_5_max_speed{}, axis_6_max_speed{};

            // Angle limits
            double axis_1_min_angle{}, axis_2_min_angle{}, axis_3_min_angle{}, axis_4_min_angle{}, axis_5_min_angle{}, axis_6_min_angle{};
            double axis_1_max_angle{}, axis_2_max_angle{}, axis_3_max_angle{}, axis_4_max_angle{}, axis_5_max_angle{}, axis_6_max_angle{};

            // Delta ISTR
            double axis_1_delta_istr_max{}, axis_2_delta_istr_max{}, axis_3_delta_istr_max{}, axis_4_delta_istr_max{}, axis_5_delta_istr_max{}, axis_6_delta_istr_max{};
            double axis_1_delta_istr_min{}, axis_2_delta_istr_min{}, axis_3_delta_istr_min{}, axis_4_delta_istr_min{}, axis_5_delta_istr_min{}, axis_6_delta_istr_min{};

            // Offsets
            double axis_1_x_offset{}, axis_2_x_offset{}, axis_3_x_offset{}, axis_4_x_offset{}, axis_5_x_offset{}, axis_6_x_offset{};
            double axis_1_y_offset{}, axis_2_y_offset{}, axis_3_y_offset{}, axis_4_y_offset{}, axis_5_y_offset{}, axis_6_y_offset{};
            double axis_1_z_offset{}, axis_2_z_offset{}, axis_3_z_offset{}, axis_4_z_offset{}, axis_5_z_offset{}, axis_6_z_offset{};

            // Endstops
            double axis_1_endstop_min_angle{}, axis_2_endstop_min_angle{}, axis_3_endstop_min_angle{}, axis_4_endstop_min_angle{}, axis_5_endstop_min_angle{}, axis_6_endstop_min_angle{};
            double axis_1_endstop_max_angle{}, axis_2_endstop_max_angle{}, axis_3_endstop_max_angle{}, axis_4_endstop_max_angle{}, axis_5_endstop_max_angle{}, axis_6_endstop_max_angle{};

            // Homing
            double axis_1_homing_speed{}, axis_2_homing_speed{}, axis_3_homing_speed{}, axis_4_homing_speed{}, axis_5_homing_speed{}, axis_6_homing_speed{};
            int axis_1_homing_direction{}, axis_2_homing_direction{}, axis_3_homing_direction{}, axis_4_homing_direction{}, axis_5_homing_direction{}, axis_6_homing_direction{};
            double axis_1_homing_offset{}, axis_2_homing_offset{}, axis_3_homing_offset{}, axis_4_homing_offset{}, axis_5_homing_offset{}, axis_6_homing_offset{};

            // Drive
            int axis_1_steps_per_rev{}, axis_2_steps_per_rev{}, axis_3_steps_per_rev{}, axis_4_steps_per_rev{}, axis_5_steps_per_rev{}, axis_6_steps_per_rev{};
            int axis_1_microsteps{}, axis_2_microsteps{}, axis_3_microsteps{}, axis_4_microsteps{}, axis_5_microsteps{}, axis_6_microsteps{};
            double axis_1_gear_ratio{}, axis_2_gear_ratio{}, axis_3_gear_ratio{}, axis_4_gear_ratio{}, axis_5_gear_ratio{}, axis_6_gear_ratio{};

           // Protection
            double axis_1_max_current{}, axis_2_max_current{}, axis_3_max_current{}, axis_4_max_current{}, axis_5_max_current{}, axis_6_max_current{};
            double axis_1_max_motor_temp{}, axis_2_max_motor_temp{}, axis_3_max_motor_temp{}, axis_4_max_motor_temp{}, axis_5_max_motor_temp{}, axis_6_max_motor_temp{};
            double axis_1_max_load{}, axis_2_max_load{}, axis_3_max_load{}, axis_4_max_load{}, axis_5_max_load{}, axis_6_max_load{};
        };

        axis_config config;

    private:
    
        std::string db_file = "Terminal/Login-Register-Presetloading/preset-user.json";


        const std::string robotics_union = R"(
   ___       __        __  _           __  __     _         
  / _ \___  / /  ___  / /_(_)______   / / / /__  (_)__  ___ 
 / , _/ _ \/ _ \/ _ \/ __/ / __(_-<  / /_/ / _ \/ / _ \/ _ \
/_/|_|\___/_.__/\___/\__/_/\__/___/  \____/_//_/_/\___/_//_/
                                                            
)";

};

extern UserManager usr_manager;
