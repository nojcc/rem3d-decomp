#ifndef DEMO_C_SCOPE_CAMERA_H
#define DEMO_C_SCOPE_CAMERA_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

namespace app {

class cCameraBase : public MtObject {
    MT_CLASS(cCameraBase)

    cCameraBase();

    char unk04[0xa4];
};

class cScopeCamera : public cCameraBase {
    MT_CLASS(cScopeCamera)

    virtual ~cScopeCamera();

    char unkA8[0x10];
    MtVector3 unkB8;
    MtVector3 unkC8;
    MtVector3 unkD8;
};

} // namespace app

#endif
