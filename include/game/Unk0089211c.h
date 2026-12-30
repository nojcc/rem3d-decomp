#ifndef GAME_UNK_0089211C_H
#define GAME_UNK_0089211C_H

#include "engine/MtDTI.h"
#include "engine/cRemoteProcedure.h"

namespace mercs {

class uPlayer;
struct Unk00583d28; // what the calls carry; only passed on here
struct Unk005861f4;
struct Unk00586298;

// The names of the members of the three calls are ours.
class cPlayerDyingSyncData : public cRemoteCall {
    MT_CLASS(cPlayerDyingSyncData)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    cPlayerDyingSyncData() : unk08(0) {
        unk04 = 1;
    }
    virtual ~cPlayerDyingSyncData() {
    }

    u8 unk08;
};

class cPlayerRecoverySyncData : public cRemoteCall {
    MT_CLASS(cPlayerRecoverySyncData)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    cPlayerRecoverySyncData() : unk08(0) {
        unk04 = 0;
    }

    u16 unk08;
};

class cPlayerForceReloadSyncData : public cRemoteCall {
    MT_CLASS(cPlayerForceReloadSyncData)

    virtual void vf10(MtPropertyList* list);

    cPlayerForceReloadSyncData() {
        unk04 = 1;
    }
};

// What a player holds to send calls to the same player on the other consoles, and to take theirs. It has no
// registration of its own.
class Unk0089211c : public cRemoteProcedure {
  public:
    // These send the calls, while a session is on.
    void FUN_00582054(u8 state);
    void FUN_00582148(u16 value);
    void FUN_00582388();
    // These take the calls and pass them to the player.
    void FUN_005821bc(const Unk005861f4& data);
    void FUN_00582374(const Unk00586298& data);
    void FUN_005823f0(const Unk00583d28& data);
    void FUN_00582404();

    uPlayer* mpPlayer; // the name is ours
};

} // namespace mercs

#endif
