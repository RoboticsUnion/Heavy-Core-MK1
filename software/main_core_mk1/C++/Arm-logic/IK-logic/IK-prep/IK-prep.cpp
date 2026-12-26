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
    logger.log_to("IK_prep: Loaded command block with " + std::to_string(commands.size()) + " commands.");
    terminal_out.terminal_custom_output("IK_prep: Loaded command block with " + std::to_string(commands.size()) + " commands.", ansi_color_chart::green);
}

bool IK_prep::run() {
    for (const auto& command : commands) {
        const bool ok = std::visit([this](const auto& cmd) -> bool {
            using T = std::decay_t<decltype(cmd)>;

            if constexpr (std::is_same_v<T, DeCode::MOVE>) return execute_move(cmd);
            else if constexpr (std::is_same_v<T, DeCode::MOVEREL>) return execute_moverel(cmd);
            else if constexpr (std::is_same_v<T, DeCode::JOINT>) return execute_joint(cmd);
            else if constexpr (std::is_same_v<T, DeCode::STAND>) return execute_stand(cmd);
            else if constexpr (std::is_same_v<T, DeCode::HOME>) return execute_home(cmd);
            else if constexpr (std::is_same_v<T, DeCode::SET>) return execute_set(cmd);
            else if constexpr (std::is_same_v<T, DeCode::XSTOPX>) return execute_xstopx(cmd);
            else if constexpr (std::is_same_v<T, DeCode::XENDX>) return execute_xendx(cmd);
            else if constexpr (std::is_same_v<T, DeCode::ENAM>) return execute_enam(cmd);
            else if constexpr (std::is_same_v<T, DeCode::ENAC>) return execute_enac(cmd);
            else if constexpr (std::is_same_v<T, DeCode::DISC>) return execute_disc(cmd);
            else if constexpr (std::is_same_v<T, DeCode::DISM>) return execute_dism(cmd);
            else if constexpr (std::is_same_v<T, DeCode::CHAMBER>) return execute_chamber(cmd);
            else if constexpr (std::is_same_v<T, DeCode::REPEAT>) return execute_repeat(cmd);
            else if constexpr (std::is_same_v<T, DeCode::ROUND>) return execute_round(cmd);
            else return true; // leerer Befehl (monostate)
        }, command);

        if (!ok) {
            logger.log_to("IK_prep: Block aborted.");
            terminal_out.terminal_custom_output("IK_prep: Block abgebrochen.", ansi_color_chart::bg_red);
            return false;
        }
    }
    return true;
}
