#include "IK-calculations.hpp"
#include "IK-prep/IK-prep.hpp"

#include "../../Serial-Data-logic/Serial-conection/serial-conection.hpp"
#include "../../Serial-Data-logic/Data-send-back/Data-send-back.hpp"
#include "../../../ansi_color_chart/ansi_color_chart.hpp"
#include "../../../Terminal/Terminal-OUT/Terminal-OUT.hpp"
#include "../../../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../Arm-logic/Serial-Data-logic/read-serial-con1-2/read-serial-con1-2.hpp"
#include "../Terminal/Login-Register-Presetloading/usr-manager/usr-manager.hpp"

#include <windows.h>
#include <cmath>

using namespace std;

namespace {
    // Maximale Wartezeit auf die Antwort; muss laenger sein als die laengste Bewegung.
    constexpr ULONGLONG reply_timeout_ms = 30000;

    bool not_implemented(const string& name) {
        terminal_out.print_error("NOT_IMPLEMENTET_IK");
        return false;
    }

    bool check_logged_user(){
        if(usr_manager.loaded_user.empty()){
            terminal_out.print_error("NO_USER_LOGGED_IN");
            logger.log_to("[ERROR] NO user logged in");
            return false;
        }

        const auto& cfg = usr_manager.config;
        const double L2 = cfg.standard_l2_length;
        const double L3 = cfg.standard_l3_length + cfg.standard_l4_length;
        if (L2 <= 0 || L3 <= 0) {
            terminal_out.print_error("PRESET_SUSPEKT");
            logger.log_to("[ERROR] Suspek preset");
            return false;
        }

        return true;
    }
}

bool ik_calc::send(const string& content) {
    if (!serial.check_serial_CON1()){
        terminal_out.print_error("!WRITING_CON1");
        logger.log_to("[ERROR] CON1 not connencted");
        return false;
    }

    PurgeComm(serial.m_hSerialCON1, PURGE_RXCLEAR);
    data_rd_b.current_line.clear();

    if (!data_send.send_data_back_CON1(content + "\n")) return false;

    while (true) {
        const string reply = data_rd_b.read_data_back_line_CON1();
        if (reply == "OK") return true;
        if (reply == "ERR"){
            terminal_out.print_error("CON1_RETURNED_ERROR");
            terminal_out.terminal_custom_output("ERROR ->" + content, ansi_color_chart::red);
            logger.log_to("[ERROR] transmitting ERROR ->" + content);
            return false;
        }
        if (reply.empty()) {
            terminal_out.print_error("CON1_NO_RETURN_EMPTY");
            terminal_out.terminal_custom_output("ERROR ->" + content, ansi_color_chart::red);
            logger.log_to("[ERROR] return from controler 1 was empty");
            return false;
        }
    }
}

