#ifndef ENGINE_UNK_008BE7F0_H
#define ENGINE_UNK_008BE7F0_H

#include "engine/MtNetObject.h"
#include "engine/Session.h"

// Probably the program's network manager. The names of its inline functions are ours.
class Unk008be7f0 {
  public:
    nNetwork::SessionDatabase* FUN_0071d9a0() const;
    u32 FUN_005e2e24(); // probably which of two sides or modes is in force
    // Takes a packet that a protocol received. Not inline.
    void FUN_00693194(u32 type, u32 arg1, const void* data, u32 size);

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
    void send(s32 no) {
        if (mpSession) {
            mpSession->send(no);
        }
    }
    void setCount(s32 count) {
        unk1D8 = count;
    }

    u8 unk000[0x5c];
    nNetwork::Session* mpSession; // the property label's name
    u8 unk060[0x170];
    bool unk1D0;
    u8 unk1D1[7];
    s32 unk1D8;
    const MtNetObject::Fatal* mpError; // the name is ours
    bool unk1E0;
};

extern Unk008be7f0* DAT_008be7f0;

#endif
