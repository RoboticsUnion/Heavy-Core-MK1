#include "IK-prep.hpp"
#include "../../../ansi_color_chart/ansi_color_chart.hpp"

#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../../Terminal/Terminal-IN/Terminal-IN.hpp"

#include "../../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"

#include "../../../Terminal/Login-Register-Presetloading/preset-manager/preset-manager.hpp"

#include "../Arm-logic/DialogiXMove_dekodierer/DialogiXMove_dekodierer.hpp"

#include "../../../Terminal/Login-Register-Presetloading/usr-manager/usr-manager.hpp"

#include "IK-prep.hpp"
#include <variant>
#include <type_traits>

#include <string>

using namespace std;

void IK_prep::load_block(const std::vector<DeCode::CommandResult>& parsed) {
    commands = parsed;
    current_idx = 0;
    waiting_for_ok = false;
    logger.log_to("[info]load block used");
}

void IK_prep::on_serial_ok() {
    if (waiting_for_ok) {
        waiting_for_ok = false;
        current_idx++;
    }
    logger.log_to("[info]on serial ok");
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
            logger.log_to("[debug] move");
        }
        else if constexpr (std::is_same_v<T, DeCode::MOVEREL>) {
            execute_moverel(cmd);
            logger.log_to("[debug] moverel");
        }
        else if constexpr (std::is_same_v<T, DeCode::JOINT>) {
            execute_joint(cmd);
            logger.log_to("[debug] joint");
        }
        else if constexpr (std::is_same_v<T, DeCode::STAND>) {
            execute_stand(cmd);
            logger.log_to("[debug] stand");
        }
        else if constexpr (std::is_same_v<T, DeCode::HOME>) {
            execute_home(cmd);
            logger.log_to("[debug] home");
        }
        else if constexpr (std::is_same_v<T, DeCode::SET>) {
            execute_set(cmd);
            logger.log_to("[debug] set");
        }
        else if constexpr (std::is_same_v<T, DeCode::XSTOPX>) {
            execute_xstopx(cmd);
            logger.log_to("[debug] xstopx");
        }
        else if constexpr (std::is_same_v<T, DeCode::XENDX>) {
            execute_xendx(cmd);
            logger.log_to("[debug] xendx");
        }
        else if constexpr (std::is_same_v<T, DeCode::ENAM>) {
            execute_enam(cmd);
            logger.log_to("[debug] enam");
        }
        else if constexpr (std::is_same_v<T, DeCode::ENAC>) {
            execute_enac(cmd);
            logger.log_to("[debug] enac");
        }
        else if constexpr (std::is_same_v<T, DeCode::DISC>) {
            execute_disc(cmd);
            logger.log_to("[debug] disc");
        }
        else if constexpr (std::is_same_v<T, DeCode::DISM>) {
            execute_dism(cmd);
            logger.log_to("[debug] dism");
        }
        else if constexpr (std::is_same_v<T, DeCode::CHAMBER>) {
            execute_chamber(cmd);
            logger.log_to("[debug] chamber");
        }
        else if constexpr (std::is_same_v<T, DeCode::REPEAT>) {
            execute_repeat(cmd);
            logger.log_to("[debug] repeat");
        }
        else if constexpr (std::is_same_v<T, DeCode::ROUND>) {
            execute_round(cmd);
            logger.log_to("[debug] round");
        }
        else {
            current_idx++;
            logger.log_to("[debug] unknown command");
        }
    }, commands[current_idx]);
}

