#include "engine/sPad.h"
#include "engine/sMain.h"

extern const MtPoint DAT_008bfd00;

sPad* sPad::mpInstance;

MT_NEW_INSTANCE(sPad)

// The values of the stick clamp's modes. The name is ours. At file scope because of where it lies in the file's
// constants: first, at 0x83c354, before the members that the property lists point to.
static const u8 CLAMP_KINDS[] = { 0, 1 };

// 00474088. Two words differ: the register that holds the 160 of mTouchAdjustOffset.
#ifdef NON_MATCHING
sPad::sPad() : unkD8(Unk00915148::FUN_003296e8()) {
    mpInstance = this;
    mActive = true;
    for (u32 i = 0; i < PAD_NUM; i++) {
        mPad[i].mInfo.Pad_no = i;
    }
    mTime = 0;
    mDeltaTime = 0;
    mSysRepeadStDefault = 240;
    mSysRepeadNxDefault = 24;
    mDecideButton = 0x2000;
    mCancelButton = 0x4000;
    for (s32 i = 0; i < PAD_NUM; i++) {
        FUN_00473cf4(i, 8);
    }
    mTouchUpdateInterval = 16;
    mTouchTimeCount = 0;
    mpAccReader = 0;
    mpGyroReader = 0;
    unkD0 = DAT_008bfd00;
    mTouchAdjustOffset.x = 160;
    mTouchAdjustOffset.y = 0;
    mTouchAdjustBias.x = 0.02f;
    mTouchAdjustBias.y = 0.02f;
    mFlags = 0x30001;
}
#endif

sPad::~sPad() {
    if (mpAccReader) {
        delete mpAccReader;
        mpAccReader = 0;
    }
    if (mpGyroReader) {
        delete mpGyroReader;
        mpGyroReader = 0;
    }
    mpInstance = 0;
}

void sPad::FUN_00472890(bool used) {
    if (used) {
        if (!mpAccReader) {
            mpAccReader = new (16) nPad::AccReader;
        }
        mFlags |= 2;
    } else {
        if (mpAccReader) {
            delete mpAccReader;
            mpAccReader = 0;
        }
        mFlags &= ~2;
    }
}

void sPad::FUN_004728fc(bool used) {
    if (used) {
        if (!mpGyroReader) {
            mpGyroReader = new (16) nPad::GyroReader;
        }
        mFlags |= 4;
    } else {
        if (mpGyroReader) {
            delete mpGyroReader;
            mpGyroReader = 0;
        }
        mFlags &= ~4;
    }
}

// 00473b2c (vf1C). 14 words differ, in the order of the loads before the loop.
#ifdef NON_MATCHING
// The pads' update and the reading in it are inline, and vf1C has both.
void sPad::Pad::update(Sample& sample) {
    if (!mInfo.Kind) {
        sPad::getInstance()->FUN_00473cf4(mInfo.Pad_no, mInfo.Input_attr);
        return;
    }
    if (!sPad::getInstance()->readDevices(*this, sample)) {
        release();
    } else {
        sPad::getInstance()->FUN_00473dd4(this, sample);
    }
}

inline bool sPad::readDevices(Pad& pad, Sample& sample) {
    bool read = false;
    if (pad.mInfo.Pad_no == 0) {
        if (pad.mClamp.unk06) {
            unkD8.unk19 = CLAMP_KINDS[pad.mClamp.Clamp_mode];
            unkD8.FUN_00329a4c(pad.mClamp.Clamp_min, pad.mClamp.Clamp_max);
            pad.mClamp.unk06 = 0;
        }
        if (unkD8.FUN_00329884(&sample.pad) && readTouch(sample)) {
            if (FUN_006f08f0()) {
                mpAccReader->FUN_0046df88();
            }
            if (FUN_006f0788()) {
                mpGyroReader->FUN_0046d5d8();
            }
            read = true;
        }
    }
    return read;
}

void sPad::vf1C() {
    u64 now = sMain::getInstance()->mTimer;
    if (mTime == 0) {
        mTime = now;
    }
    mDeltaTime = now - mTime;
    mTime = now;
    Sample sample;
    for (u32 i = 0; i < PAD_NUM; i++) {
        Pad& pad = mPad[i];
        if (pad.mInfo.Be_flag) {
            pad.update(sample);
        }
    }
}
#endif

