#include "game/uGUI_CharacterSelectSub.h"
#include "engine/MtRect.h"
#include "engine/cGUIInstMessage.h"
#include "engine/rGUI.h"
#include "engine/sNetwork.h"
#include "engine/sPad.h"
#include "engine/sResource.h"
#include "engine/sUnit.h"
#include "game/Unk004bb1cc.h"
#include "game/Unk008d5888.h"
#include "game/Unk008d58c8.h"
#include "game/sBioGUI.h"
#include "game/sDuoManager.h"
#include "game/sMission.h"
#include "game/sSkill.h"
#include "game/sSoundManager.h"
#include "game/uGUI_CutIn.h"
#include "game/uGUI_MainMenuMain.h"
#include "game/uSaveDataManager.h"

#include <string.h>

// Declared only: the file's static initialiser, which sets them, is not written.
extern template class MtSingleton<mercs::sDuoManager>;
extern template class MtSingleton<mercs::sMission>;
extern template class MtSingleton<mercs::sSkill>;
extern template class MtSingleton<mercs::sSoundManager>;

namespace mercs {

extern const u8 DAT_00816be4[];  // by set of weapons, probably its price
extern MtPoint DAT_008e0228[8];  // where the marks on new characters go
extern MtPoint DAT_008e0268[9];  // on new sets of weapons
extern MtPoint DAT_008e02b0[30]; // on new skills

MT_NEW_INSTANCE(uGUI_CharacterSelectSub)

#ifdef NON_MATCHING
// The original's initialiser of this file also sets up what is not written here: a date of the network library and
// where the marks go.
uGUI_CharacterSelectSub::MyDTI uGUI_CharacterSelectSub::DTI("uGUI_CharacterSelectSub", dtiOf<uBioGUI>(),
                                                            sizeof(uGUI_CharacterSelectSub), 0, 0, 0, 1);
#endif

inline s32 uGUI_CharacterSelectSub::getSaveNo() const {
    s32 no = unk188;
    if (unk18C == 1) {
        no += 10;
    }
    return no;
}

inline void uGUI_CharacterSelectSub::releaseSaveData() {
    if (unk184) {
        unk184->vf3C();
        unk184 = 0;
    }
}

inline void uGUI_CharacterSelectSub::toggleCostume() {
    sSoundManager::getInstance()->FUN_005ab734(55, this);
    unk18C = unk18C != 1;
    FUN_004cf61c();
    FUN_004d0260();
    FUN_004cfa74();
}

inline void uGUI_CharacterSelectSub::toggleUnk18D() {
    if (unk18D == true) {
        unk18D = false;
        sSoundManager::getInstance()->FUN_005ab734(56, this);
    } else {
        if (DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
            unk18D = true;
            sSoundManager::getInstance()->FUN_005ab734(55, this);
        } else {
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            return;
        }
    }
    uGUI_MainMenuMain::getInstance()->FUN_004c99fc(unk18D == true ? 1 : 3);
}

inline void uGUI_CharacterSelectSub::backToSlots() {
    unk199 = true;
    unk194 = -1;
    FUN_004cfed4();
    FUN_004cfccc(true);
    unk198 = false;
    uGUI_MainMenuMain::getInstance()->FUN_004c92b0();
    switch (unk190) {
        case 0:
            uGUI_MainMenuMain::getInstance()->FUN_004c9160(4);
            break;
        case 1:
            uGUI_MainMenuMain::getInstance()->FUN_004c9160(7);
            break;
        case 2:
            uGUI_MainMenuMain::getInstance()->FUN_004c9160(10);
            break;
    }
}

inline bool uGUI_CharacterSelectSub::isLost(const MtNetObject::Fatal& error) {
    return (error.mNo == static_cast<s32>(0x80000012) && error.mNative == static_cast<s32>(0xc9411002)) ||
           (error.mNo == static_cast<s32>(0x80000032) && error.mNative == static_cast<s32>(0x80000000)) ||
           (error.mCause == 0x100 && error.mNative == 0x200);
}

uGUI_CharacterSelectSub::uGUI_CharacterSelectSub() : uBioGUI(false), unk184(0) {
}

uGUI_CharacterSelectSub::~uGUI_CharacterSelectSub() {
    releaseSaveData();
}

void uGUI_CharacterSelectSub::vf10(MtPropertyList* list) {
    uGUI::vf10(list);
}

void uGUI_CharacterSelectSub::vf2C(cDraw* context) {
    uBioGUI::vf2C(context);
}

// The original compares with a null member pointer that it keeps at the end of its constant data; here the test is
// against a constant. 45 words against 54.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::vf20() {
    if (mFunc != &uGUI_CharacterSelectSub::FUN_004ccb4c && mFunc != &uGUI_CharacterSelectSub::FUN_004ce060 &&
        mFunc != &uGUI_CharacterSelectSub::FUN_004ce0f4) {
        uBioGUI::vf20();
        FUN_004ccc60();
        if (mFunc) {
            (this->*mFunc)();
        }
    } else if (mFunc != 0) {
        (this->*mFunc)();
    }
}
#endif

// The original's constant data begins with one more zero word than this gives, so what it takes a member pointer
// from is 4 further on, and it keeps the null pointer it stores in mFunc in a register for the tests of setFunc,
// where this reads mFunc again. 289 words against 290, 119 differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::vf7C(Unk006f0994* step, Unk006f0994* previous) {
    mFunc = 0;
    switch (step->unk0) {
        case 2:
            unk1C9 = 1;
            vf64(false);
            break;
        case 3:
        case 15:
        case 16:
            FUN_004d1fdc(1, 0);
            unk180 = 1;
            if (unk188 == -1) {
                s8 chara = Unk008d5888::getInstance()->FUN_004e8a48();
                unk18C = FUN_004bb8c0(&chara, chara);
                unk188 = chara;
            }
            unk18D = false;
            for (s32 i = 0; i < 2; i++) {
                for (s32 j = 0; j < 8; j++) {
                    s8 chara = j + i * 10;
                    unk1D5[i][j] = Unk008d5888::getInstance()->FUN_004e74a0(chara);
                    Unk008d5888::getInstance()->FUN_004e745c(chara);
                }
            }
            FUN_004cf61c();
            FUN_004cfa74();
            FUN_004d0260();
            if (uGUI_MainMenuMain::getInstance()->FUN_004c8a48() != 1) {
                uGUI_MainMenuMain::getInstance()->FUN_004c8898(1);
            }
            break;
        case 5: {
            FUN_004ce8fc();
            FUN_004d1fdc(2, 0);
            unk180 = 3;
            unk190 = 0;
            unk194 = -1;
            unk198 = false;
            unk199 = true;
            FUN_004cfccc(true);
            FUN_004cfed4();
            s8 chara = FUN_004bb73c(unk188, unk18C);
            for (s32 i = 0; i < 3; i++) {
                FUN_004d0160(i, FUN_004bb868(chara, i));
            }
            uGUI_MainMenuMain::getInstance()->FUN_004c8898(2);
            break;
        }
        case 8: {
            FUN_004ce988();
            FUN_004d1fdc(3, 0);
            unk1B8 = Unk008d5888::getInstance()->FUN_004e710c(getSaveNo());
            if (unk1B8 < 0 || unk1B8 >= 9) {
                unk1B8 = 0;
            }
            uGUI_MainMenuMain::getInstance()->FUN_004c932c(unk1B8);
            FUN_004ceb10();
            uGUI_MainMenuMain::getInstance()->FUN_004c8898(3);
            break;
        }
        case 10:
            setFunc(&uGUI_CharacterSelectSub::FUN_004ce1dc);
            uGUI_MainMenuMain::getInstance()->unk18B = 0;
            break;
        case 11:
            setFunc(&uGUI_CharacterSelectSub::FUN_004ccee8);
            uGUI_MainMenuMain::getInstance()->unk18B = 0;
            for (s32 i = 0; i < 30; i++) {
                s8 skill = i;
                if (Unk008d5888::getInstance()->FUN_004e6fa4(skill)) {
                    Unk008d5888::getInstance()->FUN_004e6ee8(skill);
                    FUN_004d1f64(unk22C[i], true);
                } else {
                    FUN_004d1f64(unk22C[i], false);
                }
            }
            break;
        case 14:
            setFunc(&uGUI_CharacterSelectSub::FUN_004cdb00);
            unk180 = 5;
            uGUI_MainMenuMain::getInstance()->unk18B = 0;
            for (s32 i = 0; i <= 8; i++) {
                s8 weapons = i;
                if (Unk008d5888::getInstance()->FUN_004e71e4(weapons)) {
                    Unk008d5888::getInstance()->FUN_004e6f60(weapons);
                    FUN_004d1f64(unk208[i], true);
                } else {
                    FUN_004d1f64(unk208[i], false);
                }
            }
            break;
    }
}
#endif

