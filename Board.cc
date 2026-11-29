#include "Board.h"
#include "Square.h"
#include "CampusBuilding.h"
#include "Special.h"
#include "Residence.h"
#include "AthleticFacility.h"

using namespace std;

Board::Board(){
    //#1: Collect OSAP
    squares[0] = make_unique<CollectOSAP>(
        "Collect OSAP", // name
        1 // position
    );
    //#2: CH
    int tuition2[6] = {2, 10, 30, 90, 160, 250};
    squares[1] = make_unique<CampusBuilding>(
        "CH", // name
        2, // position
        40, // purchase cost
        "Heritage", // block
        50, // improvement cost
        tuition2 // tuition
    );
    //#3: SL
    squares[2] = make_unique<SL>(
        "SL", // name
        3 // position
    );
    //#4: HH
    int tuition4[6] = {4, 20, 60, 180, 320, 450};
    squares[3] = make_unique<CampusBuilding>(
        "HH", // name
        3, // position
        60, // purchase cost
        "Heritage", // block
        50, // improvement cost
        tuition4 // tuition
    );
    //#5: Tuition
    squares[4] = make_unique<Tuition>(
        "Tuition", // name
        5 // position
    );
    //#6: JF
    squares[5] = make_unique<Residence>(
        "JF", // name
        6, // position
        200 // purchase cost
    );
    //#7: LLB
    int tuition7[6] = {6, 30, 90, 270, 400, 550};
    squares[6] = make_unique<CampusBuilding>(
        "LLB", // name
        7, // position
        100, // purchase cost
        "Culture", // block
        50, // improvement cost
        tuition7 // tuition
    );
    //#8: Arts & Admin
    squares[7] = make_unique<AA>(
        "Arts & Admin", // name
        8 // position
    );
    //#9: DMG
    int tuition9[6] = {6, 30, 90, 270, 400, 550};
    squares[8] = make_unique<CampusBuilding>(
        "DMG", // name
        9, // position
        100, // purchase cost
        "Culture", // block
        50, // improvement cost
        tuition9 // tuition
    );
    //#10: ML
    int tuition10[6] = {8, 40, 100, 300, 450, 600};
    squares[9] = make_unique<CampusBuilding>(
        "ML", // name
        10, // position
        120, // purchase cost
        "Culture", // block
        50, // improvement cost
        tuition10 // tuition
    );
    //#11: Tims Line
    squares[10] = make_unique<TimsLine>(
        "Tims Line", // name
        11 // position
    );
    //#12: CF
    int tuition12[6] = {10, 50, 150, 450, 625, 750};
    squares[11] = make_unique<CampusBuilding>(
        "CF", // name
        12, // position
        140, // purchase cost
        "Outdoors", // block
        100, // improvement cost
        tuition12 // tuition
    );
    //#13: AQ
    squares[12] = make_unique<AthleticFacility>(
        "AQ", // name
        13, // position
        150 // purchase cost
    );
    //#14: UMG
    int tuition14[6] = {10, 50, 150, 450, 625, 750};
    squares[13] = make_unique<CampusBuilding>(
        "UMG", // name
        14, // position
        140, // purchase cost
        "Outdoors", // block
        100, // improvement cost
        tuition14 // tuition
    );
    //#15: BD
    int tuition15[6] = {12, 60, 180, 500, 700, 900};
    squares[14] = make_unique<CampusBuilding>(
        "BD", // name
        15, // position
        160, // purchase cost
        "Outdoors", // block
        100, // improvement cost
        tuition15 // tuition
    );
    //#16: HC
    squares[15] = make_unique<Residence>(
        "HC", // name
        16, // position
        200 // purchase cost
    );
    //#17: HW
    int tuition17[6] = {14, 70, 200, 550, 750, 950};
    squares[16] = make_unique<CampusBuilding>(
        "HW", // name
        17, // position
        180, // purchase cost
        "Core", // block
        100, // improvement cost
        tuition17 // tuition
    );
    //#18: SL
    squares[17] = make_unique<SL>(
        "SL", // name
        18 // position
    );
    //#19: BV
    int tuition19[6] = {14, 70, 200, 550, 750, 950};
    squares[18] = make_unique<CampusBuilding>(
        "BV", // name
        19, // position
        180, // purchase cost
        "Core", // block
        100, // improvement cost
        tuition19 // tuition
    );
    //#20: AC
    int tuition20[6] = {16, 80, 220, 600, 800, 1000};
    squares[19] = make_unique<CampusBuilding>(
        "AC", // name
        20, // position
        200, // purchase cost
        "Core", // block
        100, // improvement cost
        tuition20 // tuition
    );
    //#21: Raccoon Raid
    squares[20] = make_unique<RaccoonRaid>(
        "Raccoon Raid", // name
        21 // position
    );
    //#22: IC
    int tuition22[6] = {18, 90, 250, 700, 875, 1050};
    squares[21] = make_unique<CampusBuilding>(
        "IC", // name
        22, // position
        220, // purchase cost
        "Learning", // block
        150, // improvement cost
        tuition22 // tuition
    );
    //#23: Arts & Admin
    squares[22] = make_unique<AA>(
        "Arts & Admin", // name
        23 // position
    );
    //#24: HL
    int tuition24[6] = {18, 90, 250, 700, 875, 1050};
    squares[23] = make_unique<CampusBuilding>(
        "HL", // name
        24, // position
        220, // purchase cost
        "Learning", // block
        150, // improvement cost
        tuition24 // tuition
    );
    //#25: IA
    int tuition25[6] = {20, 100, 300, 750, 925, 1100};
    squares[24] = make_unique<CampusBuilding>(
        "IA", // name
        25, // position
        240, // purchase cost
        "Learning", // block
        150, // improvement cost
        tuition25 // tuition
    );
    //#26: ASP
    squares[25] = make_unique<Residence>(
        "ASP", // name
        26, // position
        200 // purchase cost
    );
    //#27: EV
    int tuition27[6] = {22, 110, 330, 800, 975, 1150};
    squares[26] = make_unique<CampusBuilding>(
        "EV", // name
        27, // position
        260, // purchase cost
        "North", // block
        150, // improvement cost
        tuition27 // tuition
    );
    //#28: SY
    int tuition28[6] = {22, 110, 330, 800, 975, 1150};
    squares[27] = make_unique<CampusBuilding>(
        "SY", // name
        28, // position
        260, // purchase cost
        "North", // block
        150, // improvement cost
        tuition28 // tuition
    );
    //#29: TC
    squares[28] = make_unique<AthleticFacility>(
        "TC", // name
        29, // position
        150 // purchase cost
    );
    //#30: ETP
    int tuition30[6] = {24, 120, 360, 850, 1025, 1200};
    squares[29] = make_unique<CampusBuilding>(
        "ETP", // name
        30, // position
        280, // purchase cost
        "North", // block
        150, // improvement cost
        tuition30 // tuition
    );
    //#31: Go To Tims
    squares[30] = make_unique<GoToTims>(
        "Go To Tims", // name
        31 // position
    );
    //#32: IH
    int tuition32[6] = {26, 130, 390, 900, 1100, 1275};
    squares[31] = make_unique<CampusBuilding>(
        "IH", // name
        32, // position
        300, // purchase cost
        "Community", // block
        200, // improvement cost
        tuition32 // tuition
    );
    //#33: KW
    int tuition33[6] = {26, 130, 390, 900, 1100, 1275};
    squares[32] = make_unique<CampusBuilding>(
        "KW", // name
        33, // position
        300, // purchase cost
        "Community", // block
        200, // improvement cost
        tuition33 // tuition
    );
    //#34: SL
    squares[33] = make_unique<SL>(
        "SL", // name
        34 // position
    );
    //#35: AM
    int tuition35[6] = {28, 150, 450, 1000, 1200, 1400};
    squares[34] = make_unique<CampusBuilding>(
        "AM", // name
        35, // position
        320, // purchase cost
        "Community", // block
        200, // improvement cost
        tuition35 // tuition
    );
    //#36: KOA
    squares[35] = make_unique<Residence>(
        "KOA", // name
        36, // position
        200 // purchase cost
    );
    //#37: Arts & Admin
    squares[36] = make_unique<AA>(
        "Arts & Admin", // name
        37 // position
    );
    //#38: SW
    int tuition38[6] = {35, 175, 500, 1100, 1300, 1500};
    squares[37] = make_unique<CampusBuilding>(
        "SW", // name
        38, // position
        350, // purchase cost
        "Flagship", // block
        200, // improvement cost
        tuition38 // tuition
    );
    //#39: Co-op Fee
    squares[38] = make_unique<CoopFee>(
        "Co-op Fee", // name
        39 // position
    );
    //#40: MP
    int tuition40[6] = {50, 200, 600, 1400, 1700, 2000};
    squares[39] = make_unique<CampusBuilding>(
        "MP", // name
        40, // position
        400, // purchase cost
        "Flagship", // block
        200, // improvement cost
        tuition40 // tuition
    );
}

Board::~Board(){}

Square *Board::findSquare(const string &name) const{
    for(int i = 0; i < 40; ++i){
        if(squares[i] != nullptr){
            if(squares[i]->getName() == name){
                return squares[i].get();
            }
        }
    }
    return nullptr;
}

Square *Board::getSquare(int position) const{
    if(position < 0 || position >= 40){
        return nullptr;
    }
    return squares[position].get();
}