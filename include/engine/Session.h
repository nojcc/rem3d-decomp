#ifndef ENGINE_SESSION_H
#define ENGINE_SESSION_H

#include "engine/MtDTI.h"
#include "engine/SessionDatabase.h"
#include "engine/Unk0026a528.h"

namespace nNetwork {

// The members' names are the property labels'.
class Session : public MtObject, public Unk0026a528 {
    MT_CLASS(Session)

    void send(s32 no) {
        if (mCurrentState == 3) {
            FUN_0026a528(no, 0.0f);
        }
    }

    u8 unk008[0xa08];
    SessionDatabase* mpDatabase;
    u8 unkA14[0x50];
    s32 mCurrentState;
    u8 unkA68[8];
};

} // namespace nNetwork

#endif
