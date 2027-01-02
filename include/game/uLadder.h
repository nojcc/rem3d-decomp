#ifndef GAME_U_LADDER_H
#define GAME_U_LADDER_H

#include "engine/cRemoteCall.h"
#include "game/Unk005f22e0.h"
#include "game/uObjModel.h"

namespace mercs {

// Only what the ladder's states use is declared.
class uLadder : public uObjModel {
    MT_CLASS(uLadder)

    // What the players of a session tell each other about the ladder.
    class cPlNetSyncData {
      public:
        // A player moves on it; the name of the member is the property's.
        class cPlayerMoveSyncData : public cRemoteCall {
            MT_CLASS(cPlayerMoveSyncData)

            cPlayerMoveSyncData();
            virtual void vf10(MtPropertyList* list);

            s8 mPlayerIdx;
        };
    };

    bool FUN_0059f15c(s32 id); // probably whether the ID is not one of a certain kind

    Unk005f22e0 unkD80;
    Unk005f22e0 unkD90;
    u32 unkDA0;
    u32 unkDA4;
    s8 unkDA8;
    char unkDA9[0xb];
    s32 unkDB4;
    u8 unkDB8;
    char unkDB9[3];
    u32 unkDBC;
    s32 unkDC0;
    u32 unkDC4;
    Unk005f22e0 unkDC8;
    char unkDD8[8];
};

} // namespace mercs

#endif
