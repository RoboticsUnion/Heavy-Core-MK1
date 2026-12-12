#include "Terminal/Login-Register-Presetloading/usr-manager/usr-manager.hpp"
#include "IK-prep/IK-prep.hpp"

using namespace std;

IK_prep ik_prep;

void IK_prep::execute_move(const DeCode::MOVE& cmd){

    cmd.X;
    ik_prep.a1speed;

    

    waiting_for_ok = true;

}

void IK_prep::execute_moverel(const DeCode::MOVEREL& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_joint(const DeCode::JOINT& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_stand(const DeCode::STAND& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_home(const DeCode::HOME& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_set(const DeCode::SET& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_xstopx(const DeCode::XSTOPX& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_xendx(const DeCode::XENDX& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_enam(const DeCode::ENAM& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_enac(const DeCode::ENAC& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_disc(const DeCode::DISC& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_dism(const DeCode::DISM& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_chamber(const DeCode::CHAMBER& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_repeat(const DeCode::REPEAT& cmd){

    waiting_for_ok = true;

}
void IK_prep::execute_round(const DeCode::ROUND& cmd){

    waiting_for_ok = true;

}