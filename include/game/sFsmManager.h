#ifndef GAME_S_FSM_MANAGER_H
#define GAME_S_FSM_MANAGER_H

#include "engine/MtPropertyList.h"
#include "engine/MtSingleton.h"
#include "game/cGameFlags.h"

namespace mercs {

// The system of the state machines. Only a part of its members is known.
class sFsmManager : public MtSingleton<sFsmManager> {
    MT_CLASS(sFsmManager)

    virtual void vf10(MtPropertyList* list);
    virtual ~sFsmManager();
    virtual void vf1C();

    // The flags of the group that T names, and their number, which cannot be set. The names are ours.
    template <class T> u32 getFlag(u32 no);
    template <class T> void setFlag(u32 value, u32 no);
    template <class T> u32 getFlagNum();
    void FUN_004a7878(u32 num); // the setter of the number

    char unk18[0x1008];
};

} // namespace mercs

#endif
