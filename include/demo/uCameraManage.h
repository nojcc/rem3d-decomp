#ifndef DEMO_U_CAMERA_MANAGE_H
#define DEMO_U_CAMERA_MANAGE_H

#include "engine/MtArray.h"
#include "engine/uCamera.h"
#include "engine/uCoord.h"

namespace app {

class cCameraBase;

class uCameraManage : public uCamera {
    MT_CLASS(uCameraManage)

    virtual void vf20();
    virtual MtMatrix vf40();
    virtual MtMatrix vf44();
    virtual void vf48();

    // Sets or clears a bit of mFlag.
    void FUN_0043de28(u32 no, bool on);
    // These two have no address: the names are ours.
    bool isFlag(u32 no) const {
        return (mFlag[no >> 5] & (1 << (no & 31))) != 0;
    }
    void setFlag(u32 no, bool on) {
        FUN_0043de28(no, on);
    }
    // The camera at an index of mCamera, or null.
    cCameraBase* FUN_0043e174(u32 no);

    char unkD0[4];
    uCoord* mpParent;
    char unkD8[0xc];
    s32 mPadNo;
    char unkE8[0x44];
    s32 mCameraIdx;
    char unk130[4];
    MtArray mCamera;
    char unk148[0xc];
    s32 unk154;
    char unk158[0x34];
    u32 mFlag[1];
    char unk190[0x30];
};

} // namespace app

#endif