// The original's constant data begins with one more zero word than this gives, so what it takes a member pointer
// from is 4 further on. It also keeps zero in a register from the start, so it uses one register more and puts error
// at sp instead of sp + 4. 124 of 162 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004ccc60() {
    if (!mFunc || mFunc == &uGUI_CharacterSelectSub::FUN_004ccb4c || mFunc == &uGUI_CharacterSelectSub::FUN_004ce0f4) {
        return;
    }
    if (!sDuoManager::getInstance()->unk1A || (unk184 && unk184->unk13E != 7) || unk1D4) {
        return;
    }
    sDuoManager* duo = sDuoManager::getInstance();
    sNetwork* network = sNetwork::getInstance();
    if (!network->mpSession) {
        return;
    }
    switch (network->FUN_0071d90c()) {
        case 7: {
            MtNetObject* service = network->unk2C;
            MtNetObject::Fatal error;
            if (!service || service->vf18()) {
                network->FUN_00692d1c(&error);
            } else {
                memset(&error, 0, sizeof(error));
            }
            if (isLost(error)) {
                if (duo->FUN_00714e44(&error)) {
                    unk1D0 = 840;
                } else {
                    unk1D0 = 0;
                    if (uGUI_CutIn::getInstance()->FUN_006f0b0c()) {
                        uGUI_CutIn::getInstance()->FUN_004ba9b8();
                    }
                }
            } else {
                unk1D0 = 0x325;
            }
            break;
        }
        case 6: {
            MtNetObject::Fatal error;
            network->FUN_00692d1c(&error);
            if (isLost(error)) {
                if (duo->FUN_00714e44(&error)) {
                    unk1D0 = 840;
                } else {
                    unk1D0 = 0;
                    if (uGUI_CutIn::getInstance()->FUN_006f0b0c()) {
                        uGUI_CutIn::getInstance()->FUN_004ba9b8();
                    }
                }
            } else {
                if (duo->FUN_00714e44(&error)) {
                    unk1D0 = 796;
                } else {
                    unk1D0 = 0;
                    if (uGUI_CutIn::getInstance()->FUN_006f0b0c()) {
                        uGUI_CutIn::getInstance()->FUN_004ba9b8();
                    }
                }
            }
            break;
        }
        default:
            return;
    }
    mFunc = &uGUI_CharacterSelectSub::FUN_004ce060;
}
#endif

// The original keeps the constants 0 and 1 in other registers and lays the cases of backToSlots' switch out in
// another order. 591 words against 590, 142 differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004ccee8() {
    if (!uGUI_CutIn::getInstance()->vfB0()) {
        return;
    }
    if (unk2A4) {
        if (!unk2A4->mpCurrent) {
            unk2A4 = 0;
            if (unk199 == true) {
                s32 mark = FUN_004cedd8(unk190);
                if (mark != -1) {
                    FUN_004d1fdc(mark, 0);
                }
                unk199 = false;
                FUN_004cfed4();
            } else {
                FUN_004d1fdc(FUN_004cedd8(unk194 + 3), 1);
                backToSlots();
            }
        }
        return;
    }
    if (uGUI_MainMenuMain::getInstance()->FUN_004c8a48() != 2) {
        return;
    }
    sPad* pad = sPad::getInstance();
    u32 trg = pad->mPad[0].mState.Trg;
    u32 rep = pad->mPad[0].mState.Rep;
    bool decide = false;
    bool remove = false;
    bool quiet = false;
    bool changed = false;
    if (trg & 0x1000000) {
        s32 no = FUN_004cef74(FUN_004d2044(true));
        if (no < 0) {
            return;
        }
        if (unk199 == true) {
            if (no >= 3) {
                return;
            }
            decide = true;
            if (unk190 != no) {
                unk190 = no;
                changed = true;
                quiet = true;
            }
        } else {
            if (no < 3) {
                return;
            }
            s32 skill = no - 3;
            if (!unk19A[skill]) {
                bool equipped = FUN_004bb318(FUN_004bb73c(unk188, unk18C), unk190) == skill;
                if (!sSkill::getInstance()->FUN_005ab16c(skill)) {
                    sSoundManager::getInstance()->FUN_005ab734(4, this);
                    uGUI_CutIn::getInstance()->FUN_004ba734(676, 3);
                    return;
                }
                if (equipped) {
                    remove = true;
                    decide = true;
                } else {
                    sSoundManager::getInstance()->FUN_005ab734(4, this);
                    return;
                }
            } else {
                decide = true;
                if (unk194 != skill) {
                    unk194 = skill;
                    changed = true;
                    quiet = true;
                }
            }
        }
    } else if (pad->mDecideButton & trg) {
        if (!unk199 && !unk19A[unk194]) {
            bool equipped = FUN_004bb318(FUN_004bb73c(unk188, unk18C), unk190) == unk194;
            if (!sSkill::getInstance()->FUN_005ab16c(unk194)) {
                sSoundManager::getInstance()->FUN_005ab734(4, this);
                uGUI_CutIn::getInstance()->FUN_004ba734(676, 3);
                return;
            }
            if (equipped) {
                remove = true;
            } else {
                sSoundManager::getInstance()->FUN_005ab734(4, this);
                return;
            }
        }
        decide = true;
    } else if ((pad->mCancelButton & trg) || uGUI_MainMenuMain::getInstance()->takeUnk18A()) {
        sSoundManager::getInstance()->FUN_005ab734(3, this);
        uGUI_MainMenuMain::getInstance()->FUN_004c99e4(2);
        if (unk199 == true) {
            unk180 = 0;
            FUN_004d1fdc(2, 1);
            uGUI_MainMenuMain::getInstance()->FUN_004c88d4(2, 1);
            s8 chara = FUN_004bb73c(unk188, unk18C);
            for (s32 i = 0; i < 3; i++) {
                uGUI_MainMenuMain::getInstance()->FUN_004c8f68(i, 0, FUN_004bb868(chara, i));
            }
            for (s32 i = 0; i < 30; i++) {
                FUN_004d1f64(unk22C[i], false);
            }
        } else {
            uGUI_MainMenuMain::getInstance()->unk18B = 0;
            backToSlots();
            s8 chara = FUN_004bb73c(unk188, unk18C);
            for (s32 i = 0; i < 3; i++) {
                uGUI_MainMenuMain::getInstance()->FUN_004c8f68(i, 0, FUN_004bb868(chara, i));
            }
        }
    } else if (rep & 0x10000000) {
        if (unk199 == true) {
            unk190--;
            if (unk190 < 0) {
                unk190 = 2;
            }
        } else {
            unk194 -= 6;
            if (unk194 < 0) {
                unk194 += 30;
            }
        }
        changed = true;
    } else if (rep & 0x40000000) {
        if (unk199 == true) {
            unk190++;
            if (unk190 >= 3) {
                unk190 = 0;
            }
        } else {
            unk194 += 6;
            if (unk194 >= 30) {
                unk194 -= 30;
            }
        }
        changed = true;
    } else {
        if (unk199) {
            return;
        }
        if (rep & 0x80000000) {
            unk194--;
            if (unk194 < 0) {
                unk194 += 30;
            }
        } else if (rep & 0x20000000) {
            unk194++;
            if (unk194 >= 30) {
                unk194 -= 30;
            }
        } else {
            return;
        }
        changed = true;
    }
    if (changed) {
        if (!quiet) {
            sSoundManager::getInstance()->FUN_005ab734(5, this);
        }
        if (unk199 == true) {
            FUN_004cfccc(true);
        } else {
            FUN_004cfed4();
        }
    }
    if (!decide) {
        return;
    }
    if (unk199 == true) {
        sSoundManager::getInstance()->FUN_005ab734(8, this);
        s8 chara = FUN_004bb73c(unk188, unk18C);
        s32 anim = FUN_004cf268(unk190);
        s32 mark = FUN_004cedd8(unk190);
        unk2A4 = static_cast<cGUIInstAnimControl*>(FUN_006f091c(anim, true));
        FUN_004d1fdc(mark, 2);
        unk194 = FUN_004bb318(chara, unk190);
        if (unk194 <= 0) {
            unk194 = 0;
        }
        for (s32 i = 0; i < 3; i++) {
            s32 base = unk190 == i ? 100 : 0;
            uGUI_MainMenuMain::getInstance()->FUN_004c8f68(i, base, FUN_004bb868(chara, i));
        }
        unk198 = true;
        switch (unk190) {
            case 0:
                uGUI_MainMenuMain::getInstance()->FUN_004c9160(2);
                break;
            case 1:
                uGUI_MainMenuMain::getInstance()->FUN_004c9160(5);
                break;
            case 2:
                uGUI_MainMenuMain::getInstance()->FUN_004c9160(8);
                break;
        }
    } else {
        s32 slot = unk190;
        s8 chara = FUN_004bb73c(unk188, unk18C);
        if (!remove) {
            sSoundManager::getInstance()->FUN_005ab734(19, this);
            Unk008d5888::getInstance()->FUN_004e77f8(chara, slot, unk194);
            s32 mark = FUN_004cedd8(unk194 + 3);
            s32 anim = FUN_004cf268(unk194 + 3);
            FUN_004d1fdc(mark, 2);
            unk2A4 = static_cast<cGUIInstAnimControl*>(FUN_006f091c(anim, true));
            FUN_004cfccc(false);
            switch (slot) {
                case 0:
                    uGUI_MainMenuMain::getInstance()->FUN_004c9160(3);
                    break;
                case 1:
                    uGUI_MainMenuMain::getInstance()->FUN_004c9160(6);
                    break;
                case 2:
                    uGUI_MainMenuMain::getInstance()->FUN_004c9160(9);
                    break;
            }
        } else {
            sSoundManager::getInstance()->FUN_005ab734(20, this);
            Unk008d5888::getInstance()->FUN_004e77f8(chara, slot, -1);
            FUN_004d1fdc(FUN_004cedd8(unk194 + 3), 1);
            backToSlots();
            unk198 = false;
            uGUI_MainMenuMain::getInstance()->FUN_004c92b0();
            switch (slot) {
                case 0:
                    uGUI_MainMenuMain::getInstance()->FUN_004c9160(4);
                    break;
                case 1:
                    uGUI_MainMenuMain::getInstance()->FUN_004c9160(7);
                    break;
                case 2:
                    uGUI_MainMenuMain::getInstance()->FUN_004c9160(10);
                    break;
            }
        }
        uGUI_MainMenuMain::getInstance()->FUN_004c9204();
        FUN_004ce8fc();
        uGUI_MainMenuMain::getInstance()->FUN_004c8f68(slot, 0, FUN_004bb868(chara, unk190));
    }
}
#endif

