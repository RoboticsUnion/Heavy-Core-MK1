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

    void load_presets();

    bool is_finished() const;

    // find refferences at usr_manager.cpp

    float l1;
    float l2;
    float l3;
    float l4;
    float l5;
    float l6;

    string product;

    float a1speed;
    float a2speed;
    float a3speed;
    float a4speed;
    float a5speed;
    float a6speed;

    float a1acc;
    float a2acc;
    float a3acc;
    float a4acc;
    float a5acc;
    float a6acc;

    float a1decc;
    float a2decc;
    float a3decc;
    float a4decc;
    float a5decc;
    float a6decc;

    float a1ms;
    float a2ms;
    float a3ms;
    float a4ms;
    float a5ms;
    float a6ms;

    float a1mina;
    float a2mina;
    float a3mina;
    float a4mina;
    float a5mina;
    float a6mina;

    float a1maxa;
    float a2maxa;
    float a3maxa;
    float a4maxa;
    float a5maxa;
    float a6maxa;

    float a1Δmax;
    float a2Δmax;
    float a3Δmax;
    float a4Δmax;
    float a5Δmax;
    float a6Δmax;

    float a1Δmin;
    float a2Δmin;
    float a3Δmin;
    float a4Δmin;
    float a5Δmin;
    float a6Δmin;

    float a1xof;
    float a2xof;
    float a3xof;
    float a4xof;
    float a5xof;
    float a6xof;

    float a1yof;
    float a2yof;
    float a3yof;
    float a4yof;
    float a5yof;
    float a6yof;
    
    float a1zof;
    float a2zof;
    float a3zof;
    float a4zof;
    float a5zof;
    float a6zof;


    
};

extern IK_prep ik_prep;