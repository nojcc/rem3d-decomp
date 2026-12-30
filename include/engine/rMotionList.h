#ifndef ENGINE_R_MOTION_LIST_H
#define ENGINE_R_MOTION_LIST_H

#include "engine/cResource.h"

// The motions a model can play. Little of what it holds is declared yet.
class rMotionList : public cResource {
    MT_CLASS(rMotionList)

    // One motion of the file. Only the member used is declared; the names are ours.
    struct Motion {
        char unk00[0x9c];
        u16 unk9C;
    };

    char unk60[8];
};

#endif
