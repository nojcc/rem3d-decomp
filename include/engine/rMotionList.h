#ifndef ENGINE_R_MOTION_LIST_H
#define ENGINE_R_MOTION_LIST_H

#include "engine/cResource.h"

// The motions a model can play. Little of what it holds is declared yet.
class rMotionList : public cResource {
    MT_CLASS(rMotionList)

    // What a sequence says for a number of frames. The names of what the file holds are ours.
    struct SequenceKey {
        u32 value;
        s32 frames;
    };
    struct Sequence {
        u16 unk00[0x12]; // probably the numbers that the bits of the values stand for
        u16 unk24;
        char unk26[0x1a];
        s32 mKeyNum;
        SequenceKey* mpKey;
    };

    // One motion of the file. Only what is read is declared.
    struct Motion {
        char unk00[8];
        u32 mFrameNum;
        s32 unk0C; // below 0 sets bit 2 of a playing motion's mAttr
        char unk10[0x20];
        Sequence mSequence[4];
    };

    struct Header {
        char unk00[6];
        u16 mNum;
        Motion* mpMotion[1]; // mNum of them
    };

    // The motion numbered no, or null. The name is ours.
    Motion* getMotion(u32 no) const {
        if (no < mpData->mNum) {
            return mpData->mpMotion[no];
        }
        return 0;
    }

    Header* mpData;
    char unk64[4];
};

#endif
