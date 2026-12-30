#include "game/sAchievement.h"
#include "game/Unk008d5888.h"
#include "game/Unk008d58c8.h"
#include "game/classId.h"
#include "game/sIDTrofy.h"
#include "game/sSkill.h"

// Declared only: the file's static initialiser, which sets them, is not written.
extern template class MtSingleton<mercs::sAchievement>;
extern template class MtSingleton<mercs::sIDTrofy>;
extern template class MtSingleton<mercs::sSkill>;

namespace mercs {

extern const u32 DAT_0081211c[sAchievement::NUM]; // probably the messages of the achievements
extern const char DAT_008121e4[sAchievement::NUM];

void sAchievement::FUN_00495ad4(const Unk00495ad4* save) {
    for (u32 i = 0; i < NUM; i++) {
        unk26[i] = save->unlocked[i];
    }
    unk58 = save->unk34;
    unk70 = save->unk4C;
    unk74 = save->unk50;
    unk78 = save->unk54;
    unk7C = save->unk58;
    unk80 = save->unk5C;
    unk84 = save->unk60;
    unk88 = save->unk64;
    unk8C = save->unk68;
    for (u32 i = 0; i < 12; i++) {
        unk90[i] = save->unk6C[i];
    }
    for (u32 i = 0; i < 16; i++) {
        unk9C[i] = save->unk78[i];
    }
    unkAC[0] = save->unk88[0];
    unkAC[1] = save->unk88[1];
    unkAC[2] = save->unk88[2];
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 10; j++) {
            unkAF[i][j] = save->unk8B[i][j];
        }
    }
    unkFF = save->unkDB;
}

s8 sAchievement::FUN_00495c18(u32 no) {
    return no >= NUM ? 0 : unk26[no];
}

void sAchievement::FUN_00495c2c() {
    FUN_00495c34(44);
}

#ifdef NON_MATCHING
// The original holds the first read of sIDTrofy's pointer in another register.
void sAchievement::FUN_00495c34(u32 no) {
    if (!unk26[no]) {
        unk26[no] = 1;
        if (sIDTrofy::getInstance()) {
            sIDTrofy::getInstance()->unk18.push(no);
        }
        FUN_00497520();
    }
}
#endif

sAchievement::sAchievement() {
    vf18();
    unk100.FUN_005f22a8(0.0f, true);
}

MT_NEW_INSTANCE(sAchievement)

sAchievement::~sAchievement() {
}

void sAchievement::FUN_00496cfc() {
    unk18 = 1;
    unk19 = 1;
    unk1A = 1;
    unk1B = 1;
    unk1C = 1;
    unk20 = 0;
    unk24 = 0;
    unk25 = 0;
}

void sAchievement::FUN_00497398(Unk00495ad4* save) {
    for (u32 i = 0; i < NUM; i++) {
        save->unlocked[i] = unk26[i];
    }
    save->unk34 = unk58;
    save->unk4C = unk70;
    save->unk50 = unk74;
    save->unk54 = unk78;
    save->unk58 = unk7C;
    save->unk5C = unk80;
    save->unk60 = unk84;
    save->unk64 = unk88;
    save->unk68 = unk8C;
    for (u32 i = 0; i < 12; i++) {
        save->unk6C[i] = unk90[i];
    }
    for (u32 i = 0; i < 16; i++) {
        save->unk78[i] = unk9C[i];
    }
    save->unk88[0] = unkAC[0];
    save->unk88[1] = unkAC[1];
    save->unk88[2] = unkAC[2];
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 10; j++) {
            save->unk8B[i][j] = unkAF[i][j];
        }
    }
    save->unkDB = unkFF;
}

void sAchievement::FUN_004974dc(u32 num) {
    FUN_00495c34(31);
    unk8C++;
    if (num == 0) {
        num = unk8C;
    }
    if (num >= 50) {
        FUN_00495c34(49);
    }
}

