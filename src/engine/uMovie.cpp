#include <string.h>

#include "engine/uMovie.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"

static inline s64 milliSeconds(s64 ms) {
    return ms * 1000000;
}

// 00649200. Not matched: the registers of this, of the two halves of the sleep's argument and of its factor come out
// in another order. Its constant is the first of the file's table, which the property list reads past.
#ifdef NON_MATCHING
void uMovie::Player::Decoder::FUN_00649200() {
    if (unk88 >= 0 && unkC8) {
        if (unk114) {
            unkB8 = 3;
            do {
                FUN_008085f4(milliSeconds(1));
            } while (unkB8);
        }
        DAT_008be7e0->FUN_0068d00c(this, reinterpret_cast<void (MtObject::*)()>(&Decoder::FUN_00648c68));
        Unk0091bd2c::FUN_003a502c(unkC8);
        unkC8 = 0;
    }
}
#endif

void uMovie::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "DisplayLevel", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "Pass", MtProperty::TYPE_U32, &uMovie::FUN_0064b05c, &uMovie::FUN_0064b064));
    list->FUN_002234b8(MtProperty(this, "mPriority", &mPriority));
    list->FUN_002234b8(MtProperty(this, "mSamplerState", &mSamplerState));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    cUnit::vf10(list);
}

void uMovie::vf3C() {
    mPlayer.FUN_00647ecc();
    if (isFix() || !(mBeFlag == 2 || mBeFlag == 1)) {
        return;
    }
    mBeFlag = 3;
}

void uMovie::vf18() {
}

void uMovie::Player::vf10(MtPropertyList* list) {
}

void uMovie::vf20() {
    mPlayer.FUN_0064819c();
}

uMovie::Player::Decoder::~Decoder() {
    FUN_0064a91c();
}

void uMovie::Player::Decoder::vf10(MtPropertyList* list) {
}

uMovie::Player::Player() : unk04(0, 0) {
    unk138 = 0;
    unk13C = 0;
    unk140 = 0;
    unk144 = 0x1000;
    unk148 = 0;
    unk14C = 0;
    unk150 = false;
    unk154 = 0;
    unk158 = 0;
    unk15C = 0;
    unk160 = 0;
    unk164 = 0;
    unk168 = 0;
    unk16C = 0;
    unk170 = 0;
    unk174 = 0;
    unk178 = 0;
    unk17C = 0;
    unk180 = 1.0f;
    unk184 = 0;
    unk188 = 0;
    unk18C = false;
    unk18D = false;
    unk18E = false;
    unk18F = false;
    unk190 = false;
    unk198 = 0;
    unk19C = 0;
    unk1B8 = -1;
    memset(unk1A0, 0, sizeof(unk1A0));
}

u32 uMovie::FUN_0064b05c() {
    return mPass;
}

void uMovie::FUN_0064b064(u32 pass) {
    if (pass < 8) {
        mPass = pass;
    }
}

uMovie::uMovie() {
    mDrawMode = 1;
    mDrawView = 1;
    mPriority = 1;
    mPass = 6;
    mSamplerState = 1;
}

uMovie::~uMovie() {
}

MT_NEW_INSTANCE(uMovie)
MT_NEW_INSTANCE(uMovie::Player)
MT_NEW_INSTANCE(uMovie::Player::Decoder)
