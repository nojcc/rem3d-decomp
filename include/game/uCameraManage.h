#ifndef GAME_U_CAMERA_MANAGE_H
#define GAME_U_CAMERA_MANAGE_H

#include "engine/MtArray.h"
#include "engine/uCamera.h"
#include "engine/uCoord.h"

namespace mercs {

class cCameraBase;

class uCameraManage : public uCamera {
    MT_CLASS(uCameraManage)

    virtual void vf20();
    virtual void vf48();

    void FUN_005bd1e8(u32 arg);
    s32 FUN_005bdbb0(); // probably its state

    // Sets or clears a bit of mFlag.
    void FUN_005be9a4(u32 no, bool on);
    // These two have no address: the names are ours.
    bool isFlag(u32 no) const {
        return (mFlag[no >> 5] & (1 << (no & 31))) != 0;
    }
    void setFlag(u32 no, bool on) {
        FUN_005be9a4(no, on);
    }
    // The camera at an index of mCamera, or null.
    cCameraBase* FUN_005becf0(u32 no);

    char unkD0[4];
    uCoord* mpParent;
    char unkD8[0xc];
    s32 mPadNo;
    char unkE8[0x44];
    s32 mCameraIdx;
    char unk130[4];
    MtArray mCamera;
    u32 unk148;
    char unk14C[8];
    s32 unk154;
    char unk158[0x34];
    u32 mFlag[1];
    s32 unk190; // a count that stops at 3
    char unk194[0x2c];
};

} // namespace mercs

#endif
