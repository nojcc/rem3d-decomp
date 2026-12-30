#ifndef GAME_C_NET_ENEMY_SYNC_H
#define GAME_C_NET_ENEMY_SYNC_H

#include "engine/cRemoteProcedure.h"

namespace mercs {

// What sEnemy holds to send calls about the enemies to the other consoles, and to take theirs.
class cNetEnemySync : public cRemoteProcedure {
  public:
    // Probably which enemies a console lists. The names of the members are the properties'.
    class cEnemySyncData : public cRemoteCallWithAttribute<2> {
        MT_CLASS(cEnemySyncData)

        virtual void vf10(MtPropertyList* list);

        cEnemySyncData();
        virtual ~cEnemySyncData();

        u8 mDataSize;
        u16 mSerialID[6]; // the property list shows four of them
    };

    cNetEnemySync() {
        FUN_0025eb64(0x27f6, MtString(""));
    }
    virtual ~cNetEnemySync();
    virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);
};

} // namespace mercs

#endif
