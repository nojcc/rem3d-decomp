#ifndef ENGINE_UNK006911C4_H
#define ENGINE_UNK006911C4_H

#include "engine/Unk00267658.h"

#include <string.h>

// Probably functions of the sound library.
void FUN_003a2710(s8 bus); // probably removes the bus's effect
void FUN_003a2db4(s8 bus, bool enable);
void FUN_003a2e44(s8 bus, f32 volume);
void FUN_003a2e78(s8 bus, void (*callback)(s32** channels, u32 samples, void* arg), void* arg);

// An effect on one of the sound library's buses: probably the reverb.
class Unk006911c4 {
  public:
    struct Param {
        u32 mInitialDelay;
        u32 mReverbDelay;
        u32 mRoomSize;
        u32 mReverbTime;
        f32 mHighDamping;
        f32 mDensity;
        f32 mERLevel;
        f32 mFRLevel;

        // The values a reverb starts from. The name is ours.
        void reset() {
            mInitialDelay = 25;
            mReverbDelay = 20;
            mRoomSize = 30;
            mReverbTime = 2000;
            mHighDamping = 0.2f;
            mDensity = 0.7f;
            mERLevel = -6.0f;
            mFRLevel = -6.0f;
        }
    };

    Unk006911c4() {
        unk30 = 0;
        unk38 = 0;
        unk3C = 0;
        unk54 = 0;
        unkAC = 0;
    }

    // Processes one frame of the bus under the lock.
    static void FUN_006911c4(s32** channels, u32 samples, void* arg);
    void FUN_001001c4(s32** channels, u32 samples);
    void FUN_006911f8(const Param& param);

    // The names of the helpers from here on are ours.
    void sendParam(const Param& param) {
        unkA0.FUN_0080a9f0();
        FUN_006911f8(param);
        unkA0.FUN_0080aa64();
    }
    // Clears the four work buffers.
    void clearBuffers() {
        memset(unk30, 0, unk20 * sizeof(s32));
        memset(unk38, 0, unk24 * sizeof(s32));
        memset(unk3C, 0, unk24 * sizeof(s32));
        memset(unk54, 0, unk28 * sizeof(s32));
    }
    // Sets the effect on a bus and remembers which.
    void attach(s32 bus) {
        s8 id = bus;
        FUN_003a2e78(id, &FUN_006911c4, this);
        unkAC = id;
    }
    void detach() {
        FUN_003a2710(unkAC);
    }

    char unk00[0x20];
    u32 unk20;
    u32 unk24;
    u32 unk28;
    char unk2C[0x4];
    s32* unk30;
    u32 unk34;
    s32* unk38;
    s32* unk3C;
    char unk40[0x14];
    s32* unk54;
    char unk58[0x48];
    Unk00267658 unkA0;
    s8 unkAC;
    char unkAD[0x3];
};

#endif