void sAchievement::FUN_00497520() {
    if (!unk26[22]) {
        bool all = true;
        for (u32 i = 0; i < NUM; i++) {
            if (i != 22 && !unk26[i]) {
                all = false;
            }
        }
        if (all) {
            FUN_00495c34(22);
        }
    }
}

void sAchievement::FUN_00497584(u32 num) {
    if (num == 0) {
        num = unk88;
    }
    if (num >= 30) {
        FUN_00495c34(48);
    }
}

u32 sAchievement::FUN_004975a0(u32 no) {
    return no >= NUM ? 0 : DAT_0081211c[no];
}

u32 sAchievement::FUN_004975b8() {
    u32 num = 0;
    for (u32 i = 0; i < NUM; i++) {
        if (unk26[i]) {
            num++;
        }
    }
    return num;
}

void sAchievement::FUN_004975e0(u32 num) {
    unk70++;
    if (num == 0) {
        num = unk70;
    }
    if (num >= 1000) {
        FUN_00495c34(19);
    }
    if (num >= 53594) {
        FUN_00495c34(27);
    }
}

void sAchievement::FUN_00497630(u32 num) {
    if (num == 0) {
        num = unk80;
    }
    if (num >= 14) {
        FUN_00495c34(26);
    }
}

void sAchievement::FUN_0049764c() {
    FUN_00495c34(41);
}

void sAchievement::FUN_00497654(u32 num) {
    if (num >= 3) {
        FUN_00495c34(21);
    }
}

void sAchievement::FUN_00497668() {
    sSkill* skill = sSkill::getInstance();
    for (u32 i = 0; i < 30; i++) {
        if (i != 29 && (!skill->FUN_005ab16c(i) || skill->FUN_005ab128(i) < 2)) {
            return;
        }
    }
    FUN_00495c34(18);
}

void sAchievement::FUN_004976e0(u32 num) {
    unk7C++;
    if (num == 0) {
        num = unk7C;
    }
    if (num >= 20) {
        FUN_00495c34(25);
    }
}

void sAchievement::FUN_00497708(u32 num) {
    unk20++;
    if (num == 0) {
        num = unk20;
    }
    if (num >= 5) {
        FUN_00495c34(20);
    }
}

void sAchievement::FUN_00497730(u32 no, u32 type) {
    if (no >= 8) {
        return;
    }
    if (type >= 10) {
        if (type != 11) {
            return;
        }
        unkFF = 1;
    } else {
        unkAF[no][type] = 1;
        if (no >= 2 && no < 7 && type == 5) {
            unkAF[no][6] = 1;
        } else if (no >= 2 && no < 7 && type == 6) {
            unkAF[no][5] = 1;
        } else if (type == 8) {
            switch (no) {
                case 0:
                case 1:
                case 3:
                case 6:
                case 7:
                    unkAF[no][1] = 1;
                    break;
                case 2:
                case 4:
                case 5:
                    unkAF[no][2] = 1;
                    break;
            }
        }
        if (no == 2) {
            if (type == 0) {
                unkAF[2][9] = 1;
            } else if (type == 9) {
                unkAF[2][0] = 1;
            }
        } else if (no == 3) {
            if (type == 2) {
                unkAF[3][9] = 1;
            } else if (type == 9) {
                unkAF[3][2] = 1;
            }
        } else if (no == 4) {
            if (type == 0) {
                unkAF[4][9] = 1;
            } else if (type == 9) {
                unkAF[4][0] = 1;
            }
        } else if (no == 6) {
            if (type == 2) {
                unkAF[6][9] = 1;
            } else if (type == 9) {
                unkAF[6][2] = 1;
            }
        }
    }
    if (!isDone(no, 0, 10)) {
        return;
    }
    if (no == 7 && !unkFF) {
        return;
    }
    FUN_00495c34(40);
}