// The original has zero in r5 and the address of the cut-in's pointer in r6, the other way round here, and reads
// DAT_008d58c8 and sUnit's pointer before it sets the arguments of their calls. 181 words against 183, 43 differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004cd824() {
    switch (unk1BC) {
        case 0:
            return;
        case 1:
            if (!uGUI_CutIn::getInstance()->vfB0()) {
                return;
            }
            if (unk1B8 != 8 && !DAT_008d58c8->unk1C[FUN_004bba2c(unk1B8, 0)]) {
                break;
            }
            switch (DAT_00816be4[unk1B8]) {
                case 10:
                    uGUI_CutIn::getInstance()->FUN_004ba734(241, 10);
                    break;
                case 15:
                    uGUI_CutIn::getInstance()->FUN_004ba734(242, 10);
                    break;
                case 20:
                    uGUI_CutIn::getInstance()->FUN_004ba734(243, 10);
                    break;
            }
            unk1BC = 2;
            return;
        case 2:
            if (!uGUI_CutIn::getInstance()->vfB0()) {
                return;
            }
            uGUI_CutIn::getInstance()->FUN_004baf48(244);
            unk1BC = 3;
            return;
        case 3:
            if (!unk1D4 && uGUI_CutIn::getInstance()->FUN_006f5e40()) {
                unk1D4 = 1;
            }
            if (!uGUI_CutIn::getInstance()->vfB0()) {
                return;
            }
            if (static_cast<u8>(uGUI_CutIn::getInstance()->unk17C) == 1) {
                s32 result = sBioGUI::getInstance()->unk90.FUN_004ae820(DAT_00816be4[unk1B8]);
                if (result == -1) {
                    uGUI_CutIn::getInstance()->FUN_004ba734(247, 9);
                    unk1BC = 5;
                } else if (result == -2) {
                    uGUI_CutIn::getInstance()->FUN_004ba734(245, 9);
                    unk1BC = 4;
                    sSoundManager::getInstance()->FUN_005ab734(4, this);
                } else {
                    DAT_008d58c8->FUN_005ce3e0(FUN_004bbb10(unk1B8));
                    FUN_004ce988();
                    FUN_004ceb10();
                    unk184 = new (16) uSaveDataManager;
                    sUnit::mpInstance->FUN_0060abd4(17, unk184, 0);
                    unk184->FUN_004e854c(1);
                    unk1BC = 6;
                    sSoundManager::getInstance()->FUN_005ab734(65, this);
                }
                return;
            }
            break;
        case 4:
            if (!uGUI_CutIn::getInstance()->vfB0()) {
                return;
            }
            break;
        case 5:
            if (!uGUI_CutIn::getInstance()->vfB0()) {
                return;
            }
            break;
        case 6:
            if (unk184->unk13E != 7) {
                return;
            }
            releaseSaveData();
            break;
        default:
            return;
    }
    unk1BC = 0;
    unk1D4 = 0;
}
#endif

// The original keeps the address of the cut-in's pointer in a register where this keeps that of DAT_008d58c8, and
// where unk1B8 wraps from 12 its two stores share one str. 345 words against 344, 41 differ.
#ifdef NON_MATCHING
// The animation that takes a set of weapons. The name is ours.
static inline s32 getWeaponAnim(s32 no) {
    s32 result = -1;
    switch (no) {
        case 0:
            result = 272;
            break;
        case 1:
            result = 273;
            break;
        case 2:
            result = 274;
            break;
        case 3:
            result = 275;
            break;
        case 4:
            result = 276;
            break;
        case 5:
            result = 277;
            break;
        case 6:
            result = 278;
            break;
        case 7:
            result = 279;
            break;
        case 8:
            result = 280;
            break;
    }
    return result;
}

// The set of weapons at the touched instance, or -1. The name is ours.
static inline s32 getTouchedWeapons(s32 id) {
    s32 result = -1;
    switch (id) {
        case 240:
        case 256:
        case 272:
            result = 0;
            break;
        case 241:
        case 257:
        case 273:
            result = 1;
            break;
        case 242:
        case 258:
        case 274:
            result = 2;
            break;
        case 243:
        case 259:
        case 275:
            result = 3;
            break;
        case 244:
        case 260:
        case 276:
            result = 4;
            break;
        case 245:
        case 261:
        case 277:
            result = 5;
            break;
        case 246:
        case 262:
        case 278:
            result = 6;
            break;
        case 247:
        case 263:
        case 279:
            result = 7;
            break;
        case 248:
        case 264:
        case 280:
            result = 8;
            break;
    }
    return result;
}

