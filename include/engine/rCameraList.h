#ifndef ENGINE_R_CAMERA_LIST_H
#define ENGINE_R_CAMERA_LIST_H

#include "engine/MtStream.h"
#include "engine/cResource.h"

// The camera motions of a file. The names of the members are ours.
class rCameraList : public cResource {
    MT_CLASS(rCameraList)

    // The names of the two structures and of their members are ours.
    struct Motion {
        char unk00[0x10];
        u32 mFrameNum; // Probably
        char unk14[8];
        u8* mpData[4]; // offsets from the header in the file
    };
    // The names of the members are ours.
    struct Header {
        u32 mMagic; // "LCM"
        u16 mVersion;
        u16 mMotionNum;
        Motion* mpMotion[1]; // mMotionNum of them
    };

    rCameraList() {
        mAttr = 0x12;
        mpHeader = 0;
    }
    virtual ~rCameraList();
    virtual const char* getExt() const {
        return "lcm";
    }
    virtual bool vf2C(MtStream& stream);

    // The motion of that number, or 0. The name is ours.
    Motion* getMotion(u32 no) const {
        return mpHeader ? (no < mpHeader->mMotionNum ? mpHeader->mpMotion[no] : 0) : 0;
    }

    Header* mpHeader;
    char unk64[4];
};

#endif
