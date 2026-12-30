#ifndef GAME_S_NETWORK_MANAGE_H
#define GAME_S_NETWORK_MANAGE_H

#include "game/cSessionListener.h"
#include "engine/sNetwork.h"

namespace mercs {

class uPlayer;

// The program's network system. The names of its inline functions are ours.
class sNetworkManage : public sNetwork {
    MT_CLASS(sNetworkManage)

    static sNetworkManage* getInstance() {
        return static_cast<sNetworkManage*>(sNetwork::getInstance());
    }

    u32 FUN_005e2e24();  // probably which of two sides or modes is in force
    bool FUN_005e37fc(); // probably whether a session is on
    bool FUN_005e35cc();
    u32 FUN_005e2de0();                // probably the player's serial ID
    uPlayer* FUN_005e3894(u32 serial); // the player with the serial number, or null

    void setError(const MtNetObject::Fatal* error) {
        mpError = error;
        unk1E0 = true;
        if (error->mNative == static_cast<s32>(0xc9411002)) {
            unk1D0 = true;
        }
        if (error->mNative == static_cast<s32>(0x80000000) && error->mCause == 3) {
            unk1D0 = true;
        }
    }
    void setCount(s32 count) {
        unk1D8 = count;
    }

    u32 unk1CC;
    bool unk1D0;
    cSessionListener unk1D4; // the program's listener, which the constructor gives to the session
    s32 unk1D8;
    const MtNetObject::Fatal* mpError; // the name is ours
    bool unk1E0;
    s32 unk1E4;
};

} // namespace mercs

#endif