bool IK_prep::execute_move(const DeCode::MOVE& cmd) { // Was written by AI
    const auto& cfg = usr_manager.config;

    // load config data
    const double d1 = cfg.standard_l1_length;
    const double a1 = cfg.axis_1_x_offset;
    const double L2 = cfg.standard_l2_length;
    const double L3 = cfg.standard_l3_length + cfg.standard_l4_length;
    const double d6 = cfg.standard_l5_length + cfg.standard_l6_length;
    const double D = std::acos(-1.0) / 180.0;

    if (!check_logged_user()) return false;

    // R = Rz * Ry * Rx
    const double cx = cos(cmd.Rx*D), sx = sin(cmd.Rx*D), cy = cos(cmd.Ry*D),
                 sy = sin(cmd.Ry*D), cz = cos(cmd.Rz*D), sz = sin(cmd.Rz*D);
    const double R[3][3] = {
        {cz*cy, cz*sy*sx - sz*cx, cz*sy*cx + sz*sx},
        {sz*cy, sz*sy*sx + cz*cx, sz*sy*cx - cz*sx},
        {-sy,   cy*sx,            cy*cx}};

    // JOINT
    const double wx = cmd.X - d6*R[0][2], wy = cmd.Y - d6*R[1][2], wz = cmd.Z - d6*R[2][2];

    // Axis 1-3
    const double q1 = atan2(wy, wx);
    const double r = wx*cos(q1) + wy*sin(q1) - a1, h = wz - d1;
    const double c3 = (r*r + h*h - L2*L2 - L3*L3) / (2*L2*L3);
    if (std::fabs(c3) > 1.0){
        terminal_out.print_error("MOVE__POINT_NOT_REACHABLE");
        return false;
    } 
    const double q3 = acos(c3);
    const double q2 = atan2(r, h) - atan2(L3*sin(q3), L2 + L3*cos(q3));

    // Axis 4 - 6: M = R03^T * R
    const double c1 = cos(q1), s1 = sin(q1), c = cos(q2+q3), s = sin(q2+q3);
    const double T[3][3] = {{c1*c, s1*c, -s}, {-s1, c1, 0}, {c1*s, s1*s, c}};
    double M[3][3] = {};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++) M[i][j] += T[i][k]*R[k][j];

    const double s5 = std::hypot(M[0][2], M[1][2]);
    const double q5 = atan2(s5, M[2][2]);
    double q4 = 0, q6 = atan2(M[1][0], M[1][1]); // Singularitaet
    if (s5 > 1e-6) { q4 = atan2(M[1][2], M[0][2]); q6 = atan2(M[2][1], -M[2][0]); }

    // check joint
    const double q[6] = {q1/D, q2/D, q3/D, q4/D, q5/D, q6/D};
    const double limits[6][2] = {
        {cfg.axis_1_min_angle, cfg.axis_1_max_angle},
        {cfg.axis_2_min_angle, cfg.axis_2_max_angle},
        {cfg.axis_3_min_angle, cfg.axis_3_max_angle},
        {cfg.axis_4_min_angle, cfg.axis_4_max_angle},
        {cfg.axis_5_min_angle, cfg.axis_5_max_angle},
        {cfg.axis_6_min_angle, cfg.axis_6_max_angle}};
    for (int i = 0; i < 6; i++) {
        if (!(q[i] >= limits[i][0] && q[i] <= limits[i][1])) {
            terminal_out.terminal_custom_output("AXIS: " + to_string(i+1), ansi_color_chart::red);
            terminal_out.print_error("JOINT_OVER_LIMIT");
            return false;
        }
    }

    std::string line = "MOVE";
    for (int i = 0; i < 6; i++) line += " " + std::to_string(q[i]);
    if (!ik_calc::send(line)) return false;

    // MUST ADD LIVE UPDATE

    return true;
}

bool IK_prep::execute_moverel(const DeCode::MOVEREL&) {
    return not_implemented("MOVEREL");
}

bool IK_prep::execute_joint(const DeCode::JOINT& cmd) {
    return ik_calc::send("JOINT " + to_string(cmd.joint_nbr) + " " + to_string(cmd.joint_angle));
}

bool IK_prep::execute_stand(const DeCode::STAND&) {
    return not_implemented("STAND");
}

bool IK_prep::execute_home(const DeCode::HOME&) {
    return not_implemented("HOME");
}

bool IK_prep::execute_set(const DeCode::SET&) {
    return not_implemented("SET");
}

bool IK_prep::execute_xstopx(const DeCode::XSTOPX&) {
    return not_implemented("XSTOPX");
}

bool IK_prep::execute_xendx(const DeCode::XENDX&) {
    return not_implemented("XENDX");
}

bool IK_prep::execute_enam(const DeCode::ENAM&) {
    return not_implemented("ENAM");
}

bool IK_prep::execute_enac(const DeCode::ENAC&) {
    return not_implemented("ENAC");
}

bool IK_prep::execute_disc(const DeCode::DISC&) {
    return not_implemented("DISC");
}

bool IK_prep::execute_dism(const DeCode::DISM&) {
    return not_implemented("DISM");
}

bool IK_prep::execute_chamber(const DeCode::CHAMBER&) {
    return not_implemented("CHAMBER");
}

bool IK_prep::execute_repeat(const DeCode::REPEAT&) {
    return not_implemented("REPEAT");
}

bool IK_prep::execute_round(const DeCode::ROUND&) {
    return not_implemented("ROUND");
}
