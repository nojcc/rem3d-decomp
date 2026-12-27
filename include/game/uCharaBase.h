#ifndef GAME_U_CHARA_BASE_H
#define GAME_U_CHARA_BASE_H

#include "game/cCharaStateManager.h"
#include "game/uGameModel.h"

namespace mercs {

// A word read as an integer or as a number. The names are ours.
union UnkValue {
    u32 i;
    f32 f;
};

// Three numbers that, unlike MtVector3, are copied and returned as a block: the angles a unit is turned by, and
// also a velocity. The name is ours.
struct __attribute__((aligned(8))) UnkAngle {
    f32 x, y, z;
    UnkValue unk0C; // probably padding

    UnkAngle() {
    }
    UnkAngle(const MtVector3& v) : x(v.x), y(v.y), z(v.z) {
        unk0C.f = 0.0f;
    }
    operator MtVector3() const {
        return MtVector3(x, y, z);
    }
};

// Objects a character points at whose classes are unknown.
class Unk005e9270 {
  public:
    void FUN_005e9270(bool flag, f32 value);

    char unk00[0x58];
    u8 unk58;
};

struct Unk005ed758 {
    char unk00[0xe9];
    u8 unkE9;
    u8 unkEA;
    char unkEB[0x246];
    u8 unk331;
};

class Unk005ed954 {
  public:
    void FUN_005ed954(bool on);
    Unk005ed758* FUN_005ed758(u32 id);

    char unk00[0x18];
    u8 unk18;
};

class Unk005c4e58 {
  public:
    void FUN_005c4e58(u32 arg1, s32 arg2, void* arg3);
};

class Unk005ac85c {
  public:
    void FUN_005ac85c(u32 request, const MtVector3& pos);
    void FUN_005ac7f8(u32 arg);
};

// A part of a character whose class is unknown. The names of its members and setters are ours.
struct UnkCF8 {
    char unk00[4];
    bool unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
    char unk08[0x3c];
    u32 unk44;
    char unk48[0x28];
    bool unk70;
    u8 unk71;
    char unk72[2];
    u32 unk74; // bit 0: probably whether it is on the ground
    char unk78[0xb8];
    bool unk130;

    void setUnk04(bool value);
    void setUnk71(bool value);
    void setUnk130(bool value);
    void putUnk130(bool value) { // the name is ours
        unk130 = value;
    }
    void putUnk70(bool value) { // the name is ours
        unk70 = value;
    }
    void putUnk71(bool value) { // the name is ours
        unk71 = value;
    }
};

struct UnkD14 {
    char unk00[4];
    u8 unk04;
    char unk05[0xb];
    bool unk10;

    void FUN_004ebc30();

    void setUnk04(bool value) { // the name is ours
        unk04 = value;
    }
    void reset() { // the name is ours
        unk04 = false;
        unk10 = false;
    }
};

// The base of the characters.
class uCharaBase : public uGameModel {
    MT_CLASS(uCharaBase)

    virtual void vf80() {
    } // removed from every vtable in the image
    virtual void vf84() {
    } // removed from every vtable in the image
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C() {
    } // removed from every vtable in the image
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();

    void FUN_004fafc8(const MtVector3& pos);
    void FUN_004fb548(u32 arg1, u32 arg2);
    void FUN_005a99a0();
    void FUN_004faed8(f32 value, u32 arg);
    uCharaBase* FUN_004f9f58(); // probably the other character of a grapple
    void FUN_004fbee4(u32 arg1, u32 arg2);
    bool FUN_0070dd3c() const; // probably whether it is of a certain class
    void FUN_0058789c();
    void turnAbout(UnkAngle angle) { // the name is ours
        FUN_00639fe4(angle.y);
    }
    void FUN_004fb7c0(u32 arg);
    void FUN_005ed948(); // probably turns unkCFC off
    bool FUN_006fcb10() const;
    void FUN_004fb04c(u32 arg1, u32 arg2);

    // Probably the ID in the registration of the object's class. The class is inferred from
    // the neighbours in the image, which are members of uCharaBase.
    u32 FUN_006fc83c() const;
    bool FUN_006fc884() const; // probably whether its time stands still

    char unkC9C[0x14];
    u32 unkCB0; // probably flags
    char unkCB4[8];
    u32 unkCBC;
    u8 unkCC0;
    u8 mArmor;
    char unkCC2[2];
    f32 mVitality;
    u32 unkCC8;
    f32 mMaxVitality;
    char unkCD0[0x20];
    cCharaStateManager* mStateManager;
    Unk005e9270* unkCF4;
    UnkCF8* unkCF8;
    Unk005ed954* unkCFC;
    Unk005ed954* unkD00;
    char unkD04[0x10];
    UnkD14* unkD14;
    Unk005c4e58* unkD18;
    Unk005ac85c* unkD1C;
    char unkD20[0x18];
};

f32 FUN_004e6230(f32 angle); // probably brings an angle into -pi to pi

// Probably the direction from one point to another, as seen by something that faces the angle.
f32 FUN_004e6390(const MtVector3& from, const MtVector3& to, f32 angle);

// Probably the angles the unit is turned by.

// The name is ours.
inline f32 getDirection(const MtVector3& from, const MtVector3& to, UnkAngle angle) {
    return FUN_004e6390(from, to, angle.y);
}

} // namespace mercs

#endif