void uGUI_CharacterSelectSub::FUN_004cdb00() {
    if (unk1BC != 0) {
        FUN_004cd824();
        return;
    }
    if (unk2A4) {
        if (!unk2A4->mpCurrent) {
            unk2A4 = 0;
            FUN_004d1fdc(FUN_004cf404(unk1B8), 1);
            unk180 = 0;
            FUN_004d1fdc(3, 1);
            uGUI_MainMenuMain::getInstance()->FUN_004c88d4(3, 1);
            for (s32 i = 0; i < 9; i++) {
                FUN_004d1f64(unk208[i], false);
            }
        }
        return;
    }
    if (uGUI_MainMenuMain::getInstance()->FUN_004c8a48() != 3) {
        return;
    }
    sPad* pad = sPad::getInstance();
    u32 trg = pad->mPad[0].mState.Trg;
    u32 rep = pad->mPad[0].mState.Rep;
    bool decide = false;
    bool quiet = false;
    bool changed = false;
    if (trg & 0x1000000) {
        s32 no = getTouchedWeapons(FUN_004d2044(true));
        if (no < 0) {
            return;
        }
        if (unk1C0[no]) {
            decide = true;
            unk1B8 = no;
            changed = true;
            quiet = true;
        } else if (!DAT_008d58c8->FUN_005ce368(no)) {
            unk1B8 = no;
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            uGUI_CutIn::getInstance()->FUN_004ba734(676, 3);
            unk1BC = 1;
            changed = true;
        } else {
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            return;
        }
    } else if (pad->mDecideButton & trg) {
        if (unk1C0[unk1B8]) {
            decide = true;
        } else if (!DAT_008d58c8->FUN_005ce368(unk1B8)) {
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            uGUI_CutIn::getInstance()->FUN_004ba734(676, 3);
            unk1BC = 1;
            return;
        } else {
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            return;
        }
    } else if ((pad->mCancelButton & trg) || uGUI_MainMenuMain::getInstance()->takeUnk18A()) {
        sSoundManager::getInstance()->FUN_005ab734(3, this);
        uGUI_MainMenuMain::getInstance()->FUN_004c99e4(2);
        unk180 = 0;
        FUN_004d1fdc(3, 1);
        uGUI_MainMenuMain::getInstance()->FUN_004c88d4(3, 1);
        for (s32 i = 0; i < 9; i++) {
            FUN_004d1f64(unk208[i], false);
        }
    } else if (rep & 0x10000000) {
        unk1B8 -= 4;
        if (unk1B8 < 0) {
            unk1B8 = 8;
        }
        changed = true;
    } else if (rep & 0x40000000) {
        unk1B8 += 4;
        if (unk1B8 >= 9) {
            if (unk1B8 == 12) {
                unk1B8 = 0;
            } else {
                unk1B8 = 8;
            }
        }
        changed = true;
    } else if (rep & 0x80000000) {
        unk1B8--;
        if (unk1B8 < 0) {
            unk1B8 = 8;
        }
        changed = true;
    } else if (rep & 0x20000000) {
        unk1B8++;
        if (unk1B8 >= 9) {
            unk1B8 = 0;
        }
        changed = true;
    } else {
        return;
    }
    if (changed) {
        if (!quiet) {
            sSoundManager::getInstance()->FUN_005ab734(5, this);
        }
        FUN_004ceb10();
    }
    if (decide) {
        sSoundManager::getInstance()->FUN_005ab734(19, this);
        Unk008d5888::getInstance()->FUN_004e7240(getSaveNo(), unk1B8);
        sMission::getInstance()->mWeaponSetNo[0] = unk1B8;
        uGUI_MainMenuMain::getInstance()->FUN_004c932c(unk1B8);
        uGUI_MainMenuMain::getInstance()->FUN_004c9204();
        s32 anim = getWeaponAnim(unk1B8);
        s32 mark = FUN_004cf404(unk1B8);
        unk2A4 = static_cast<cGUIInstAnimControl*>(FUN_006f091c(anim, true));
        FUN_004d1fdc(mark, 2);
    }
}
#endif

// The original's constant data begins with one more zero word than this gives, so what it takes a member pointer
// from is 4 further on. 1 of 37 words differs.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004ce060() {
    if (unk1D0 == 0) {
        mFunc = &uGUI_CharacterSelectSub::FUN_004ccb4c;
    } else if (!uGUI_CutIn::getInstance()->FUN_006f5f34()) {
        uGUI_CutIn::getInstance()->FUN_004ba734(unk1D0, 9);
        if (unk1D0 == 0x325) {
            uGUI_CutIn::getInstance()->unk17A = 1;
        }
        sSoundManager::getInstance()->FUN_005ab734(10, this);
        mFunc = &uGUI_CharacterSelectSub::FUN_004ccb4c;
    }
}
#endif

// The original's constant data begins with one more zero word than this gives, so what it takes a member pointer
// from is 4 further on. It also keeps zero in a register from the start, which gives the other values other
// registers. 29 of 69 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004ccb4c() {
    uGUI_MainMenuMain* menu = uGUI_MainMenuMain::getInstance();
    sDuoManager* duo = sDuoManager::getInstance();
    if (uGUI_CutIn::getInstance()->vfB0() && menu->unk17C != 0) {
        if (menu->unk17C == 2) {
            menu->FUN_004c9730();
            menu->FUN_004c88d4(1, 1);
            FUN_004d1a20(2);
            sDuoManager::getInstance()->FUN_005e2458();
            sDuoManager::getInstance()->unk1A = 0;
            sDuoManager::getInstance()->unk1B = 0;
        } else if (menu->unk17C != 4 && menu->unk17C != 3) {
            menu->FUN_004c9730();
            FUN_004d1a20(2);
            sDuoManager::getInstance()->FUN_005e2458();
            sDuoManager::getInstance()->unk1A = 0;
            sDuoManager::getInstance()->unk1B = 0;
        } else {
            s32 no = menu->unk17C == 4 ? 3 : 2;
            menu->FUN_004c9730();
            menu->FUN_004c88d4(no, 1);
            mFunc = &uGUI_CharacterSelectSub::FUN_004ce0f4;
            unk1CC = 0;
        }
    }
}
#endif

// The original puts the zero for unk1A and unk1B in a register before the call of FUN_005e2458, here after it. 7 of
// 58 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004ce0f4() {
    uGUI_MainMenuMain* menu = uGUI_MainMenuMain::getInstance();
    switch (unk1CC) {
        case 0:
            if (menu->FUN_004c8a48() == 0) {
                menu->FUN_004c8898(1);
                unk1CC++;
            }
            break;
        case 1:
            if (menu->unk17C == 2) {
                menu->FUN_004c88d4(1, 1);
                unk1CC++;
            }
            break;
        case 2:
            if (menu->unk17C == 1) {
                FUN_004d1a20(2);
                sDuoManager::getInstance()->FUN_005e2458();
                sDuoManager::getInstance()->unk1A = 0;
                sDuoManager::getInstance()->unk1B = 0;
                if (sNetwork::getInstance()->mService == 4) {
                    sDuoManager::getInstance()->FUN_005e14b4();
                }
            }
            break;
    }
}
#endif

// The character at the touched instance, or -1. The name is ours.
static inline s32 getTouchedChara(s32 id) {
    s32 no = -1;
    switch (id) {
        case 123:
        case 125:
        case 126:
            no = 0;
            break;
        case 231:
        case 249:
        case 265:
            no = 1;
            break;
        case 232:
        case 250:
        case 266:
            no = 2;
            break;
        case 235:
        case 251:
        case 267:
            no = 3;
            break;
        case 234:
        case 252:
        case 268:
            no = 4;
            break;
        case 237:
        case 253:
        case 269:
            no = 5;
            break;
        case 238:
        case 254:
        case 270:
            no = 6;
            break;
        case 239:
        case 255:
        case 271:
            no = 7;
            break;
    }
    return no;
}

// The animation that takes a character. The name is ours.
static inline s32 getCharaAnim(s32 no) {
    s32 result = -1;
    switch (no) {
        case 0:
            result = 126;
            break;
        case 1:
            result = 265;
            break;
        case 2:
            result = 266;
            break;
        case 3:
            result = 267;
            break;
        case 4:
            result = 268;
            break;
        case 5:
            result = 269;
            break;
        case 6:
            result = 270;
            break;
        case 7:
            result = 271;
            break;
    }
    return result;
}