void sPad::FUN_0047405c(s32 padNo, u32 start, u32 time) {
    mPad[padNo].mRepeat.set(start, time);
}

// 00473cf4. 45 words differ and it is 4 bytes longer: the registers are allocated differently.
#ifdef NON_MATCHING
bool sPad::FUN_00473cf4(u32 padNo, u32 inputAttr) {
    if (padNo >= PAD_NUM) {
        return false;
    }
    if (mPad[padNo].mInfo.Kind) {
        mPad[padNo].release();
    }
    mPad[padNo].mInfo.Pad_no = padNo;
    mPad[padNo].mInfo.Socket_no = 0;
    mPad[padNo].mInfo.Kind = 12;
    mPad[padNo].mInfo.Ability = 0x281;
    mPad[padNo].mInfo.Rno = 1;
    mPad[padNo].mInfo.Be_flag = 1;
    mPad[padNo].mInfo.Input_attr = inputAttr;
    memset(&mPad[padNo].mState, 0, sizeof(mPad[padNo].mState));
    FUN_0047405c(padNo, mSysRepeadStDefault, mSysRepeadNxDefault);
    return true;
}
#endif

// 00473dd4. 10 words differ: how the touched point is loaded to adjust it, and the order of two stores.
#ifdef NON_MATCHING
void sPad::FUN_00473dd4(Pad* pad, const Sample& sample) {
    u32 buttons = 0;
    const Unk00328d68Status& touch = sample.touch;
    u32 old = pad->mState.On;
    if (pad->mInfo.Pad_no == 0) {
        const Unk00329884& input = sample.pad;
        u32 hold = input.hold;
        if (hold & 0x40) {
            buttons |= 0x10000010;
        }
        if (hold & 0x80) {
            buttons |= 0x40000040;
        }
        if (hold & 0x20) {
            buttons |= 0x80000080;
        }
        if (hold & 0x10) {
            buttons |= 0x20000020;
        }
        if (hold & 1) {
            buttons |= 0x2000;
        }
        if (hold & 2) {
            buttons |= 0x4000;
        }
        if (hold & 0x400) {
            buttons |= 0x1000;
        }
        if (hold & 0x800) {
            buttons |= 0x8000;
        }
        if (hold & 0x200) {
            buttons |= 0x100;
        }
        if (hold & 0x100) {
            buttons |= 0x200;
        }
        if (hold & 8) {
            buttons |= 8;
        }
        if (hold & 0x1000) {
            buttons |= 1;
        }
        if (hold & 0x40000000) {
            buttons |= 0x10010000;
        }
        if (hold & 0x80000000) {
            buttons |= 0x40040000;
        }
        if (hold & 0x20000000) {
            buttons |= 0x80080000;
        }
        if (hold & 0x10000000) {
            buttons |= 0x20020000;
        }
        pad->mState.Ly = unkD8.FUN_00329a98(input.y) * 32767.0f;
        pad->mState.Lx = unkD8.FUN_00329a98(input.x) * 32767.0f;
        if (!sample.newTouch) {
            buttons |= old & 0x1000000;
        } else {
            if (touch.touch) {
                buttons |= 0x1000000;
            }
            unkD0.x = touch.x;
            unkD0.y = touch.y;
        }
        if (!(mFlags & 1)) {
            pad->mState.Tx = touch.x;
            pad->mState.Ty = touch.y;
        } else {
            MtPoint d = unkD0;
            d.x -= mTouchAdjustOffset.x;
            d.y -= mTouchAdjustOffset.y;
            pad->mState.Tx = unkD0.x + static_cast<s32>(d.x * (mTouchAdjustBias.x + 1.0f)) - d.x;
            pad->mState.Ty = unkD0.y + static_cast<s32>(d.y * (mTouchAdjustBias.y + 1.0f)) - d.y;
        }
    }
    pad->mState.On = buttons;
    pad->mState.Old = old;
    pad->mState.Trg = buttons & ~old;
    pad->mState.Chg = buttons ^ old;
    pad->mState.Rel = (buttons ^ old) & ~buttons;
    pad->mState.Rep = 0;
    for (u32 i = 0; i < 32; i++) {
        if ((pad->mState.On >> i) & 1) {
            u32 time = pad->mRepeat.unk04[i] + sPad::getInstance()->mDeltaTime;
            if (pad->mRepeat.unk00 <= time) {
                pad->mRepeat.unk04[i] = pad->mRepeat.unk02;
                pad->mState.Rep |= 1 << i;
            } else {
                if (time >= 0x10000) {
                    time = 0xffff;
                }
                pad->mRepeat.unk04[i] = time;
            }
        } else {
            pad->mRepeat.unk04[i] = 0;
        }
    }
    pad->mState.Rep |= pad->mState.Trg;
}
#endif

