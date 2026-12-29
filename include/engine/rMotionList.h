#ifndef ENGINE_R_MOTION_LIST_H
#define ENGINE_R_MOTION_LIST_H

#include "engine/cResource.h"

// The motions a model can play. What it holds is not declared yet.
class rMotionList : public cResource {
    MT_CLASS(rMotionList)

    char unk60[8];
};

#endif