void uGUI_CharacterSelectSub::FUN_004ce1dc() {
    if (!uGUI_CutIn::getInstance()->vfB0()) {
        return;
    }
    if (unk2A4) {
        if (!unk2A4->mpCurrent) {
            unk2A4 = 0;
            FUN_004d1fdc(FUN_004cfe64(unk188), 1);
            FUN_004d1fdc(1, 3);
        }
        return;
    }
    if (uGUI_MainMenuMain::getInstance()->FUN_004c8a48() != 1) {
        return;
    }
    sPad* pad = sPad::getInstance();
    u32 trg = pad->mPad[0].mState.Trg;
    u32 rep = pad->mPad[0].mState.Rep;
    bool decide = false;
    bool quiet = false;
    bool changed = false;
    bool costume = false;
    bool setting = false;
    if (trg & 0x1000000) {
        s32 id = FUN_004d2044(true);
        if (id == 285) {
            if (DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
                unk180 = 2;
                decide = true;
            } else {
                sSoundManager::getInstance()->FUN_005ab734(4, this);
                return;
            }
        } else if (id == 284) {
            if (DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
                unk180 = 4;
                decide = true;
            } else {
                sSoundManager::getInstance()->FUN_005ab734(4, this);
                return;
            }
        } else if (id == 282) {
            costume = true;
        } else if (id == 283) {
            setting = true;
        } else {
            s32 no = getTouchedChara(id);
            if (no < 0) {
                return;
            }
            if (!DAT_008d58c8->unk1C[FUN_004bba2c(no, unk18C)]) {
                sSoundManager::getInstance()->FUN_005ab734(4, this);
                uGUI_CutIn::getInstance()->FUN_004ba734(676, 3);
                return;
            }
            unk188 = no;
            decide = true;
            unk180 = 6;
            changed = true;
            quiet = true;
        }
    } else if (pad->mDecideButton & trg) {
        if (!DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            uGUI_CutIn::getInstance()->FUN_004ba734(676, 3);
            return;
        }
        unk180 = 6;
        decide = true;
    } else if ((pad->mCancelButton & trg) || uGUI_MainMenuMain::getInstance()->takeUnk18A()) {
        sSoundManager::getInstance()->FUN_005ab734(3, this);
        uGUI_MainMenuMain::getInstance()->FUN_004c99e4(2);
        unk188 = -1;
        unk1CA = 1;
        uGUI_MainMenuMain::getInstance()->FUN_004c9730();
        uGUI_MainMenuMain::getInstance()->FUN_004c88d4(1, 1);
        FUN_004d1fdc(1, 3);
        return;
    } else if (trg & 0x8000) {
        costume = true;
    } else if (trg & 0x1000) {
        setting = true;
    } else if (trg & 0x100) {
        if (!DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            return;
        }
        unk180 = 4;
        decide = true;
    } else if (trg & 0x200) {
        if (!DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
            sSoundManager::getInstance()->FUN_005ab734(4, this);
            return;
        }
        unk180 = 2;
        decide = true;
    } else {
        if (rep & 0x10000000) {
            unk188 -= 4;
            if (unk188 < 0) {
                unk188 += 8;
            }
            changed = true;
        } else if (rep & 0x40000000) {
            unk188 += 4;
            if (unk188 >= 8) {
                unk188 -= 8;
            }
            changed = true;
        } else if (rep & 0x80000000) {
            unk188--;
            if (unk188 < 0) {
                unk188 = 7;
            }
            changed = true;
        } else if (rep & 0x20000000) {
            unk188++;
            if (unk188 >= 8) {
                unk188 = 0;
            }
            changed = true;
        } else {
            return;
        }
    }
    if (costume) {
        toggleCostume();
        return;
    }
    if (setting) {
        toggleUnk18D();
        return;
    }
    if (changed) {
        if (!quiet) {
            sSoundManager::getInstance()->FUN_005ab734(5, this);
        }
        FUN_004cfa74();
        FUN_004d0260();
    }
    if (!decide) {
        return;
    }
    sSoundManager::getInstance()->FUN_005ab734(9, this);
    switch (unk180) {
        case 6: {
            Unk008d5888::getInstance()->FUN_004e7228(FUN_004bb73c(unk188, unk18C));
            uGUI_MainMenuMain::getInstance()->FUN_004c9204();
            uGUI_MainMenuMain::getInstance()->unk244->FUN_004ca250();
            s32 anim = getCharaAnim(unk188);
            s32 mark = FUN_004cfe64(unk188);
            unk2A4 = static_cast<cGUIInstAnimControl*>(FUN_006f091c(anim, true));
            FUN_004d1fdc(mark, 2);
            uGUI_MainMenuMain::getInstance()->FUN_004c88d4(1, 0);
            break;
        }
        case 2:
            FUN_004d1fdc(1, 1);
            uGUI_MainMenuMain::getInstance()->FUN_004c9714();
            break;
        case 4:
            FUN_004d1fdc(1, 2);
            uGUI_MainMenuMain::getInstance()->FUN_004c9714();
            break;
    }
    for (s32 i = 0; i < 8; i++) {
        FUN_004d1f64(unk1E8[i], false);
    }
}

void uGUI_CharacterSelectSub::FUN_004ce8fc() {
    memset(unk19A, 0, sizeof(unk19A));
    s8 chara = FUN_004bb73c(unk188, unk18C);
    for (s32 i = 0; i < 30; i++) {
        if (!FUN_004bb1cc(chara, i) && sSkill::getInstance()->FUN_005ab16c(i)) {
            unk19A[i] = 1;
        } else {
            unk19A[i] = 0;
        }
    }
}

// The original reaches unk18C and unk1C0 from this + 0x100 and puts the zero for the elements in r7 before the loop.
// 23 of 98 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004ce988() {
    s8 chara = unk188;
    if (!DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
        chara = -1;
    }
    memset(unk1C0, 0, sizeof(unk1C0));
    for (s32 i = 0; i < 9; i++) {
        if (i == chara || DAT_008d58c8->FUN_005ce368(i)) {
            unk1C0[i] = 1;
        } else {
            unk1C0[i] = 0;
        }
    }
    FUN_004d1fdc(92, unk1C0[0] ? 0 : 20);
    FUN_004d1fdc(93, unk1C0[1] ? 1 : 20);
    FUN_004d1fdc(95, unk1C0[2] ? 2 : 20);
    FUN_004d1fdc(96, unk1C0[3] ? 3 : 20);
    FUN_004d1fdc(97, unk1C0[4] ? 4 : 20);
    FUN_004d1fdc(98, unk1C0[5] ? 5 : 20);
    FUN_004d1fdc(99, unk1C0[6] ? 6 : 20);
    FUN_004d1fdc(100, unk1C0[7] ? 7 : 20);
    FUN_004d1fdc(101, unk1C0[8] ? 8 : 20);
}
#endif

// The original makes a register hold this + 0x100 for unk18C and for unk1C0 from its second element, so it saves two
// registers more. 44 of 178 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004ceb10() {
    FUN_004d1fdc(102, 0);
    FUN_004d1fdc(103, 0);
    FUN_004d1fdc(104, 0);
    FUN_004d1fdc(105, 0);
    FUN_004d1fdc(106, 0);
    FUN_004d1fdc(107, 0);
    FUN_004d1fdc(108, 0);
    FUN_004d1fdc(109, 0);
    FUN_004d1fdc(110, 0);
    FUN_004d1fdc(186, unk1C0[0] ? 0 : 2);
    FUN_004d1fdc(187, unk1C0[1] ? 0 : 2);
    FUN_004d1fdc(188, unk1C0[2] ? 0 : 2);
    FUN_004d1fdc(189, unk1C0[3] ? 0 : 2);
    FUN_004d1fdc(190, unk1C0[4] ? 0 : 2);
    FUN_004d1fdc(191, unk1C0[5] ? 0 : 2);
    FUN_004d1fdc(192, unk1C0[6] ? 0 : 2);
    FUN_004d1fdc(193, unk1C0[7] ? 0 : 2);
    FUN_004d1fdc(194, unk1C0[8] ? 0 : 2);
    s32 last = Unk008d5888::getInstance()->FUN_004e710c(FUN_004bb73c(unk188, unk18C));
    if (last != -1) {
        FUN_004d1fdc(FUN_004cf404(last), 3);
    }
    s32 id = FUN_004cf404(unk1B8);
    if (id != -1) {
        FUN_004d1fdc(id, 1);
        if (unk1C0[unk1B8] == 1) {
            uGUI_MainMenuMain::getInstance()->FUN_004c937c(unk1B8);
            s32 mark;
            switch (unk1B8) {
                case 0:
                    mark = 186;
                    break;
                case 1:
                    mark = 187;
                    break;
                case 2:
                    mark = 188;
                    break;
                case 3:
                    mark = 189;
                    break;
                case 4:
                    mark = 190;
                    break;
                case 5:
                    mark = 191;
                    break;
                case 6:
                    mark = 192;
                    break;
                case 7:
                    mark = 193;
                    break;
                case 8:
                    mark = 194;
                    break;
                default:
                    mark = -1;
                    break;
            }
            FUN_004d1fdc(mark, 1);
        } else {
            uGUI_MainMenuMain::getInstance()->FUN_004c937c(9);
        }
    }
}
#endif