MT_NEW_INSTANCE(sPad::Pad)

void sPad::Pad::FUN_00472ebc(u16 time) {
    u16 start = mRepeat.unk00;
    mRepeat.unk02 = start > time ? start - time : start;
}

// 00472ed0. 280 words differ: the registers that hold the two event entries' function and name.
#ifdef NON_MATCHING
void sPad::Pad::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "detect", reinterpret_cast<MtProperty::Func>(&Pad::FUN_004739dc),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Info", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Be_flag", &mInfo.Be_flag, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Rno", &mInfo.Rno, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Pad_no", &mInfo.Pad_no, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Kind", &mInfo.Kind, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "Socket_no", &mInfo.Socket_no, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "Ability", &mInfo.Ability, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "Input_attr", &mInfo.Input_attr, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Clamp", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Clamp_mode", MtProperty::TYPE_U8, &Pad::FUN_006f07cc, &Pad::FUN_004739c0));
    list->FUN_002234b8(MtProperty(this, "Clamp_min", MtProperty::TYPE_S16, &Pad::FUN_006f07c0, &Pad::FUN_004739a8));
    list->FUN_002234b8(MtProperty(this, "Clamp_max", MtProperty::TYPE_S16, &Pad::FUN_006f07b4, &Pad::FUN_00473990));
    list->FUN_002234b8(MtProperty(this, "Clamp_Init", reinterpret_cast<MtProperty::Func>(&Pad::FUN_00473960),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "State", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "On", &mState.On, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Old", &mState.Old, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Trg", &mState.Trg, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Rel", &mState.Rel, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Chg", &mState.Chg, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Rep", &mState.Rep, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Rx", &mState.Rx, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Ry", &mState.Ry, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Rz/RT", &mState.Rz, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Lx", &mState.Lx, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Ly", &mState.Ly, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Lz/LT", &mState.Lz, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Tx", &mState.Tx, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Ty", &mState.Ty, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Repeat", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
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

void sPad::Pad::FUN_004739dc() {
    sPad::getInstance()->FUN_00473cf4(mInfo.Pad_no, 8);
}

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

void sPad::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mDecideButton", &mDecideButton));
    list->FUN_002234b8(MtProperty(this, "mCancelButton", &mCancelButton));
    list->FUN_002234b8(MtProperty(this, "mSysRepeadStDefault", &mSysRepeadStDefault));
    list->FUN_002234b8(MtProperty(this, "mSysRepeadNxDefault", &mSysRepeadNxDefault));
    list->FUN_002234b8(MtProperty(this, "mTouchUpdateInterval", &mTouchUpdateInterval));
    list->FUN_002234b8(MtProperty(this, "mTouchTimeCount", &mTouchTimeCount, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDeltaTime", &mDeltaTime, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTouchAdjustOffset", &mTouchAdjustOffset));
    list->FUN_002234b8(MtProperty(this, "mTouchAdjustBias", &mTouchAdjustBias));
    list->FUN_002234b8(MtProperty(this, "Config", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mAccUsed", MtProperty::TYPE_BOOL, &sPad::FUN_006f08f0, &sPad::FUN_00472890));
    list->FUN_002234b8(MtProperty(this, "mGyroUsed", MtProperty::TYPE_BOOL, &sPad::FUN_006f0788, &sPad::FUN_004728fc));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mPad", mPad[0], MtProperty::ATTR_ARRAY | MtProperty::ATTR_100, PAD_NUM));
    list->FUN_002234b8(MtProperty(this, "mpAccReader", reinterpret_cast<MtObject**>(&mpAccReader)));
    list->FUN_002234b8(MtProperty(this, "mpGyroReader", reinterpret_cast<MtObject**>(&mpGyroReader)));
    list->FUN_002234b8(MtProperty(this, "mActive", &mActive, MtProperty::ATTR_GROUP));
}
