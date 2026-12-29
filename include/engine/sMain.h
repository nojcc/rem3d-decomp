#ifndef ENGINE_S_MAIN_H
#define ENGINE_S_MAIN_H

#include "engine/MtPerformance.h"
#include "engine/MtSingleton.h"
#include "engine/cSystem.h"

#include <string.h>

extern const char DAT_008a4bd2[]; // the text of the build version

// Probably the main loop's frame timing and job threads.
class sMain : public cSystem {
    MT_CLASS(sMain)
    MT_SINGLETON(sMain)

    bool isPaused() const { // the name is ours
        bool paused = !unk50 && mPause;
        return paused;
    }
    f32 getFps() const { // the name is ours
        return mFps;
    }

    static const char* mBuildVersion;

    // Counts the frames of each second. The name is after its offset, and the names in it are ours.
    struct UnkF0 {
        void reset() {
            memset(this, 0, sizeof(*this));
            unk10.reset();
        }
        // Returns the frames a second.
        f32 update() {
            unk10.update();
            unk0 = unk10.unk08;
            unkC++;
            if (unk0 - unk4 > 1.0f) {
                unk8 = unkC / (unk0 - unk4);
                unk4 = unk0;
                unkC = 0;
            }
            return unk8;
        }

        // Updates the clock and returns its tick count.
        s64 restart() {
            unk10.update();
            return unk10.unk20.unk08;
        }

        f32 unk0; // the time now
        f32 unk4; // when the second began
        f32 unk8; // frames a second
        u32 unkC; // frames since then
        MtPerformance unk10;
    };

    sMain();
    virtual ~sMain();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(); // probably called once a frame
    virtual void vf20() {
    } // removed from every vtable in the image
    virtual void vf24() {
    } // removed from every vtable in the image
    virtual void vf28() {
    } // removed from every vtable in the image
    virtual void vf2C();
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();

    void FUN_00607f24(); // ResetFrame
    void FUN_00607f54(); // ResetTimer
    void setFrameWait(s8 wait);
    s8 getFrameWait() const;
    void FUN_00608010();
    void FUN_006080a8();
    bool FUN_006081d8(); // whether this is the thread that made the object
    void setJobThreadNum(u32 num);
    s32 FUN_00608c80();
    u32 FUN_00608cd0();
    void FUN_00608cd8();
    void FUN_00609310();
    void FUN_00609334();

    char unk14[4];
    u64 mTimer; // milliseconds since ResetTimer
    s64 unk20;  // the tick count at ResetTimer
    u32 mFrameTimer;
    f32 mFps;
    f32 mMaxFps;
    f32 mActualFps;
    s64 unk38; // the time passed, in ticks times mFps
    s64 unk40; // the time the frames have used, in the same unit
    s64 unk48; // the tick count at the last frame
    u32 unk50;
    bool unk54;
    bool unk55;
    s8 mFrameWait;
    bool mPause;
    bool unk58;
    bool unk59;
    f32 mDeltaTime; // in frames
    f32 mDeltaTimeBorder;
    f32 mDeltaTimeLimite;
    f32 mGlobalSpeed;
    f32 mDelayFrame;
    u32 unk70; // the id of the thread that made the object
    u32 unk74;
    char unk78[8];
    u32 unk80;
    u32 mJobThreadNum;
    u32 mDelayJobThreadNum;
    u64 mDelayJobWritePt;
    u64 mDelayJobReadPt;
    char unkA0[0x1c];
    u32 unkBC[6];
    u32 unkD4[6];
    UnkF0 unkF0;
    u32 mCPUCaps;
    u32 mCPUCoreNum;
    u32 mCPULogicalProcessorNum;
    bool unk16C;
    bool unk16D;
    char unk16E[0x102];
    u64 unk270; // ticks to leave out of unk280
    u64 unk278; // the sum of the values unk270 has had
    u64 unk280; // milliseconds since ResetTimer without them
    u64 unk288; // unk280 in frames
};

#endif
