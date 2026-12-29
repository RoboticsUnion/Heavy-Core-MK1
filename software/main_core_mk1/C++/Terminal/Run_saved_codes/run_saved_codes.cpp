#include "run_saved_codes.hpp"
#include "../Terminal-OUT/Terminal-OUT.hpp"
#include "../Terminal-IN/Terminal-IN.hpp"
#include "../Terminal/Login-Register-Presetloading/logging-system/logging-system.hpp"
#include "../Arm-logic/DialogiXMove_dekodierer/DialogiXMove_dekodierer.hpp"
#include "../ansi_color_chart/ansi_color_chart.hpp"
#include "../Arm-logic/Serial-Data-logic/Serial-conection/serial-conection.hpp"
#include "../Arm-logic/IK-logic/IK-prep/IK-prep.hpp"

#include "../Arm-logic/Serial-Data-logic/GUI-data-prep/GUI-data-prep.hpp"

#include "string"
#include "vector"

using namespace std;

bool run_saved_code_blk::run_saved_code_blk1(){

    vector<string> code_block = data_prep.code_save_slot_1;

    if(code_block.empty()){
        terminal_out.print_warning("SAVE_SLOT_EMPTY");
        logger.log_to("[WARNING] SAVE_SLOT_EMPTY");
        return false;
    }

    if(serial.check_serial_CON1() == false){
        terminal_out.print_warning("warning_CON1_ser_disc");
        logger.log_to("[WARNING] CON1 not conected");
        return false;
    }


    vector<DeCode::CommandResult> parsed;

    ik.load_block(de_code.DeCode_code_blk(code_block));

    return true;

}

bool run_saved_code_blk::run_saved_code_blk2(){

    vector<string> code_block = data_prep.code_save_slot_2;

    if(code_block.empty()){
        terminal_out.print_warning("SAVE_SLOT_EMPTY");
        logger.log_to("[WARNING] SAVE_SLOT_EMPTY");
        return false;
    }

    if(serial.check_serial_CON1() == false){
        terminal_out.print_warning("warning_CON1_ser_disc");
        logger.log_to("[WARNING] CON1 not conected");
        return false;
    }


    vector<DeCode::CommandResult> parsed;

    ik.load_block(de_code.DeCode_code_blk(code_block));

    return true;

}

bool run_saved_code_blk::run_saved_code_blk3(){

    vector<string> code_block = data_prep.code_save_slot_3;

    if(code_block.empty()){
        terminal_out.print_warning("SAVE_SLOT_EMPTY");
        logger.log_to("[WARNING] SAVE_SLOT_EMPTY");
        return false;
    }

    if(serial.check_serial_CON1() == false){
        terminal_out.print_warning("warning_CON1_ser_disc");
        logger.log_to("[WARNING] CON1 not conected");
        return false;
    }


    vector<DeCode::CommandResult> parsed;

    ik.load_block(de_code.DeCode_code_blk(code_block));

    return true;

}