s32 uGUI_CharacterSelectSub::FUN_004cedd8(s32 no) {
    s32 result = -1;
    switch (no) {
        case 0:
            result = 4;
            break;
        case 1:
            result = 5;
            break;
        case 2:
            result = 6;
            break;
        case 3:
            result = 7;
            break;
        case 4:
            result = 8;
            break;
        case 5:
            result = 9;
            break;
        case 6:
            result = 10;
            break;
        case 7:
            result = 11;
            break;
        case 8:
            result = 12;
            break;
        case 9:
            result = 13;
            break;
        case 10:
            result = 14;
            break;
        case 11:
            result = 15;
            break;
        case 12:
            result = 16;
            break;
        case 13:
            result = 17;
            break;
        case 14:
            result = 18;
            break;
        case 15:
            result = 19;
            break;
        case 16:
            result = 20;
            break;
        case 17:
            result = 21;
            break;
        case 18:
            result = 22;
            break;
        case 19:
            result = 23;
            break;
        case 20:
            result = 24;
            break;
        case 21:
            result = 25;
            break;
        case 22:
            result = 26;
            break;
        case 23:
            result = 27;
            break;
        case 24:
            result = 28;
            break;
        case 25:
            result = 29;
            break;
        case 26:
            result = 30;
            break;
        case 27:
            result = 31;
            break;
        case 28:
            result = 32;
            break;
        case 29:
            result = 33;
            break;
        case 30:
            result = 86;
            break;
        case 31:
            result = 87;
            break;
        case 32:
            result = 88;
            break;
    }
    return result;
}

s32 uGUI_CharacterSelectSub::FUN_004cef74(s32 id) {
    s32 result = -1;
    switch (id) {
        case 113:
        case 122:
            result = 0;
            break;
        case 116:
        case 129:
            result = 1;
            break;
        case 117:
        case 130:
            result = 2;
            break;
        case 128:
        case 131:
            result = 3;
            break;
        case 132:
        case 195:
            result = 4;
            break;
        case 133:
        case 196:
            result = 5;
            break;
        case 134:
        case 197:
            result = 6;
            break;
        case 136:
        case 198:
            result = 7;
            break;
        case 137:
        case 199:
            result = 8;
            break;
        case 138:
        case 200:
            result = 9;
            break;
        case 139:
        case 201:
            result = 10;
            break;
        case 140:
        case 202:
            result = 11;
            break;
        case 142:
        case 203:
            result = 12;
            break;
        case 141:
        case 204:
            result = 13;
            break;
        case 143:
        case 205:
            result = 14;
            break;
        case 144:
        case 206:
            result = 15;
            break;
        case 145:
        case 208:
            result = 16;
            break;
        case 146:
        case 209:
            result = 17;
            break;
        case 147:
        case 210:
            result = 18;
            break;
        case 148:
        case 211:
            result = 19;
            break;
        case 149:
        case 212:
            result = 20;
            break;
        case 153:
        case 213:
            result = 21;
            break;
        case 154:
        case 220:
            result = 22;
            break;
        case 155:
        case 221:
            result = 23;
            break;
        case 156:
        case 222:
            result = 24;
            break;
        case 157:
        case 223:
            result = 25;
            break;
        case 158:
        case 224:
            result = 26;
            break;
        case 159:
        case 225:
            result = 27;
            break;
        case 160:
        case 226:
            result = 28;
            break;
        case 161:
        case 227:
            result = 29;
            break;
        case 162:
        case 228:
            result = 30;
            break;
        case 163:
        case 229:
            result = 31;
            break;
        case 164:
        case 230:
            result = 32;
            break;
    }
    return result;
}

s32 uGUI_CharacterSelectSub::FUN_004cf268(s32 no) {
    s32 result = -1;
    switch (no) {
        case 0:
            result = 113;
            break;
        case 1:
            result = 116;
            break;
        case 2:
            result = 117;
            break;
        case 3:
            result = 128;
            break;
        case 4:
            result = 195;
            break;
        case 5:
            result = 196;
            break;
        case 6:
            result = 197;
            break;
        case 7:
            result = 198;
            break;
        case 8:
            result = 199;
            break;
        case 9:
            result = 200;
            break;
        case 10:
            result = 201;
            break;
        case 11:
            result = 202;
            break;
        case 12:
            result = 203;
            break;
        case 13:
            result = 204;
            break;
        case 14:
            result = 205;
            break;
        case 15:
            result = 206;
            break;
        case 16:
            result = 208;
            break;
        case 17:
            result = 209;
            break;
        case 18:
            result = 210;
            break;
        case 19:
            result = 211;
            break;
        case 20:
            result = 212;
            break;
        case 21:
            result = 213;
            break;
        case 22:
            result = 220;
            break;
        case 23:
            result = 221;
            break;
        case 24:
            result = 222;
            break;
        case 25:
            result = 223;
            break;
        case 26:
            result = 224;
            break;
        case 27:
            result = 225;
            break;
        case 28:
            result = 226;
            break;
        case 29:
            result = 227;
            break;
        case 30:
            result = 228;
            break;
        case 31:
            result = 229;
            break;
        case 32:
            result = 230;
            break;
    }
    return result;
}

s32 uGUI_CharacterSelectSub::FUN_004cf404(s32 no) {
    s32 result = -1;
    switch (no) {
        case 0:
            result = 102;
            break;
        case 1:
            result = 103;
            break;
        case 2:
            result = 104;
            break;
        case 3:
            result = 105;
            break;
        case 4:
            result = 106;
            break;
        case 5:
            result = 107;
            break;
        case 6:
            result = 108;
            break;
        case 7:
            result = 109;
            break;
        case 8:
            result = 110;
            break;
    }
    return result;
}

s32 uGUI_CharacterSelectSub::FUN_004cf480(s32 no) {
    s32 result = -1;
    switch (no) {
        case 0:
            result = 52;
            break;
        case 1:
            result = 53;
            break;
        case 2:
            result = 54;
            break;
        case 3:
            result = 55;
            break;
        case 4:
            result = 56;
            break;
        case 5:
            result = 58;
            break;
        case 6:
            result = 59;
            break;
        case 7:
            result = 60;
            break;
        case 8:
            result = 61;
            break;
        case 9:
            result = 62;
            break;
        case 10:
            result = 82;
            break;
        case 11:
            result = 63;
            break;
        case 12:
            result = 64;
            break;
        case 13:
            result = 65;
            break;
        case 14:
            result = 66;
            break;
        case 15:
            result = 67;
            break;
        case 16:
            result = 68;
            break;
        case 17:
            result = 69;
            break;
        case 18:
            result = 70;
            break;
        case 19:
            result = 71;
            break;
        case 20:
            result = 72;
            break;
        case 21:
            result = 73;
            break;
        case 22:
            result = 74;
            break;
        case 23:
            result = 75;
            break;
        case 24:
            result = 76;
            break;
        case 25:
            result = 77;
            break;
        case 26:
            result = 78;
            break;
        case 27:
            result = 79;
            break;
        case 28:
            result = 80;
            break;
        case 29:
            result = 81;
            break;
        case 30:
            result = 89;
            break;
        case 31:
            result = 90;
            break;
        case 32:
            result = 91;
            break;
    }
    return result;
}

