#pragma once

#include <vector>
#include <cstddef>
#include "../Arm-logic/DialogiXMove_dekodierer/DialogiXMove_dekodierer.hpp"

class IK_prep {
private:
    std::vector<DeCode::CommandResult> commands;
    size_t current_idx = 0;
    bool waiting_for_ok = false;

    
    void execute_move(const DeCode::MOVE& cmd);
    void execute_moverel(const DeCode::MOVEREL& cmd);
    void execute_joint(const DeCode::JOINT& cmd);
    void execute_stand(const DeCode::STAND& cmd);
    void execute_home(const DeCode::HOME& cmd);
    void execute_set(const DeCode::SET& cmd);
    void execute_xstopx(const DeCode::XSTOPX& cmd);
    void execute_xendx(const DeCode::XENDX& cmd);
    void execute_enam(const DeCode::ENAM& cmd);
    void execute_enac(const DeCode::ENAC& cmd);
    void execute_disc(const DeCode::DISC& cmd);
    void execute_dism(const DeCode::DISM& cmd);
    void execute_chamber(const DeCode::CHAMBER& cmd);
    void execute_repeat(const DeCode::REPEAT& cmd);
    void execute_round(const DeCode::ROUND& cmd);



public:
    IK_prep() = default;

    void load_block(const std::vector<DeCode::CommandResult>& parsed);

    void on_serial_ok();

    void update();

    bool is_finished() const;
};
