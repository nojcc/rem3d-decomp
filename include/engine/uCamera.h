#ifndef ENGINE_U_CAMERA_H
#define ENGINE_U_CAMERA_H

#include "engine/cUnit.h"

class uCamera : public cUnit {
    MT_CLASS(uCamera)

    virtual ~uCamera();

    char unk30[0xa0];
};

class uOrthoCamera : public uCamera {
    MT_CLASS(uOrthoCamera)

    virtual ~uOrthoCamera();

    char unkD0[8];
};

#endif