void uGUI_CharacterSelectSub::FUN_004cf61c() {
    Unk008d58c8* unlock = DAT_008d58c8;
    if (!unk18C) {
        FUN_004d1fdc(44, unlock->unk1C[0] ? 0 : 20);
        FUN_004d1fdc(45, unlock->unk1C[1] ? 1 : 20);
        FUN_004d1fdc(46, unlock->unk1C[2] ? 2 : 20);
        FUN_004d1fdc(47, unlock->unk1C[3] ? 3 : 20);
        FUN_004d1fdc(48, unlock->unk1C[4] ? 4 : 20);
        FUN_004d1fdc(49, unlock->unk1C[5] ? 5 : 20);
        FUN_004d1fdc(50, unlock->unk1C[6] ? 6 : 20);
        FUN_004d1fdc(51, unlock->unk1C[7] ? 7 : 20);
        FUN_004d1fdc(177, unlock->unk1C[0] ? 0 : 2);
        FUN_004d1fdc(178, unlock->unk1C[1] ? 0 : 2);
        FUN_004d1fdc(179, unlock->unk1C[2] ? 0 : 2);
        FUN_004d1fdc(180, unlock->unk1C[3] ? 0 : 2);
        FUN_004d1fdc(181, unlock->unk1C[4] ? 0 : 2);
        FUN_004d1fdc(182, unlock->unk1C[5] ? 0 : 2);
        FUN_004d1fdc(183, unlock->unk1C[6] ? 0 : 2);
        FUN_004d1fdc(184, unlock->unk1C[7] ? 0 : 2);
        if (unk1E8[0]) {
            for (s32 i = 0; i < 8; i++) {
                if (unk1D5[0][i] == 1) {
                    FUN_004d1f64(unk1E8[i], true);
                } else {
                    FUN_004d1f64(unk1E8[i], false);
                }
            }
        }
    } else {
        FUN_004d1fdc(44, unlock->unk1C[8] ? 10 : 20);
        FUN_004d1fdc(45, unlock->unk1C[9] ? 11 : 20);
        FUN_004d1fdc(46, unlock->unk1C[10] ? 12 : 20);
        FUN_004d1fdc(47, unlock->unk1C[11] ? 13 : 20);
        FUN_004d1fdc(48, unlock->unk1C[12] ? 14 : 20);
        FUN_004d1fdc(49, unlock->unk1C[13] ? 15 : 20);
        FUN_004d1fdc(50, unlock->unk1C[14] ? 16 : 20);
        FUN_004d1fdc(51, unlock->unk1C[15] ? 17 : 20);
        FUN_004d1fdc(177, unlock->unk1C[8] ? 0 : 2);
        FUN_004d1fdc(178, unlock->unk1C[9] ? 0 : 2);
        FUN_004d1fdc(179, unlock->unk1C[10] ? 0 : 2);
        FUN_004d1fdc(180, unlock->unk1C[11] ? 0 : 2);
        FUN_004d1fdc(181, unlock->unk1C[12] ? 0 : 2);
        FUN_004d1fdc(182, unlock->unk1C[13] ? 0 : 2);
        FUN_004d1fdc(183, unlock->unk1C[14] ? 0 : 2);
        FUN_004d1fdc(184, unlock->unk1C[15] ? 0 : 2);
        if (unk1E8[0]) {
            for (s32 i = 0; i < 8; i++) {
                if (unk1D5[1][i] == 1) {
                    FUN_004d1f64(unk1E8[i], true);
                } else {
                    FUN_004d1f64(unk1E8[i], false);
                }
            }
        }
    }
}

// The original stores what FUN_004e8a48 returns as a word and passes it on without extending it again, and keeps
// zero in r6 for unk18D. 32 of 150 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004cfa74() {
    FUN_004d1fdc(34, 0);
    FUN_004d1fdc(35, 0);
    FUN_004d1fdc(36, 0);
    FUN_004d1fdc(37, 0);
    FUN_004d1fdc(38, 0);
    FUN_004d1fdc(39, 0);
    FUN_004d1fdc(40, 0);
    FUN_004d1fdc(185, 0);
    FUN_004cf61c();
    s8 last = Unk008d5888::getInstance()->FUN_004e8a48();
    if (unk18C == FUN_004bb8c0(&last, last) && last != -1) {
        FUN_004d1fdc(FUN_004cfe64(last), 3);
    }
    s32 id = FUN_004cfe64(unk188);
    if (id != -1) {
        FUN_004d1fdc(id, 1);
        if (DAT_008d58c8->unk1C[FUN_004bba2c(unk188, unk18C)]) {
            s32 mark;
            switch (unk188) {
                case 0:
                    mark = 177;
                    break;
                case 1:
                    mark = 178;
                    break;
                case 2:
                    mark = 179;
                    break;
                case 3:
                    mark = 180;
                    break;
                case 4:
                    mark = 181;
                    break;
                case 5:
                    mark = 182;
                    break;
                case 6:
                    mark = 183;
                    break;
                case 7:
                    mark = 184;
                    break;
                default:
                    mark = -1;
                    break;
            }
            FUN_004d1fdc(mark, 1);
            FUN_006f091c(0x11b, true)->mFlag |= 1;
            FUN_006f091c(0x121, true)->mFlag |= 1;
        } else {
            if (unk18D == true) {
                unk18D = false;
                uGUI_MainMenuMain::getInstance()->FUN_004c99fc(3);
            }
            FUN_006f091c(0x11b, true)->mFlag &= ~1;
            FUN_006f091c(0x121, true)->mFlag &= ~1;
        }
    }
}
#endif

// The registers of the skill's number and of the address of sSkill's pointer are other ones. 12 of 102 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004cfccc(bool show) {
    s8 chara = FUN_004bb73c(unk188, unk18C);
    for (s32 i = 0; i < 3; i++) {
        FUN_004d1fdc(FUN_004cedd8(i), 0);
        FUN_004d1fdc(FUN_004cf480(i), FUN_004bb8dc(0, FUN_004bb318(chara, i)));
    }
    if (show) {
        s32 id = FUN_004cedd8(unk190);
        if (id != -1) {
            FUN_004d1fdc(id, 1);
        }
    }
    s32 id = FUN_004cf480(unk190);
    if (id != -1) {
        s32 skill = FUN_004bb318(chara, unk190);
        FUN_004d1fdc(id, FUN_004bb8dc(1, skill));
        FUN_004d0160(unk190, FUN_004bb4c8(skill));
        s8 no = skill;
        if (sSkill::getInstance()->FUN_005ab16c(no)) {
            u32 level = sSkill::getInstance()->FUN_005ab128(no);
            s32 first = sSkill::getInstance()->FUN_005ab0f4(no);
            uGUI_MainMenuMain::getInstance()->FUN_004c8ce4(level, first, sSkill::getInstance()->FUN_005aaeb8(no));
        } else {
            uGUI_MainMenuMain::getInstance()->FUN_004c8ce4(-1, -1, -1);
        }
    }
}
#endif

s32 uGUI_CharacterSelectSub::FUN_004cfe64(s32 no) {
    s32 result = -1;
    switch (no) {
        case 0:
            result = 34;
            break;
        case 1:
            result = 35;
            break;
        case 2:
            result = 36;
            break;
        case 3:
            result = 37;
            break;
        case 4:
            result = 38;
            break;
        case 5:
            result = 39;
            break;
        case 6:
            result = 40;
            break;
        case 7:
            result = 185;
            break;
    }
    return result;
}

