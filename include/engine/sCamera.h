#ifndef ENGINE_S_CAMERA_H
#define ENGINE_S_CAMERA_H

#include "engine/MtColor.h"
#include "engine/MtVector.h"
#include "engine/cSystem.h"

class uCamera;

// The system of the cameras. Only the members used are declared, and a vector that its constructor makes.
class sCamera : public cSystem {
    MT_CLASS(sCamera)

    class Viewport : public MtObject {
        MT_CLASS(Viewport)

        uCamera* mpCamera;
        char unk08[0x190];
    };

    char unk14[0x14];
    Viewport mViewport[8];
    char unkCE8[0x24];
    MtColor unkD0C;
    char unkD10[8];
    MtVector3 unkD18;
    char unkD28[0x64];
    // The members end here, at 0xd8c: the first member of a derived class fills the padding up to sizeof.
};

extern sCamera* DAT_008be7a8;

#endif
