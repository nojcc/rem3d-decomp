#ifndef GAME_U_WINDOW_H
#define GAME_U_WINDOW_H

#include "engine/cRemoteCall.h"
#include "game/uObjModel.h"

namespace mercs {

// Only what the players of a session tell each other about the window is declared.
class uWindow : public uObjModel {
    MT_CLASS(uWindow)

    class cPlNetSyncData {
      public:
        // A player climbs through it; the names of the members are the properties'.
        class cPlayerClimbOverSyncData : public cRemoteCall {
            MT_CLASS(cPlayerClimbOverSyncData)

            cPlayerClimbOverSyncData();
            virtual void vf10(MtPropertyList* list);

            s8 mPlayerAction;
            s8 mPlayerIndex;
        };
    };

    char unkD80[0xe70 - 0xd80];
};

} // namespace mercs

#endif
