#ifndef GAME_U_MERCE_ENEMY_H
#define GAME_U_MERCE_ENEMY_H

#include "game/uEnemyBase.h"
#include "game/uMerceThink.h"

namespace mercs {

// A part of an enemy whose class is unknown.
class Unk005c6668 {
  public:
    void FUN_005c6668();
};

class uMerceEnemy : public uEnemyBase {
    MT_CLASS(uMerceEnemy)

    virtual void vfC0();
    virtual void vfC4() {
    } // empty here; uMajini's vtable has a function
    virtual void vfC8(u32 arg1, u32 arg2, u32 arg3);
    virtual void vfCC() {
    } // removed from every vtable in the image
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC(u32 arg, u32 arg2);
    virtual void vfE0();
    virtual void vfE4() {
    } // removed from every vtable in the image
    virtual void vfE8() {
    } // removed from every vtable in the image
    virtual void vfEC() {
    } // removed from every vtable in the image
    virtual void vfF0() {
    } // removed from every vtable in the image
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();

    void FUN_004f7e14(s8 layer, u16 no, f32 interp, f32 speed, f32 frame, u32 attr); // probably sets a motion
    void FUN_004f8efc();
    void FUN_004f9dac();
    void FUN_004f9dc0(u32 arg);
    void FUN_004fabac();
    void FUN_004faeac();
    void FUN_004fb004();
    void FUN_004fb998();
    void FUN_004f9c58();
    void FUN_004f9cec(u32 arg1, u32 arg2, bool flag);
    void FUN_004f7dd8(s8 layer, u16 no, f32 interp, f32 speed, f32 frame, u32 attr); // probably sets a motion
    void setUnk1194(u32 value) {
        u32 old = unk1194;
        unk1198 = old;
        unk1194 = value;
    }
    void setUnk1128(const MtVector3& pos) {
        unk1128 = pos;
    }
    void setUnk1124(f32 direction) {
        unk1124 = direction;
    }
    void FUN_004f87e0(const MtVector3& pos, u32 arg);
    void FUN_004faac8();
    bool FUN_004fb9c4();
    uCharaBase* FUN_004fcd1c(u32 no);                          // probably the player of a number
    bool FUN_004fc878(uCharaBase* target, u32 arg1, u32 arg2); // probably whether an attack hits
    void* FUN_004fab58();
    void FUN_004f3bbc(void* target);
    u32 FUN_004f8518(u32 range); // probably a random number below range
    bool FUN_004f1ea0(const MtVector3& from, const MtVector3& to);
    f32 FUN_004e6cb4(const MtVector3& pos); // probably the direction to a point
    void FUN_004f90e0();
    void FUN_004f9e5c();
    void FUN_004fa7a0(u32 arg1, u32 arg2, u32 arg3);
    void FUN_004f9de0();
    void FUN_004f8160();
    void FUN_004ed208(f32 value);

    char unk1110[0x14];
    f32 unk1124;
    MtVector3 unk1128;
    u8 unk1138; // probably the kind of damage
    char unk1139[0x17];
    u8 unk1150;
    char unk1151[3];
    u32 unk1154; // probably the kind of action
    char unk1158[0x2c];
    u8 unk1184;
    char unk1185[3];
    u32 unk1188; // probably flags of the last damage
    char unk118C[8];
    u32 unk1194;
    u32 unk1198; // the value unk1194 had before
    char unk119C[0x84];
    uMerceThink* unk1220; // what thinks for it
    u32 unk1224;          // probably a level
    char unk1228[0x1c];
    f32 unk1244;
    f32 unk1248;
    char unk124C[0x14];
    MtVector3 unk1260;
    char unk1270[4];
    u32 unk1274;
    Unk005c6668 unk1278;
    char unk1279[0x10b];
    // The members end here, at 0x1384: the first member of a derived class fills the padding up to sizeof.
};

} // namespace mercs

#endif