// The registers of the skill under the cursor and of the address of the main menu's pointer are other ones, and one
// of the first loop's conditional moves. 10 of 163 words differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004cfed4() {
    FUN_004ce8fc();
    for (s32 i = 3; i < 33; i++) {
        s32 skill = i - 3;
        FUN_004d1fdc(FUN_004cedd8(i), 0);
        FUN_004d1fdc(FUN_004cf480(i), sSkill::getInstance()->FUN_005ab16c(skill) ? FUN_004bb8dc(0, skill) : 291);
    }
    if (unk194 != -1) {
        s32 id = FUN_004cedd8(unk194 + 3);
        if (id != -1) {
            FUN_004d1fdc(id, 1);
        }
        s8 skill = unk194;
        if (sSkill::getInstance()->FUN_005ab16c(skill)) {
            u32 level = sSkill::getInstance()->FUN_005ab128(skill);
            s32 first = sSkill::getInstance()->FUN_005ab0f4(skill);
            uGUI_MainMenuMain::getInstance()->FUN_004c8ce4(level, first, sSkill::getInstance()->FUN_005aaeb8(skill));
            FUN_004d0160(unk190, FUN_004bb4c8(unk194));
            s32 text = FUN_004cf480(unk194 + 3);
            if (text != -1) {
                FUN_004d1fdc(text, FUN_004bb8dc(1, unk194));
            }
        } else {
            uGUI_MainMenuMain::getInstance()->FUN_004c8ce4(-1, -1, -1);
            FUN_004d0160(unk190, -1);
            s32 text = FUN_004cf480(unk194 + 3);
            if (text != -1) {
                FUN_004d1fdc(text, 291);
            }
        }
    }
    s8 chara = FUN_004bb73c(unk188, unk18C);
    for (s32 i = 0; i < 3; i++) {
        s32 skill = FUN_004bb318(chara, i);
        if (skill >= 0) {
            s32 id = FUN_004cedd8(skill + 3);
            if (id != -1) {
                if (unk194 == skill) {
                    FUN_004d1fdc(id, 1);
                } else {
                    FUN_004d1fdc(id, 3);
                }
                s32 text = FUN_004bb8dc(0, skill);
                FUN_004d1fdc(FUN_004cf480(skill + 3), text + 200);
            }
        }
    }
}
#endif

// The registers of no and of the addresses of the two singletons' pointers are other ones, and the original puts the
// menu's pointer in ip before it moves the last message to r3. 63 words against 64, 24 differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004d0160(u32 no, s32 value) {
    if (value < 0) {
        uGUI_MainMenuMain::getInstance()->FUN_004c8fa0(no, sBioGUI::getInstance()->unk9C->FUN_006be194(126));
        uGUI_MainMenuMain::getInstance()->FUN_004c9080(no, sBioGUI::getInstance()->unk9C->FUN_006be194(720), 0);
    } else {
        s32 rank = value / 3;
        s32 level = value % 3;
        uGUI_MainMenuMain::getInstance()->FUN_004c8fa0(no, sBioGUI::getInstance()->unk9C->FUN_006be194(96 + rank));
        const char* text = sBioGUI::getInstance()->unk9C->FUN_006be194(690 + rank);
        uGUI_MainMenuMain::getInstance()->FUN_004c9080(
            no, text, level == 2 ? sBioGUI::getInstance()->unk9C->FUN_006be194(721 + rank) : 0);
    }
}
#endif

// The original reads DAT_008d58c8 before it loads the costume for the next call, here after: 2 words, the same
// instructions in the other order.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004d0260() {
    uGUI_MainMenuMain* menu = uGUI_MainMenuMain::getInstance();
    s32 chara = unk188;
    s8 open = DAT_008d58c8->unk1C[FUN_004bba2c(chara, unk18C)];
    menu->FUN_004c9510(chara, unk18C, open);
    if (!open) {
        menu->FUN_004c958c(-1, 0);
        menu->FUN_004c932c(9);
        for (s32 i = 0; i < 3; i++) {
            menu->FUN_004c8f68(i, 0x123, 0);
        }
    } else {
        menu->FUN_004c958c(chara, unk18C);
        menu->FUN_004c932c(Unk008d5888::getInstance()->FUN_004e710c(FUN_004bb73c(chara, unk18C)));
        s8 no = FUN_004bb73c(unk188, unk18C);
        for (s32 i = 0; i < 3; i++) {
            menu->FUN_004c8f68(i, 0, FUN_004bb868(no, i));
        }
    }
}
#endif

// The original's constant data begins with one more zero word than this gives, so what it takes a member pointer
// from is 4 further on. Each mark's two flags are also set by two orr in the original and by one here. 274 words
// against 277, 60 differ.
#ifdef NON_MATCHING
void uGUI_CharacterSelectSub::FUN_004d0388() {
    cResource* resource = sResource::getInstance()->vf30(rGUI::DTI, "id_merce\\32_chara\\chara_sub", 1);
    vf5C(resource);
    if (resource) {
        resource->FUN_00697960();
    }
    mFunc = 0;
    unk180 = 0;
    unk188 = -1;
    unk18C = 0;
    unk18D = false;
    unk190 = 0;
    unk194 = 0;
    unk198 = false;
    unk199 = false;
    unk1B8 = 0;
    unk1BC = 0;
    unk1C9 = 0;
    unk1CA = 0;
    unk1D4 = 0;
    memset(unk1D5, 0, sizeof(unk1D5));
    memset(unk1E8, 0, sizeof(unk1E8));
    memset(unk208, 0, sizeof(unk208));
    memset(unk22C, 0, sizeof(unk22C));
    unk2A4 = 0;
    uGUI::vf64(true);
    FUN_0047591c(0.0f);
    cGUIInstance* base = FUN_004d2154(0x123);
    for (s32 i = 0; i < 8; i++) {
        cGUIInstance* mark = FUN_004756ac(base);
        unk1E8[i] = mark;
        FUN_00474b10(mark);
        mark->mFlag |= 8;
        mark->mFlag |= 0x200;
        FUN_004d1f64(mark, false);
        static_cast<cGUIInstNull*>(mark)->FUN_001ed47c(DAT_008e0228[i].x);
        static_cast<cGUIInstNull*>(mark)->FUN_001ed4a0(DAT_008e0228[i].y);
    }
    for (s32 i = 0; i < 9; i++) {
        cGUIInstance* mark = FUN_004756ac(base);
        unk208[i] = mark;
        FUN_00474b10(mark);
        mark->mFlag |= 8;
        mark->mFlag |= 0x200;
        FUN_004d1f64(mark, false);
        static_cast<cGUIInstNull*>(mark)->FUN_001ed47c(DAT_008e0268[i].x);
        static_cast<cGUIInstNull*>(mark)->FUN_001ed4a0(DAT_008e0268[i].y);
    }
    for (s32 i = 0; i < 30; i++) {
        cGUIInstance* mark = FUN_004756ac(base);
        unk22C[i] = mark;
        FUN_00474b10(mark);
        mark->mFlag |= 8;
        mark->mFlag |= 0x200;
        FUN_004d1f64(mark, false);
        static_cast<cGUIInstNull*>(mark)->FUN_001ed47c(DAT_008e02b0[i].x);
        static_cast<cGUIInstNull*>(mark)->FUN_001ed4a0(DAT_008e02b0[i].y);
    }
    FUN_004cf61c();
    FUN_004cfa74();
    const char* text0 = sBioGUI::getInstance()->unk9C->FUN_006be194(0x2ae);
    const char* text1 = sBioGUI::getInstance()->unk9C->FUN_006be194(0x2af);
    const char* text2 = sBioGUI::getInstance()->unk9C->FUN_006be194(0x2b0);
    const char* text3 = sBioGUI::getInstance()->unk9C->FUN_006be194(0x2b1);
    cGUIInstMessage* message0 = static_cast<cGUIInstMessage*>(FUN_006f091c(0x11a, true));
    cGUIInstMessage* message1 = static_cast<cGUIInstMessage*>(FUN_006f091c(0x11b, true));
    cGUIInstMessage* message2 = static_cast<cGUIInstMessage*>(FUN_006f091c(0x11c, true));
    cGUIInstMessage* message3 = static_cast<cGUIInstMessage*>(FUN_006f091c(0x11d, true));
    message0->FUN_0024b400(text0, strlen(text0));
    message1->FUN_0024b400(text1, strlen(text1));
    message2->FUN_0024b400(text2, strlen(text2));
    message3->FUN_0024b400(text3, strlen(text3));
    uGUI_MainMenuMain::getInstance()->FUN_004c9554(sBioGUI::getInstance()->unk9C->FUN_006be194(95));
    uGUI_MainMenuMain::getInstance()->FUN_004c99e4(1);
}
#endif

} // namespace mercs
