#ifndef GAME_C_CAMERA_CONTROL_INFO_H
#define GAME_C_CAMERA_CONTROL_INFO_H

#include "engine/MtObject.h"

namespace mercs {

// Probably the camera numbers used in each state of aiming. The property labels are Japanese; the constructor's
// parameter names are translations of them.
class cCameraControlInfo : public MtObject {
    MT_CLASS(cCameraControlInfo)

    cCameraControlInfo();
    cCameraControlInfo(const cCameraControlInfo& other);
    cCameraControlInfo(s32 flag, s32 tpsIdle, s32 tpsAim, s32 fpsAim, s32 scopeAim, s32 tpsFired, s32 fpsFired,
                       s32 tpsReload, s32 fpsReload, f32 aimStart);
    virtual ~cCameraControlInfo();
    virtual void vf10(MtPropertyList* list);
    void FUN_005c1594(); // empty

    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    f32 unk28;
};

} // namespace mercs

#endif
