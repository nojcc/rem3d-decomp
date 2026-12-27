#ifndef ENGINE_UNK_008BE7F0_H
#define ENGINE_UNK_008BE7F0_H

#include "engine/MtNetObject.h"

class Unk0026a528 {
  public:
    void FUN_0026a528(s32 no, f32 arg1);

    u32 unk00;
};

// Probably the program's network manager. The names of its inline functions are ours.
class Unk008be7f0 {
  public:
    struct Unk7A00 {
        u8 unk0000[0x7a1c];
        u32 unk7A1C; // probably a player's number
        u32 unk7A20;
    };

    struct Unk5C {
        u8 unk000[4];
        Unk0026a528 unk004;
        u8 unk008[0xa08];
        Unk7A00* unkA10;
        u8 unkA14[0x50];
        s32 unkA64;

        void send(s32 no) {
            if (unkA64 == 3) {
                unk004.FUN_0026a528(no, 0.0f);
            }
        }
    };

    Unk7A00* FUN_0071d9a0() const;
    u32 FUN_005e2e24(); // probably which of two sides or modes is in force
    // Takes a packet that a protocol received. Not inline.
    void FUN_00693194(u32 type, u32 arg1, const void* data, u32 size);

    bool hasId() const {
        Unk7A00* info = FUN_0071d9a0();
        return info && (info->unk7A20 & 1);
    }
    u32 getId() const {
        if (!hasId()) {
            return 0;
        }
        Unk7A00* info = FUN_0071d9a0();
        if (!info) {
            return 0;
        }
        return info->unk7A1C;
    }
    void setError(const MtNetObject::Fatal* error) {
        mpError = error;
        unk1E0 = true;
        if (error->mNative == static_cast<s32>(0xc9411002)) {
            unk1D0 = true;
        }
        if (error->mNative == static_cast<s32>(0x80000000) && error->mCause == 3) {
            unk1D0 = true;
        }
    }
    void send(s32 no) {
        if (unk05C) {
            unk05C->send(no);
        }
    }
    void setCount(s32 count) {
        unk1D8 = count;
    }

    u8 unk000[0x5c];
    Unk5C* unk05C;
    u8 unk060[0x170];
    bool unk1D0;
    u8 unk1D1[7];
    s32 unk1D8;
    const MtNetObject::Fatal* mpError; // the name is ours
    bool unk1E0;
};

extern Unk008be7f0* DAT_008be7f0;

#endif
