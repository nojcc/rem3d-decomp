#include "game/sAchievement.h"
#include "game/Unk00611ad0.h"
#include "game/Unk008d5888.h"
#include "game/Unk008d58c8.h"
#include "game/classId.h"
#include "game/sDuoManager.h"
#include "game/sIDTrofy.h"
#include "game/sMission.h"
#include "game/sSkill.h"

// Declared only: the file's static initialiser, which sets them, is not written.
extern template class MtSingleton<mercs::sAchievement>;
extern template class MtSingleton<mercs::sIDTrofy>;
extern template class MtSingleton<mercs::sMission>;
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

// Whether a rank is one of the first num; -1 is no rank. The name is ours.
static inline bool isWithin(s32 rank, s32 num) {
    return rank != -1 && rank < num;
}

// Takes one stage's ranks into the three checks of FUN_00496d28. The name is ours.
static inline void checkStage(Unk008d5888& save, s32 group, s32 no, bool& all4, bool& all3, bool& all0) {
    s32 a = save.FUN_004e763c(0, group, no);
    s32 b = save.FUN_004e763c(1, group, no);
    if (!isWithin(a, 4) && !isWithin(b, 4)) {
        all4 = false;
    }
    if (!isWithin(a, 3) && !isWithin(b, 3)) {
        all3 = false;
    }
    if (a != 0 && b != 0) {
        all0 = false;
    }
}

