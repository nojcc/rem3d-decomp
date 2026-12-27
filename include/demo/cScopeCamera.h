#ifndef DEMO_C_SCOPE_CAMERA_H
#define DEMO_C_SCOPE_CAMERA_H

#include "demo/cCameraBase.h"

namespace app {

class cScopeCamera : public cCameraBase {
    MT_CLASS(cScopeCamera)

    virtual ~cScopeCamera();
    virtual rCameraBase* vf38();

    char unkA8[0x10];
    MtVector3 unkB8;
    MtVector3 unkC8;
    MtVector3 unkD8;
};

} // namespace app

#endif
