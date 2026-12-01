#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <variant>

class DeCode {
    public:

        struct SET {
            std::string setting;
            int value;
        };

        struct HOME {
            int axis;
        };

        struct XSTOPX {};

        struct XENDX {};
        
        struct MOVE{
            double X;
            double Y;
            double Z;
            double Rx;
            double Ry;
            double Rz;

            //bool oldX = false;
            //bool oldY = false;
            //bool oldZ = false;
            //bool oldA = false;
            //bool oldB = false;
            //bool oldC = false;
        };

        struct ENAM
        {
            std::string mot_con_nbr;
        };

        struct DISM
        {
            std::string mot_con_nbr;
        };

        struct ENAC
        {
            std::string axis_con_nbr;
        };

        struct DISC
        {
            std::string axis_con_nbr;
        };

        struct CHAMBER
        {
            std::string part;
        };

        struct JOINT
        {
            int joint_nbr;
            double joint_angle;
        };

        struct REPEAT
        {
            double X;
            double Y;
            double Z;
            double Rx;
            double Ry;
            double Rz;

            int repeat_nbr;

            double changex;
            double changey;
            double changez;
        };

        struct ROUND
        {
            double radius;
            std::string dr;
            double radius_lenght;
        };

        struct STAND
        {
            double dellay;
        };

        struct MOVEREL
        {
            double X;
            double Y;
            double Z;
            double Rx;
            double Ry;
            double Rz;
        };

        struct functions{
            std::vector<MOVE> moves;
            std::vector<ENAM> enam;
            std::vector<DISM> dism;
            std::vector<ENAC> enac;
            std::vector<DISC> disc;
            std::vector<CHAMBER> chamber;
            std::vector<JOINT> joint;
            std::vector<REPEAT> repeat;
            std::vector<SET> set;
            std::vector<HOME> home;
            std::vector<XSTOPX> xstopx;
            std::vector<XENDX> xendx;
            std::vector<STAND> stand;
            std::vector<MOVEREL> moverel;
            std::vector<ROUND> rnd;
        };

        functions active_functions;

        using CommandResult = std::variant<
            std::monostate,
            MOVE,
            ENAM,
            ENAC,
            JOINT,
            DISM,
            DISC,
            REPEAT,
            CHAMBER,
            SET,
            HOME,
            XSTOPX,
            XENDX,
            ROUND,
            MOVEREL,
            STAND
        >;

        std::vector<CommandResult> DeCode_code_blk(std::vector<std::string> code_blk);
        std::vector<CommandResult> DeCode_code_line(std::string code_line);

    private:



};

extern DeCode de_code;