#pragma once

#include <vector>
#include <cstddef>
#include "../Arm-logic/DialogiXMove_dekodierer/DialogiXMove_dekodierer.hpp"

class IK_prep {
private:
    std::vector<DeCode::CommandResult> commands;

    
    bool execute_move(const DeCode::MOVE& cmd);
    bool execute_moverel(const DeCode::MOVEREL& cmd);
    bool execute_joint(const DeCode::JOINT& cmd);
    bool execute_stand(const DeCode::STAND& cmd);
    bool execute_home(const DeCode::HOME& cmd);
    bool execute_set(const DeCode::SET& cmd);
    bool execute_xstopx(const DeCode::XSTOPX& cmd);
    bool execute_xendx(const DeCode::XENDX& cmd);
    bool execute_enam(const DeCode::ENAM& cmd);
    bool execute_enac(const DeCode::ENAC& cmd);
    bool execute_disc(const DeCode::DISC& cmd);
    bool execute_dism(const DeCode::DISM& cmd);
    bool execute_chamber(const DeCode::CHAMBER& cmd);
    bool execute_repeat(const DeCode::REPEAT& cmd);
    bool execute_round(const DeCode::ROUND& cmd);



public:
    IK_prep() = default;

    void load_block(const std::vector<DeCode::CommandResult>& parsed);

    // Arbeitet alle Befehle nacheinander ab, stoppt beim ersten Fehler.
    bool run();
};

extern IK_prep ik;
