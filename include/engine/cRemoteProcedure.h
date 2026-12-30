#ifndef ENGINE_C_REMOTE_PROCEDURE_H
#define ENGINE_C_REMOTE_PROCEDURE_H

#include <set>

#include "engine/MtStlAllocator.h"
#include "engine/MtString.h"
#include "engine/Unk00267658.h"
#include "engine/cRemoteCall.h"

// Sends calls to the same object of the other players of a session, and takes theirs.
// Not MT_CLASS: operator delete is not inline here.
class cRemoteProcedure : public MtObject {
    MT_CLASS_COMMON;
    static MyDTI DTI;
    static void operator delete(void* p);

    cRemoteProcedure();
    virtual ~cRemoteProcedure() {
        FUN_0025ebe8();
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    // The original has zero in the slot of vf1C: nothing is known of its body.
    virtual void vf1C();
    virtual bool vf20(cRemoteCall* call, u32 arg1, u32 arg2);
    virtual bool vf24(u32 arg1, u32 arg2);
    // Takes a call from another player; returns whether it was one of the class's.
    virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);
    virtual bool vf2C();

    void FUN_0025e3c0(u32 arg1, cRemoteCall& call, u32 size); // probably sends a call
    void FUN_0025eb64(u32 id, const MtString& name);          // probably registers it
    void FUN_0025ebe8();                                      // probably takes it out again
    bool FUN_0025ebfc(u32 no, cRemoteCall& call, u32 size);

    // What its strings are is not known.
    typedef MtStlAllocator<MtString> StringAllocator; // the name is ours
    std::set<MtString, std::less<MtString>, StringAllocator> unk04;
    char unk20[0xc];
    u32 unk2C;
    MtString unk30;    // the string given to FUN_0025eb64
    Unk00267658 unk34; // probably held while a call is taken
    char unk40[0x20];
};

#endif
