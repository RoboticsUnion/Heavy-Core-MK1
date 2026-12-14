#include "IK-prep.hpp"
#include "../../../ansi_color_chart/ansi_color_chart.hpp"

#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../../Terminal/Terminal-IN/Terminal-IN.hpp"

#include "../../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"

#include "../../../Terminal/Login-Register-Presetloading/preset-manager/preset-manager.hpp"

#include "../Arm-logic/DialogiXMove_dekodierer/DialogiXMove_dekodierer.hpp"

#include "IK-prep.hpp"
#include <variant>
#include <type_traits>

void IK_prep::load_block(const std::vector<DeCode::CommandResult>& parsed) {
    commands = parsed;
    current_idx = 0;
    waiting_for_ok = false;
    logger.log_to("IK_prep: Loaded command block with " + std::to_string(commands.size()) + " commands.");
    terminal_out.terminal_custom_output("IK_prep: Loaded command block with " + std::to_string(commands.size()) + " commands.", ansi_color_chart::green);
}

void IK_prep::on_serial_ok() {
    if (waiting_for_ok) {
        waiting_for_ok = false;
        current_idx++;
        logger.log_to("IK_prep: Command executed successfully.");
        terminal_out.terminal_custom_output("IK_prep: Command executed successfully.", ansi_color_chart::green);
    }
}

bool IK_prep::is_finished() const {
    return current_idx >= commands.size() && !waiting_for_ok;
}

void IK_prep::update() {
    if (waiting_for_ok || current_idx >= commands.size()) {
        return;
    }

    std::visit([this](const auto& cmd) {
        using T = std::decay_t<decltype(cmd)>;

        if constexpr (std::is_same_v<T, DeCode::MOVE>) {
            execute_move(cmd);
            logger.log_to("IK_prep: Executing MOVE command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::MOVEREL>) {
            execute_moverel(cmd);
            logger.log_to("IK_prep: Executing MOVEREL command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::JOINT>) {
            execute_joint(cmd);
            logger.log_to("IK_prep: Executing JOINT command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::STAND>) {
            execute_stand(cmd);
            logger.log_to("IK_prep: Executing STAND command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::HOME>) {
            execute_home(cmd);
            logger.log_to("IK_prep: Executing HOME command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::SET>) {
            execute_set(cmd);
            logger.log_to("IK_prep: Executing SET command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::XSTOPX>) {
            execute_xstopx(cmd);
            logger.log_to("IK_prep: Executing XSTOPX command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::XENDX>) {
            execute_xendx(cmd);
            logger.log_to("IK_prep: Executing XENDX command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::ENAM>) {
            execute_enam(cmd);
            logger.log_to("IK_prep: Executing ENAM command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::ENAC>) {
            execute_enac(cmd);
            logger.log_to("IK_prep: Executing ENAC command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::DISC>) {
            execute_disc(cmd);
            logger.log_to("IK_prep: Executing DISC command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::DISM>) {
            execute_dism(cmd);
            logger.log_to("IK_prep: Executing DISM command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::CHAMBER>) {
            execute_chamber(cmd);
            logger.log_to("IK_prep: Executing CHAMBER command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::REPEAT>) {
            execute_repeat(cmd);
            logger.log_to("IK_prep: Executing REPEAT command.");
        }
        else if constexpr (std::is_same_v<T, DeCode::ROUND>) {
            execute_round(cmd);
            logger.log_to("IK_prep: Executing ROUND command.");

        }
        else {
            current_idx++;
            logger.log_to("IK_prep: Unknown command type, skipping.");
        }
    }, commands[current_idx]);
}