void sAchievement::FUN_00496d28() {
    Unk008d5888& save = *Unk008d5888::getInstance();
    s32 id = sMission::getInstance()->mMissionID;
    s32 group = FUN_005d9ccc(id);
    s32 no = FUN_005d9cd8(id);
    s32 rank = sMission::getInstance()->FUN_00714768(sMission::getInstance()->getScore(), FUN_004bbb90());
    bool all3 = true;
    bool all0 = true;
    bool all4 = true;
    for (u32 i = 0; i < 3; i++) {
        checkStage(save, 0, i, all4, all3, all0);
    }
    if (all4) {
        FUN_00495c34(0);
    }
    all4 = true;
    for (u32 i = 0; i < 3; i++) {
        checkStage(save, 1, i, all4, all3, all0);
    }
    if (all4) {
        FUN_00495c34(1);
    }
    all4 = true;
    for (u32 i = 0; i < 5; i++) {
        checkStage(save, 2, i, all4, all3, all0);
    }
    if (all4) {
        FUN_00495c34(2);
    }
    all4 = true;
    for (u32 i = 0; i < 5; i++) {
        checkStage(save, 3, i, all4, all3, all0);
    }
    if (all4) {
        FUN_00495c34(3);
    }
    all4 = true;
    for (u32 i = 0; i < 5; i++) {
        checkStage(save, 4, i, all4, all3, all0);
    }
    if (all4) {
        FUN_00495c34(4);
    }
    all4 = true;
    for (u32 i = 0; i < 9; i++) {
        checkStage(save, 5, i, all4, all3, all0);
    }
    if (all4) {
        FUN_00495c34(5);
    }
    if (all3) {
        FUN_00495c34(6);
    }
    if (all0) {
        FUN_00495c34(7);
    }
    if (FUN_004bbb90() && rank >= 0 && rank <= 3) {
        FUN_00495c34(8);
    }
    if (FUN_004bbb90() && rank == 0) {
        FUN_00495c34(9);
    }
    if (rank >= 0 && rank <= 3) {
        if (unk18 && group >= 3) {
            FUN_00495c34(11);
        }
        if (unk1A && (no || group)) {
            FUN_00495c34(37);
        }
        if (unk1B && group >= 3) {
            FUN_00495c34(46);
        }
        if (unk1C) {
            FUN_00495c34(47);
        }
        u32 num = sMission::getInstance()->unk90;
        if (group >= 3) {
            if (num >= 50) {
                FUN_00495c34(12);
            }
            if (num >= 100) {
                FUN_00495c34(13);
            }
        }
        if (unk19 && num) {
            FUN_00495c34(14);
        }
        if (group >= 3 && rank <= 2) {
            cSkillPack pack = sSkill::getInstance()->unk184;
            if (pack.FUN_007113a4(0) == -1 && pack.FUN_007113a4(1) == -1 && pack.FUN_007113a4(2) == -1) {
                FUN_00495c34(45);
            }
        }
    }
    if (sMission::getInstance()->getTime() > 0.0f && unk25 && group >= 3) {
        FUN_00495c34(10);
    }
    u32 kills = sMission::getInstance()->unk114;
    sAchievement::getInstance()->FUN_00497f24(kills);
    FUN_00497520();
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
    FUN_00497398(&Unk008d5888::getInstance()->unk1E8C);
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
    FUN_00495ad4(&Unk008d5888::getInstance()->unk1E8C);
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

void sAchievement::FUN_00497ac4() {
    Unk00611ad0 now;
    if (now.getYear() == unk58.year && now.getMonth() == unk58.month && now.getDay() == unk58.day) {
        return;
    }
    // Whether today follows the last day that was counted.
    bool follows = true;
    if (now.getYear() != unk58.year) {
        if (!(now.getYear() == unk58.year + 1 && unk58.month == 12 && unk58.day == 31 && now.getMonth() == 1 &&
              now.getDay() == 1)) {
            follows = false;
        }
    } else if (now.getMonth() != unk58.month) {
        if (now.getMonth() != unk58.month + 1) {
            follows = false;
        } else {
            switch (unk58.month) {
                case 1:
                case 3:
                case 5:
                case 7:
                case 8:
                case 10:
                    if (!(unk58.day == 31 && now.getDay() == 1)) {
                        follows = false;
                    }
                    break;
                case 4:
                case 6:
                case 9:
                case 11:
                    if (!(unk58.day == 30 && now.getDay() == 1)) {
                        follows = false;
                    }
                    break;
                case 2:
                    if ((unk58.year % 4 == 0 && unk58.year % 100 != 0) || unk58.year % 400 == 0) {
                        if (!(unk58.day == 29 && now.getDay() == 1)) {
                            follows = false;
                        }
                    } else if (!(unk58.day == 28 && now.getDay() == 1)) {
                        follows = false;
                    }
                    break;
            }
        }
    } else if (now.getDay() != unk58.day && now.getDay() != unk58.day + 1) {
        follows = false;
    }
    if (follows) {
        unk80++;
    } else {
        unk80 = 1;
    }
    unk58.year = now.getYear();
    unk58.month = now.getMonth();
    unk58.day = now.getDay();
    unk58.hour = now.getHour();
    unk58.minute = now.getMinute();
    unk58.second = now.getSecond();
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

#ifdef NON_MATCHING
// The original compares neighbouring ids with the same result one by one; here they are compared together.
void sAchievement::FUN_00497f94(u32 id) {
    u32 no = 0;
    switch (id) {
        case 0x000:
            no = 0;
            break;
        case 0x001:
            no = 1;
            break;
        case 0x100:
            no = 1;
            break;
        case 0x101:
            no = 0;
            break;
        case 0x102:
            no = 4;
            break;
        case 0x200:
            no = 3;
            break;
        case 0x201:
            no = 2;
            break;
        case 0x202:
            no = 2;
            break;
        case 0x203:
            no = 1;
            break;
        case 0x204:
            no = 11;
            break;
        case 0x300:
            no = 6;
            break;
        case 0x301:
            no = 3;
            break;
        case 0x302:
            no = 10;
            break;
        case 0x304:
            no = 4;
            break;
        case 0x400:
            no = 8;
            break;
        case 0x401:
            no = 2;
            break;
        case 0x402:
            no = 4;
            break;
        case 0x403:
            no = 5;
            break;
        case 0x404:
            no = 11;
            break;
        case 0x500:
            no = 7;
            break;
        case 0x501:
            no = 2;
            break;
        case 0x502:
            no = 4;
            break;
        case 0x503:
            no = 9;
            break;
        case 0x504:
            no = 1;
            break;
        case 0x505:
            no = 11;
            break;
        case 0x506:
            no = 3;
            break;
        case 0x507:
            no = 5;
            break;
        case 0x508:
            no = 10;
            break;
    }
    unk90[no] = 1;
    for (u32 i = 0; i < 12; i++) {
        if (!unk90[i]) {
            return;
        }
    }
    FUN_00495c34(33);
}
#endif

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
