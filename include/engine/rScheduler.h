#ifndef ENGINE_R_SCHEDULER_H
#define ENGINE_R_SCHEDULER_H

#include "engine/cResource.h"

class rScheduler : public cResource {
    MT_CLASS(rScheduler)

    // The loaded data: tracks of keys. The names of the types and fields are ours.
    struct Key {
        u32 mFrame : 24;
        u32 unk00_24 : 8;
    };
    // The names of the members are ours.
    struct Track {
        static const u32 TYPE_UNIT = 2; // the track works on a unit; the name is ours

        u32 mType : 8;
        u32 unk00_8 : 8;
        u32 mKeyNum : 16;
        u32 unk04;
        const char* mpName;
        const MtDTI* mpDTI;
        Key* mpKey;
        u32 unk14;
    };
    // The names of the members are ours.
    struct Header {
        u32 unk00;
        u16 unk04;
        u16 mTrackNum;
        u32 unk08;
        u32 mFrameMax : 24;
        u32 mFloorFrame : 1;
        u32 unk0C_25 : 7;
        u32 mMarkerTrack; // 0 for none
        const char* mpString;
        Track mTrack[1];
    };

    virtual u32 vf40();  // the number of tracks
    virtual u32 vf44();  // the length in frames
    virtual bool vf48(); // probably whether only whole frames are played

    Track* FUN_0014c1b0(); // the track of markers, null if there is none

    Header* mpData;
    u32 unk64;
};

#endif
