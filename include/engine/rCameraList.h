#ifndef ENGINE_R_CAMERA_LIST_H
#define ENGINE_R_CAMERA_LIST_H

#include "engine/cResource.h"

// The camera motions of a file.
class rCameraList : public cResource {
    MT_CLASS(rCameraList)

    // The names of the two structures and of their members are ours.
    struct Motion {
        char unk00[0x10];
        u32 mFrameNum; // Probably
    };
    struct Header {
        char unk00[6];
        u16 mMotionNum;
        Motion* mpMotion[1]; // mMotionNum of them
    };

    Header* mpHeader;
    char unk64[4];
};

#endif
