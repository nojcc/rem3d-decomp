#ifndef ENGINE_UNK_0017B300_H
#define ENGINE_UNK_0017B300_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"
#include "engine/sCollision.h"

// The collision filter that the tests here and uCnsIK pass. The name is ours.
static const u32 COLLISION_FILTER = 0x3fffffff;

// The parameters of a collision test. The name is the constructor's address: the class is not registered.
struct Unk0017b300 {
    typedef void (MtObject::*Func)();
    // Probably asked whether to keep a hit. The arguments and the result are those of the calls through unk28 at
    // 0x161454 and 0x169970: an SbcInfo and unk30, and a result tested against zero. A reference is a guess.
    typedef bool (MtObject::*Unk28)(sCollision::SbcInfo& info, u32 value);

    // Four words that are copied together.
    struct Unk98 {
        u32 unk00[4];
    };

    Unk0017b300(u32 type, u32 filter, Func func, u32 a, u32 b, u32 c, u32 d, u32 groupBit, u32 e, bool f);
    Unk0017b300(const Unk0017b300& other);
    Unk0017b300& operator=(const Unk0017b300& other);
    void FUN_0017b088(MtObject* object, Func func, MtObject* value);
    // Sets the type, the filter, the group bit and the byte at 0xbf; the last argument is not read.
    void FUN_0017b0a0(u32 type, u32 filter, u32 groupBit, u32 unused);
    void FUN_0017b0b4(u32 value, u32 other, bool first, bool second);
    void FUN_0017b0cc(bool value, f32 length);
    void FUN_0017b128(f32 length, f32 radius);
    Unk98* FUN_006bab4c();
    bool FUN_006bab54() const; // whether unk70 is 1
    bool FUN_006bab6c() const; // whether unk70 is 2
    MtVector3* FUN_006bab88();
    // Calls unk28 on unk24. Without an object the answer is yes.
    bool FUN_006bab90(sCollision::SbcInfo& info) const;

    u32 unk00; // "CollisionType"
    u32 unk04; // "CollisionCheckGroupBit"
    u32 unk08; // "CollisionFilter"
    u32 unk0C;
    u32 unk10;
    MtObject* unk14; // probably the object unk18 is called on
    Func unk18;
    MtObject* unk20; // probably handed to unk18; its type is a guess
    MtObject* unk24; // the object unk28 is called on
    Unk28 unk28;
    u32 unk30; // handed to unk28
    u32 unk34;
    const sCollision::Sbc* unk38; // with unk34 at 1, an sbc that FUN_001732a4 leaves out
    u32 unk3C;
    bool unk40;
    u32 unk44; // flags
    u32 unk48;
    u32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    u32 unk70;
    MtVector3 unk78;
    MtVector3 unk88;
    Unk98 unk98;
    MtVector3 unkA8;
    bool unkB8;
    bool unkB9;
    bool unkBA;
    bool unkBB;
    bool unkBC;
    bool unkBD;
    bool unkBE;
    bool unkBF;
    bool unkC0;
    bool unkC1;
    bool unkC2;
};

extern const Unk0017b300 DAT_0090f888;

#endif
