#ifndef ENGINE_U_SCHEDULER_H
#define ENGINE_U_SCHEDULER_H

#include "engine/MtPropertyList.h"
#include "engine/cUnit.h"
#include "engine/rScheduler.h"

// Probably plays what a rScheduler holds. Where a property's label lacks the m, the member's name adds it; the names
// that no property gives are ours.
class uScheduler : public cUnit {
    MT_CLASS(uScheduler)

    // The state of one of the resource's tracks; the names are ours.
    struct Track {
        rScheduler::Track* mpData;
        u32 mType : 8;
        u32 unk04_8 : 24;
        MtObject* mpUnit;
        MtProperty mProperty;
    };

    uScheduler();
    virtual ~uScheduler();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20(); // probably plays the current frame and steps to the next
    virtual void vf3C();

    u32 FUN_0018a088();                                    // the length in frames
    void FUN_0018a0a4(bool changed);                       // probably applies the current frame to the units
    s32 FUN_0018a608(const MtDTI& type, const char* name); // the place of a unit's track in the list, or -1
    void FUN_0018b084();                                   // makes the tracks of the resource
    // The accessors of the properties.
    cResource* FUN_0018b060();
    void FUN_0018b2bc(rScheduler* resource); // probably sets the resource it plays
    u32 FUN_0018b334();                      // "Frame"
    void FUN_0018b344(u32 frame);
    f32 FUN_0018b384(); // "FrameF"
    void FUN_0018b40c(f32 frame);
    u32 FUN_0018b38c(); // "mMarkerNo"
    void FUN_0018b414(u32 no);
    f32 FUN_0018ac2c(); // "mMarkerFrame"
    void FUN_0018acf8(f32 frame);
    MtObject* FUN_0018b068(u32 no); // "mpUnitList"
    void FUN_0018b31c(MtObject* unit, u32 no);
    u32 FUN_0018a07c();
    void FUN_0018a084(u32 num);

    void FUN_0018b35c(bool value);
    void endTracks(); // ends the units of the tracks and frees both lists; the name is ours

    u32 mTrackNum;
    f32 mFrame;
    f32 mPrevFrame;
    f32 mSpeed;
    bool mPause;
    bool mLoop;
    bool mFloorFrame;
    bool mMarkerAdjust;
    Track* mpTrack;
    Track** mpUnitList;
    u32 mUnitNum;
    rScheduler* mpResource; // the name is ours
};

class uSchedulerEdit : public uScheduler {
    MT_CLASS(uSchedulerEdit)
};

#endif
