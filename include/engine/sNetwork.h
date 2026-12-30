#ifndef ENGINE_S_NETWORK_H
#define ENGINE_S_NETWORK_H

#include "engine/MtNetObject.h"
#include "engine/MtSingleton.h"
#include "engine/Session.h"
#include "engine/Unk00692c00.h"

namespace nNetwork {
class Connect;
class Transport;
} // namespace nNetwork

// The engine's network system. Each program creates its own class derived from it, sNetworkManage, and this
// pointer holds that object. The members' names are the property labels'.
class sNetwork : public cSystem {
    MT_CLASS(sNetwork)
    MT_PLAIN_SINGLETON(sNetwork)

    // What the session keeps of the players, or null without a session.
    nNetwork::SessionDatabase* FUN_0071d9a0() const;
    s32 FUN_0071d90c() const;                   // probably the state of the connection
    void FUN_00692d1c(MtNetObject::Fatal* out); // probably copies the error
    // Takes a packet that a protocol received. Not inline.
    void FUN_00693194(u32 type, u32 arg1, const void* data, u32 size);
    void FUN_00693470(const MtNetObject::Fatal* error); // probably reports a session's error

    // These three are inline and read only sNetwork's data; whether sNetwork or sNetworkManage declares them is not
    // known. Their names are ours.
    bool hasId() const {
        nNetwork::SessionDatabase* info = FUN_0071d9a0();
        return info && (info->unk7A20 & 1);
    }
    u32 getId() const {
        if (!hasId()) {
            return 0;
        }
        nNetwork::SessionDatabase* info = FUN_0071d9a0();
        if (!info) {
            return 0;
        }
        return info->unk7A1C;
    }
    void send(s32 no) {
        if (mpSession) {
            mpSession->send(no);
        }
    }

    s32 mService;
    s32 mOption;
    u8 unk1C[0x10];
    MtNetObject* unk2C; // probably the service in use
    u8 unk30[0x2c];
    nNetwork::Session* mpSession;
    nNetwork::Connect* mpConnect;
    nNetwork::Transport* mpTransport;
    Unk00692c00 unk68; // its target is this object
    // Holds mCallback, 16 of sNetwork::Callback, and mReceiveBuffer.
    u8 unk70[0x14c];
    bool mBuffering;
    u32 mUnresponsiveLimit;
    bool mUseErrorEulaApplet;
    u32 unk1C8;
};

#endif
