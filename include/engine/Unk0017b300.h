#ifndef ENGINE_UNK_0017B300_H
#define ENGINE_UNK_0017B300_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"

// The collision filter that the tests here and uCnsIK pass. The name is ours.
static const u32 COLLISION_FILTER = 0x3fffffff;

// The parameters of a collision test. The name is the constructor's address: the class is not registered.
struct Unk0017b300 {
    typedef void (MtObject::*Func)();

    Unk0017b300(u32 type, u32 filter, Func func, u32 a, u32 b, u32 c, u32 d, u32 groupBit, u32 e, bool f);
    Unk0017b300& operator=(const Unk0017b300& other);
    // Sets the type, the filter, the group bit and the byte at 0xbf; the last argument is not read.
    void FUN_0017b0a0(u32 type, u32 filter, u32 groupBit, u32 unused);

    u32 unk00; // "CollisionType"
    u32 unk04; // "CollisionCheckGroupBit"
    u32 unk08; // "CollisionFilter"
    char unk0C[0xbc];
};

extern const Unk0017b300 DAT_0090f888;

#endif
