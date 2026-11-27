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
}

void IK_prep::on_serial_ok() {
    if (waiting_for_ok) {
        waiting_for_ok = false;
        current_idx++;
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
        }
        else if constexpr (std::is_same_v<T, DeCode::MOVEREL>) {
            execute_moverel(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::JOINT>) {
            execute_joint(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::STAND>) {
            execute_stand(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::HOME>) {
            execute_home(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::SET>) {
            execute_set(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::XSTOPX>) {
            execute_xstopx(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::XENDX>) {
            execute_xendx(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::ENAM>) {
            execute_enam(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::ENAC>) {
            execute_enac(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::DISC>) {
            execute_disc(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::DISM>) {
            execute_dism(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::CHAMBER>) {
            execute_chamber(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::REPEAT>) {
            execute_repeat(cmd);
        }
        else if constexpr (std::is_same_v<T, DeCode::ROUND>) {
            execute_round(cmd);
        }
        else {
            current_idx++;
        }
    }, commands[current_idx]);
}