#ifdef NON_MATCHING
// The original works out the number of the flag in each branch; here once, ahead of the branch.
void sAchievement::FUN_00497894(u32 flags) {
    if (flags & 0x100) {
        s32 no = (flags & 0xf0) >> 4;
        if (no < 8) {
            unk9C[8 + no] = 1;
        }
    } else {
        s32 no = (flags & 0xf0) >> 4;
        if (no < 8) {
            unk9C[no] = 1;
        }
    }
    for (u32 i = 0; i < 16; i++) {
        if (!unk9C[i]) {
            return;
        }
    }
    FUN_00495c34(32);
}
#endif

void sAchievement::FUN_00497900(u32 num) {
    unk78++;
    if (num == 0) {
        num = unk78;
    }
    if (num >= 30) {
        FUN_00495c34(24);
    }
}

void sAchievement::FUN_00497928() {
    sSkill* skill = sSkill::getInstance();
    u32 num = 0;
    for (u32 i = 0; i < 30; i++) {
        if (skill->FUN_005ab16c(i)) {
            num++;
        }
    }
    if (num >= 15) {
        FUN_00495c34(17);
    }
}

void sAchievement::FUN_00497980() {
    FUN_00497398(&DAT_008d5888->unk1E8C);
}

void sAchievement::FUN_00497998(u32 id) {
    if (id == ID_MERCE_PUNISHER) {
        unkAC[0] = 1;
    } else if (id == ID_MERCE_PUNISHER_RED) {
        unkAC[1] = 1;
    } else if (id == ID_MERCE_GARRADOR) {
        unkAC[2] = 1;
    }
    if (unkAC[0] && unkAC[1] && unkAC[2]) {
        FUN_00495c34(43);
    }
}

void sAchievement::FUN_004979fc(u32 num) {
    unk74++;
    if (num == 0) {
        num = unk74;
    }
    if (num >= 50) {
        FUN_00495c34(23);
    }
}

void sAchievement::FUN_00497a24() {
    FUN_00495c34(39);
}

void sAchievement::FUN_00497a2c() {
    FUN_00495ad4(&DAT_008d5888->unk1E8C);
}

void sAchievement::FUN_00497a44() {
    if (DAT_008d58c8->isDone(0, 8)) {
        FUN_00495c34(28);
    }
}

void sAchievement::FUN_00497a7c() {
    FUN_00495c34(30);
}

void sAchievement::FUN_00497a84(u32 num) {
    unk84++;
    if (num == 0) {
        num = unk84;
    }
    if (num >= 100) {
        FUN_00495c34(36);
    }
}

void sAchievement::FUN_00497aac() {
    FUN_00495c34(42);
}

void sAchievement::FUN_00497ab4() {
    unk88++;
}

void sAchievement::FUN_00497f24(u32 num) {
    if (num >= 10) {
        FUN_00495c34(15);
    }
    if (num >= 15) {
        FUN_00495c34(16);
    }
}

void sAchievement::FUN_00497f5c() {
    if (DAT_008d58c8->isDone(0, 16)) {
        FUN_00495c34(29);
    }
}

void sAchievement::vf18() {
    for (u32 i = 0; i < NUM; i++) {
        unk26[i] = 0;
    }
    unk58.year = 0;
    unk58.month = 0;
    unk58.day = 0;
    unk58.hour = 0;
    unk58.minute = 0;
    unk58.second = 0;
    for (u32 i = 0; i < 12; i++) {
        unk90[i] = 0;
    }
    for (u32 i = 0; i < 16; i++) {
        unk9C[i] = 0;
    }
    unkAC[0] = 0;
    unkAC[1] = 0;
    unkAC[2] = 0;
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 10; j++) {
            unkAF[i][j] = 0;
        }
    }
    unkFF = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    unk8C = 0;
}

void sAchievement::vf1C() {
    unk100.FUN_005e5334();
    if (unk100.FUN_00715d6c()) {
        FUN_00497ac4();
        unk100.FUN_005f22a8(10.0f, true);
    }
}

s8 sAchievement::FUN_00498278(u32 no) {
    return no >= NUM ? 0 : DAT_008121e4[no];
}

} // namespace mercs
