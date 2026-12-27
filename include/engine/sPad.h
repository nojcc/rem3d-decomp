#ifndef ENGINE_S_PAD_H
#define ENGINE_S_PAD_H

#include "engine/cSystem.h"
#include "engine/MtPropertyList.h"
#include "engine/MtSingleton.h"

class sPad : public cSystem {
    MT_CLASS(sPad)
    MT_SINGLETON(sPad)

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
            u16 unk00; // RepeatStartTime
            u16 unk02; // unk00 less RepeatTime
            u32 unk04[0x10];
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

        Info mInfo;
        Clamp mClamp;
        Repeat mRepeat;
        State mState;
    };

    void FUN_00473cf4(s8 padNo, u32 time);
    u8 FUN_004d31f4(s32 index);
    u8 FUN_004d324c(s32 index);
    u8 FUN_004d3260(s32 index);

    char unk14[0x12c];
};

#endif