void IK_prep::load_presets(){
    logger.log_to("[info]load presets used");

    l1 = stof(usr_manager.loaded_preset[0]);
    l2 = stof(usr_manager.loaded_preset[1]);
    l3 = stof(usr_manager.loaded_preset[2]);
    l4 = stof(usr_manager.loaded_preset[3]);
    l5 = stof(usr_manager.loaded_preset[4]);
    l6 = stof(usr_manager.loaded_preset[5]);

    product = usr_manager.loaded_preset[6];

    a1speed = stof(usr_manager.loaded_preset[7]);
    a2speed = stof(usr_manager.loaded_preset[8]);
    a3speed = stof(usr_manager.loaded_preset[9]);
    a4speed = stof(usr_manager.loaded_preset[10]);
    a5speed = stof(usr_manager.loaded_preset[11]);
    a6speed = stof(usr_manager.loaded_preset[12]);

    a1acc= stof(usr_manager.loaded_preset[13]);
    a2acc= stof(usr_manager.loaded_preset[14]);
    a3acc= stof(usr_manager.loaded_preset[15]);
    a4acc= stof(usr_manager.loaded_preset[16]);
    a5acc= stof(usr_manager.loaded_preset[17]);
    a6acc= stof(usr_manager.loaded_preset[18]);

    a1decc= stof(usr_manager.loaded_preset[19]);
    a2decc= stof(usr_manager.loaded_preset[20]);
    a3decc= stof(usr_manager.loaded_preset[21]);
    a4decc= stof(usr_manager.loaded_preset[22]);
    a5decc= stof(usr_manager.loaded_preset[23]);
    a6decc= stof(usr_manager.loaded_preset[24]);

    a1ms= stof(usr_manager.loaded_preset[25]);
    a2ms= stof(usr_manager.loaded_preset[26]);
    a3ms= stof(usr_manager.loaded_preset[27]);
    a4ms= stof(usr_manager.loaded_preset[28]);
    a5ms= stof(usr_manager.loaded_preset[29]);
    a6ms= stof(usr_manager.loaded_preset[30]);

    a1mina= stof(usr_manager.loaded_preset[31]);
    a2mina= stof(usr_manager.loaded_preset[32]);
    a3mina= stof(usr_manager.loaded_preset[33]);
    a4mina= stof(usr_manager.loaded_preset[34]);
    a5mina= stof(usr_manager.loaded_preset[35]);
    a6mina= stof(usr_manager.loaded_preset[36]);

    a1maxa= stof(usr_manager.loaded_preset[37]);
    a2maxa= stof(usr_manager.loaded_preset[38]);
    a3maxa= stof(usr_manager.loaded_preset[39]);
    a4maxa= stof(usr_manager.loaded_preset[40]);
    a5maxa= stof(usr_manager.loaded_preset[41]);
    a6maxa= stof(usr_manager.loaded_preset[42]);

    a1Δmax= stof(usr_manager.loaded_preset[43]);
    a2Δmax= stof(usr_manager.loaded_preset[44]);
    a3Δmax= stof(usr_manager.loaded_preset[45]);
    a4Δmax= stof(usr_manager.loaded_preset[46]);
    a5Δmax= stof(usr_manager.loaded_preset[47]);
    a6Δmax= stof(usr_manager.loaded_preset[48]);

    a1Δmin= stof(usr_manager.loaded_preset[49]);
    a2Δmin= stof(usr_manager.loaded_preset[50]);
    a3Δmin= stof(usr_manager.loaded_preset[51]);
    a4Δmin= stof(usr_manager.loaded_preset[52]);
    a5Δmin= stof(usr_manager.loaded_preset[53]);
    a6Δmin= stof(usr_manager.loaded_preset[54]);

    a1xof= stof(usr_manager.loaded_preset[55]);
    a2xof= stof(usr_manager.loaded_preset[56]);
    a3xof= stof(usr_manager.loaded_preset[57]);
    a4xof= stof(usr_manager.loaded_preset[58]);
    a5xof= stof(usr_manager.loaded_preset[59]);
    a6xof= stof(usr_manager.loaded_preset[60]);

    a1yof= stof(usr_manager.loaded_preset[61]);
    a2yof= stof(usr_manager.loaded_preset[62]);
    a3yof= stof(usr_manager.loaded_preset[63]);
    a4yof= stof(usr_manager.loaded_preset[64]);
    a5yof= stof(usr_manager.loaded_preset[65]);
    a6yof= stof(usr_manager.loaded_preset[66]);
    
    a1zof= stof(usr_manager.loaded_preset[67]);
    a2zof= stof(usr_manager.loaded_preset[68]);
    a3zof= stof(usr_manager.loaded_preset[69]);
    a4zof= stof(usr_manager.loaded_preset[70]);
    a5zof= stof(usr_manager.loaded_preset[71]);
    a6zof= stof(usr_manager.loaded_preset[72]);

    
    

}