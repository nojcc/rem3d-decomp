#ifndef GAME_R_CAMERA_BASE_H
#define GAME_R_CAMERA_BASE_H

#include "engine/cResource.h"

namespace mercs {

class rCameraBase : public cResource {
    MT_CLASS(rCameraBase)

    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual u32 vf48() const;       // Probably the number of cameras
    virtual MtObject* vf4C(s32 no); // Probably the settings of one camera

    char unk60[0x18];
};

} // namespace mercs

#endif
