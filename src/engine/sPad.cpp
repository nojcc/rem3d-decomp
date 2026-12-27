#include "engine/sPad.h"

#include <string.h>

MT_NEW_INSTANCE(sPad::Pad)

void sPad::Pad::FUN_00472ebc(u16 time) {
    u16 start = mRepeat.unk00;
    mRepeat.unk02 = start > time ? start - time : start;
}

#ifdef NON_MATCHING
void sPad::Pad::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "detect", reinterpret_cast<MtProperty::Func>(&Pad::FUN_004739dc), 0x0a));
    list->FUN_002234b8(MtProperty(this, "Info", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "Be_flag", &mInfo.Be_flag, 2));
    list->FUN_002234b8(MtProperty(this, "Rno", &mInfo.Rno, 3));
    list->FUN_002234b8(MtProperty(this, "Pad_no", &mInfo.Pad_no, 3));
    list->FUN_002234b8(MtProperty(this, "Kind", &mInfo.Kind, 3));
    list->FUN_002234b8(MtProperty(this, "Socket_no", &mInfo.Socket_no, 3));
    list->FUN_002234b8(MtProperty(this, "Ability", &mInfo.Ability, 3));
    list->FUN_002234b8(MtProperty(this, "Input_attr", &mInfo.Input_attr, 3));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Clamp", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "Clamp_mode", MtProperty::TYPE_U8, &Pad::FUN_006f07cc, &Pad::FUN_004739c0));
    list->FUN_002234b8(MtProperty(this, "Clamp_min", MtProperty::TYPE_S16, &Pad::FUN_006f07c0, &Pad::FUN_004739a8));
    list->FUN_002234b8(MtProperty(this, "Clamp_max", MtProperty::TYPE_S16, &Pad::FUN_006f07b4, &Pad::FUN_00473990));
    list->FUN_002234b8(MtProperty(this, "Clamp_Init", reinterpret_cast<MtProperty::Func>(&Pad::FUN_00473960), 0x0a));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "State", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "On", &mState.On, 3));
    list->FUN_002234b8(MtProperty(this, "Old", &mState.Old, 3));
    list->FUN_002234b8(MtProperty(this, "Trg", &mState.Trg, 3));
    list->FUN_002234b8(MtProperty(this, "Rel", &mState.Rel, 3));
    list->FUN_002234b8(MtProperty(this, "Chg", &mState.Chg, 3));
    list->FUN_002234b8(MtProperty(this, "Rep", &mState.Rep, 3));
    list->FUN_002234b8(MtProperty(this, "Rx", &mState.Rx, 3));
    list->FUN_002234b8(MtProperty(this, "Ry", &mState.Ry, 3));
    list->FUN_002234b8(MtProperty(this, "Rz/RT", &mState.Rz, 3));
    list->FUN_002234b8(MtProperty(this, "Lx", &mState.Lx, 3));
    list->FUN_002234b8(MtProperty(this, "Ly", &mState.Ly, 3));
    list->FUN_002234b8(MtProperty(this, "Lz/LT", &mState.Lz, 3));
    list->FUN_002234b8(MtProperty(this, "Tx", &mState.Tx, 3));
    list->FUN_002234b8(MtProperty(this, "Ty", &mState.Ty, 3));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Repeat", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(
        MtProperty(this, "RepeatStartTime", MtProperty::TYPE_U16, &Pad::FUN_006f07ac, &Pad::FUN_00473938));
    list->FUN_002234b8(MtProperty(this, "RepeatTime", MtProperty::TYPE_U16, &Pad::FUN_006f0798, &Pad::FUN_00472ebc));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void sPad::Pad::FUN_00473938(u16 time) {
    u16 between = FUN_006f0798();
    mRepeat.unk00 = time;
    FUN_00472ebc(between);
}

void sPad::Pad::FUN_00473960(bool narrow) {
    if (!narrow) {
        mClamp.Clamp_mode = 0;
        mClamp.Clamp_min = 40;
    } else {
        mClamp.Clamp_mode = 1;
        mClamp.Clamp_min = 36;
    }
    mClamp.Clamp_max = 145;
    mClamp.unk06 = 1;
}

void sPad::Pad::FUN_00473990(s16 max) {
    if (mClamp.Clamp_max != max) {
        mClamp.Clamp_max = max;
        mClamp.unk06 = 1;
    }
}

void sPad::Pad::FUN_004739a8(s16 min) {
    if (mClamp.Clamp_min != min) {
        mClamp.Clamp_min = min;
        mClamp.unk06 = 1;
    }
}

void sPad::Pad::FUN_004739c0(u16 mode) {
    if (mClamp.Clamp_mode != mode) {
        mClamp.Clamp_mode = mode;
        mClamp.unk06 = 1;
    }
}

#ifdef NON_MATCHING
void sPad::Pad::FUN_004739dc() {
    sPad::getInstance()->FUN_00473cf4(mInfo.Pad_no, 8);
}
#endif

sPad::Pad::Pad() {
    memset(&mInfo, 0, sizeof(mInfo));
    memset(&mClamp, 0, sizeof(mClamp));
    memset(&mRepeat, 0, sizeof(mRepeat));
    memset(&mState, 0, sizeof(mState));
    mInfo.Be_flag = 0;
    mInfo.Rno = 0;
    mInfo.Kind = 0;
    mClamp.Clamp_mode = 0;
    mClamp.Clamp_min = 40;
    mClamp.Clamp_max = 145;
    mClamp.unk06 = 1;
}

sPad::Pad::~Pad() {
    mInfo.Rno = 0;
    mInfo.Kind = 0;
    memset(&mState, 0, sizeof(mState));
}

u16 sPad::Pad::FUN_006f0798() const {
    return mRepeat.unk00 - mRepeat.unk02;
}

u16 sPad::Pad::FUN_006f07ac() const {
    return mRepeat.unk00;
}

s16 sPad::Pad::FUN_006f07b4() const {
    return mClamp.Clamp_max & 0xff;
}

s16 sPad::Pad::FUN_006f07c0() const {
    return mClamp.Clamp_min & 0xff;
}

u8 sPad::Pad::FUN_006f07cc() const {
    return mClamp.Clamp_mode;
}
