#ifndef ENGINE_S_PAD_H
#define ENGINE_S_PAD_H

#include "engine/MtPropertyList.h"
#include "engine/MtSingleton.h"
#include "engine/Unk00328d68.h"
#include "engine/Unk00329b1c.h"
#include "engine/cSystem.h"
#include "engine/nPad.h"

#include <string.h>

// The names of the members that no property gives are ours.
class sPad : public cSystem {
    MT_CLASS(sPad)
    MT_PLAIN_SINGLETON(sPad)

    enum { PAD_NUM = 1 };

    // What one update reads. The names in it are ours.
    struct Sample {
        Unk00329884 pad;
        Unk00328d68Status touch;
        bool newTouch;
    };

    // The members' names are the property labels with m in front.
    class Pad : public MtObject {
        MT_CLASS(Pad)

        // The members of each property heading.
        struct Info {
            u8 Be_flag;
            u8 Rno;
            s8 Pad_no;
            u8 Kind;
            u32 Ability;
            u32 Input_attr;
            u32 Socket_no;
        };
        struct Clamp {
            s16 Clamp_min;
            s16 Clamp_max;
            u16 Clamp_mode;
            u16 unk06; // set when a clamp value changes
        };
        struct State {
            u32 On;
            u32 Old;
            u32 Trg;
            u32 Rel;
            u32 Chg;
            u32 Rep;
            s32 Rx;
            s32 Ry;
            s32 Lx;
            s32 Ly;
            u8 Rz;
            u8 Lz;
            u16 Tx;
            u16 Ty;
        };
        struct Repeat {
            // Sets the frames before a held button repeats and between repeats.
            void set(u32 start, u32 time) {
                if (time > start) {
                    time = start;
                }
                unk00 = start;
                unk02 = start - time;
                memset(unk04, 0, sizeof(unk04));
            }

            u16 unk00;       // RepeatStartTime
            u16 unk02;       // unk00 less RepeatTime
            u16 unk04[0x20]; // how long each button has been held
        };

        Pad();
        virtual ~Pad();
        virtual void vf10(MtPropertyList* list);

        void FUN_00472ebc(u16 time); // sets the time between repeats
        void FUN_00473938(u16 time); // sets the time before repeating
        void FUN_00473960(bool narrow);
        void FUN_00473990(s16 max);
        void FUN_004739a8(s16 min);
        void FUN_004739c0(u16 mode);
        void FUN_004739dc();

        u16 FUN_006f0798() const; // the time between repeats
        u16 FUN_006f07ac() const; // the time before repeating
        s16 FUN_006f07b4() const;
        s16 FUN_006f07c0() const;
        u8 FUN_006f07cc() const;

        // Forgets the buttons. The name is ours.
        void release() {
            mInfo.Rno = 0;
            mInfo.Kind = 0;
            memset(&mState, 0, sizeof(mState));
        }
        // Reads the pad's buttons and stick. The name is ours.
        void update(Sample& sample);

        Info mInfo;
        Clamp mClamp;
        Repeat mRepeat;
        State mState;
    };

    sPad();
    virtual ~sPad();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(); // probably called once a frame

    void FUN_00472890(bool used); // mAccUsed
    void FUN_004728fc(bool used); // mGyroUsed
    u8 FUN_004d31f4(s32 index);
    s8 FUN_006f85b8() const;
    bool FUN_006f8930(u32 no) const;
    u8 FUN_004d324c(s32 index);
    u8 FUN_004d3260(s32 index);
    bool readDevices(Pad& pad, Sample& sample);  // reads what a pad's update needs; the name is ours
    bool FUN_00473cf4(u32 padNo, u32 inputAttr); // probably connects a pad
    void FUN_00473dd4(Pad* pad, const Sample& sample);
    void FUN_0047405c(s32 padNo, u32 start, u32 time); // sets a pad's repeat times

    bool FUN_006f0788() const {
        return (mFlags & 4) >> 2;
    }
    bool FUN_006f08f0() const {
        return (mFlags & 2) >> 1;
    }

    // Adds the time since the last touch reading and reads again when it is due. The name is ours.
    bool readTouch(Sample& sample) {
        mTouchTimeCount += mDeltaTime;
        if (mTouchTimeCount >= mTouchUpdateInterval) {
            sample.newTouch = true;
            mTouchTimeCount = 0;
        } else {
            sample.newTouch = false;
            return true;
        }
        return unk110.FUN_00328d68(&sample.touch);
    }

    bool mActive;
    u64 mTime; // of the last update
    u32 mDeltaTime;
    u32 mSysRepeadStDefault;
    u32 mSysRepeadNxDefault;
    Pad mPad[PAD_NUM];
    u32 mDecideButton;
    u32 mCancelButton;
    u32 mTouchUpdateInterval;
    u32 mTouchTimeCount;
    u32 unkCC;
    MtPoint unkD0; // the touched point
    Unk00329b1c unkD8;
    Unk00328d68 unk110;
    nPad::AccReader* mpAccReader;
    nPad::GyroReader* mpGyroReader;
    MtPoint mTouchAdjustOffset;
    MtVector2 mTouchAdjustBias;
    u32 mFlags; // 1: adjust the touched point; 2 and 4: use the accelerometer and the gyroscope
};

#endif
