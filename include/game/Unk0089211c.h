#ifndef GAME_UNK_0089211C_H
#define GAME_UNK_0089211C_H

#include "engine/MtDTI.h"
#include "engine/MtVector.h"
#include "engine/cRemoteProcedure.h"

namespace mercs {

class uPlayer;
struct Unk00583d28; // what the calls carry; only passed on here
struct Unk005861f4;
struct Unk00586298;

// The names of the members of the three calls are ours.
class cPlayerDyingSyncData : public cRemoteCallWithAttribute<1> {
    MT_CLASS(cPlayerDyingSyncData)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    cPlayerDyingSyncData() : unk08(0) {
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
        mAttribute = 0;
    }

    u16 unk08;
};

class cPlayerForceReloadSyncData : public cRemoteCallWithAttribute<1> {
    MT_CLASS(cPlayerForceReloadSyncData)

    virtual void vf10(MtPropertyList* list);
};

extern const MtVector2 DAT_008be58c; // what a call's analog inputs start as

// The player's input, sent to the other consoles. The members' names are the properties'.
class cPlayerPadSyncData : public cRemoteCall {
    MT_CLASS(cPlayerPadSyncData)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    cPlayerPadSyncData()
        : mMoveAnalog(DAT_008be58c), mRotateAnalog(DAT_008be58c), mAimAnalog(DAT_008be58c), mWaistRotateX(0.0f),
          mIsRun(false), mIsAim(false) {
        mAttribute = 0;
    }

    MtVector2 mMoveAnalog;
    MtVector2 mRotateAnalog;
    MtVector2 mAimAnalog;
    f32 mWaistRotateX;
    bool mIsRun;
    bool mIsAim;
};

// What a player holds to send calls to the same player on the other consoles, and to take theirs. It has no
// registration of its own.
class Unk0089211c : public cRemoteProcedure {
  public:
    // id is probably what the calls are sent under.
    Unk0089211c(uPlayer* player, u32 id);

    // These send the calls, while a session is on.
    void FUN_00582054(u8 state);
    void FUN_00581f00(); // sends the input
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
