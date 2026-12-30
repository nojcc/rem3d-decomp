#ifndef GAME_R_MISSION_H
#define GAME_R_MISSION_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace mercs {

// What a mission is made of. The names of the members are the properties' where they have one; the others are ours.
class rMission : public cResource {
    MT_CLASS(rMission)

    rMission();
    virtual ~rMission();
    virtual void vf10(MtPropertyList* list);

    u32 mVersion;
    f32 unk64;        // the time limit
    u32 unk68;        // the highest rate at which enemies appear
    MtArray unk6C;    // the kinds of enemies that are placed
    MtArray unk80;    // the weapons that are dropped
    cResource* unk94; // a resource of the survival mode
    f32 unk98;        // the correction of the skill points
    bool unk9C;       // no message at the mission's start
    u32 mClearScoreSolo[5];
    u32 mClearScoreDuo[5];
    u32 unkC8; // how many enemies think
};

} // namespace mercs

#endif
