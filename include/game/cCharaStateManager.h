#ifndef GAME_C_CHARA_STATE_MANAGER_H
#define GAME_C_CHARA_STATE_MANAGER_H

#include "engine/MtObject.h"
#include "engine/cRemoteProcedure.h"

namespace mercs {

class cCharaStateBase;
class uCallThink;
class uCharaBase;

// The remote procedure of a cCharaStateManager: it takes the cStateSyncData calls. Only the members used are
// declared; the name is ours.
class Unk00517414 : public cRemoteProcedure {
  public:
    Unk00517414(uCharaBase* owner, u32 id);
    virtual ~Unk00517414();
    virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);

    uCharaBase* mpChara; // the name is ours
};

// Probably holds the state a character is in.
class cCharaStateManager : public MtObject {
    MT_CLASS(cCharaStateManager)

    cCharaStateManager(u32 arg);                            // a player passes 1; probably the kind of its owner
    void FUN_00517a84(u32 no);                              // called with the number uCharaBase keeps at unkCC0
    void FUN_00516534(const MtDTI* const* states, u32 num); // probably sets the states of the numbers
    void FUN_00518108();
    void FUN_005181e8();
    void FUN_00518164(uCharaBase* owner, uCallThink* think);            // probably sets what drives it
    void FUN_005180e4(Unk00517414* procedure);                          // probably replaces the one it has
    u32 FUN_00700f08() const;                                           // probably the ID of the state's class
    u8 FUN_00700ef8() const;                                            // probably the kind of what drives it
    void FUN_005175e0(const MtDTI* state, u32 arg1, const void* param); // probably requests a state

    void FUN_00518514(u32 state, u32 arg1, const void* param); // probably enters the state of a number

    char unk04[0x10];
    cCharaStateBase* unk14; // probably the state it is in
    char unk18[0x24];
    u32 unk3C;
    u32 unk40;
    char unk44[0x30];
};

} // namespace mercs

#endif
