#ifndef GAME_S_DUO_MANAGER_H
#define GAME_S_DUO_MANAGER_H

#include "engine/MtNetObject.h"
#include "engine/MtSingleton.h"

namespace mercs {

// Probably whether two play together.
bool FUN_004bbb90();

// Probably keeps a list of objects to pass a session's events to: its functions have the arguments of
// nNetwork::SessionListener's.
class sDuoManager : public MtSingleton<sDuoManager> {
    MT_CLASS(sDuoManager)

    void FUN_005e0604();
    void FUN_005e07e0();
    void FUN_005e07f0();
    void FUN_005e1020(u32 id, u32 arg1);
    void FUN_005e142c(u32 arg0, u32 arg1);
    void FUN_005e1470(u32 id, u32 arg1);
    void FUN_005e175c(bool succeeded, const MtNetObject::Fatal* error);
    void FUN_005e17b8(bool succeeded, u32 arg1, const MtNetObject::Fatal* error);
    void FUN_005e1ee4(bool succeeded, const MtNetObject::Fatal* error);
    void FUN_005e1f40(bool succeeded, const MtNetObject::Fatal* error);
    void FUN_005e2914();
    void FUN_005e2948();
    void FUN_005e14b4();
    void FUN_005e2458();
    bool FUN_00714e44(const MtNetObject::Fatal* error) const;

    char unk18[2];
    u8 unk1A;
    u8 unk1B;
    char unk1C[0x80];
};

} // namespace mercs

#endif
