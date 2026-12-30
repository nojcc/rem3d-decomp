#ifndef GAME_C_MAJINI_STATE_NET_H
#define GAME_C_MAJINI_STATE_NET_H

#include "engine/MtPropertyList.h"
#include "engine/MtVector.h"

// What an enemy of the Majini class sends with the number of a state it enters. The classes' names are the
// registered ones; the members' are ours.
namespace mercs {

class uCharaBase;

class cMajiniStateBaseNet : public MtObject {
    MT_CLASS(cMajiniStateBaseNet)

    cMajiniStateBaseNet() : unk04(0) {
    }
    virtual void vf10(MtPropertyList* list);

    u32 unk04; // probably a random number
};

class cMajiniStateSideMoveBaseNet : public MtObject {
    MT_CLASS(cMajiniStateSideMoveBaseNet)

    cMajiniStateSideMoveBaseNet() : unk04(0), unk08(0) {
    }
    virtual void vf10(MtPropertyList* list);

    u32 unk04; // probably a random number
    u32 unk08; // probably whether it also turns
};

class cMajiniStateDamageBaseNet : public MtObject {
    MT_CLASS(cMajiniStateDamageBaseNet)

    cMajiniStateDamageBaseNet();
    virtual void vf10(MtPropertyList* list);
    void FUN_0053eb5c(uCharaBase* chara); // probably sets the flags from the character's

    u32 unk04; // probably a random number
    u32 unk08; // probably which of three ways
    u32 unk0C; // flags
};

class cMajiniStateDamageActionNet : public cMajiniStateDamageBaseNet {
    MT_CLASS(cMajiniStateDamageActionNet)

    cMajiniStateDamageActionNet();
    virtual void vf10(MtPropertyList* list);

    u32 unk10;  // probably the number of hits
    bool unk14; // probably whether the first comes from the front
    bool unk15; // probably whether the first is on the second player
};

class cMajiniStateGeoMoveBaseNet : public MtObject {
    MT_CLASS(cMajiniStateGeoMoveBaseNet)

    cMajiniStateGeoMoveBaseNet();
    virtual void vf10(MtPropertyList* list);

    u32 unk04; // probably a random number
    MtVector3 unk10;
    f32 unk20; // probably a direction
};

} // namespace mercs

#endif
