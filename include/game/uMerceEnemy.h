#ifndef GAME_U_MERCE_ENEMY_H
#define GAME_U_MERCE_ENEMY_H

#include "game/classId.h"
#include "game/getPosition.h"
#include "game/uEnemyBase.h"
#include "game/uMerceThink.h"

namespace mercs {

// What FUN_004ef5f0 finds in front of the enemy. The name is ours.
struct UnkWallHit {
    MtVector3 unk00[3]; // probably the triangle that was hit
    u32 unk30[4];
    u32 unk40; // probably its attributes
};

// Probably the damage of a hit by how close it came from, and by that of no one.
extern const f32 DAT_00814304[4];

class uMerceEnemy : public uEnemyBase {
    MT_CLASS(uMerceEnemy)

    static const u32 ATTACK_NUM = 60; // the attack numbers that may have a part; the name is ours

    uMerceEnemy();
    virtual ~uMerceEnemy();

    virtual void vfC0();
    virtual void vfC4() {
    } // empty here; uMajini's vtable has a function
    virtual void vfC8(u32 arg1, u32 arg2, u32 arg3);
    virtual void vfCC() {
    } // removed from every vtable in the image
    virtual bool vfD0(const Unk00498bf0& hit);           // probably takes a hit
    virtual void vfD4(const Unk00498bf0& hit);           // probably counts the hit's damage
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value); // probably changes the damage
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

    // These set the motion of a layer, unless the last argument is set and it already plays.
    void FUN_004f7d8c(u32 layer, u16 no, u32 attr, f32 interp, f32 frame, f32 speed, u32 keep);
    void FUN_004f7dd8(u32 layer, u16 no, f32 interp, f32 frame, f32 speed, u32 keep);
    void FUN_004f7e14(u32 layer, u16 no, f32 interp, f32 frame, f32 speed, u32 keep);
    // The target, if it is a player. The name is ours.
    uCharaBase* getTargetPlayer() const {
        uCharaBase* target = static_cast<uCharaBase*>(mpTarget);
        uCharaBase* player = 0;
        if (target && isPlayerId(target->FUN_006fc83c())) {
            player = static_cast<uCharaBase*>(mpTarget);
        }
        return player;
    }
    void FUN_004f8efc(); // probably lets go of the player it targets
    void FUN_004f9dac();
    void FUN_004f9dc0(u32 arg);
    void FUN_004fabac();
    void FUN_004faeac();
    void FUN_004fb004();
    void FUN_004fb998();
    void FUN_004f9c58();
    void FUN_004f9cec(u32 arg1, u32 arg2, bool flag);
    void FUN_004ef214(f32 value); // sets mMaxVitality to the value without its fraction
    // Probably the damage of a hit from the attacker: ranges holds three squared distances. The name is ours.
    f32 getRangeDamage(const uCharaBase* attacker, const f32* ranges) const {
        u32 i = 0;
        if (attacker) {
            MtVector3 offset = getPosition(attacker) - getPosition(this);
            for (; i < 3; i++) {
                if (offset.lengthSq() < ranges[i]) {
                    break;
                }
            }
        }
        return DAT_00814304[i];
    }
    // Starts the time in which damage adds up, probably. The name is ours.
    void startDamageCount() {
        unk1160 = 0.2f;
    }
    // Adds to the damage counted; at 100 the count starts over and the enemy flinches. The name is ours.
    bool countDamage(f32 damage) {
        unk115C += damage;
        if (unk115C >= 100.0f) {
            unk1186 = true;
            unk115C = 0.0f;
            return true;
        }
        return false;
    }
    f32 getParasResist(u32 no) const { // the name is ours
        return unkD94[no];
    }
    void FUN_004f8f6c(const Unk00498bf0& hit, u32 arg); // probably keeps what kind of damage the hit does
    void FUN_004faa68();
    void setUnk1194(u32 value) {
        u32 old = unk1194;
        unk1198 = old;
        unk1194 = value;
    }
    void setUnk1128(const MtVector3& pos) {
        unk1128 = pos;
    }
    MtVector3 getUnk1128() const {
        return unk1128;
    }
    void setUnk1124(f32 direction) {
        unk1124 = direction;
    }
    void FUN_004f87e0(const MtVector3& pos, u32 arg);
    void FUN_004faac8();
    // Probably looks for a wall in front, within a length and at a height.
    bool FUN_004ef5f0(u32 kind, UnkWallHit* hit, MtVector3* pos, f32 length, f32 height);
    void FUN_004f1e90(u32 flags); // sets bits of the word at 0xd34
    void FUN_004f2f6c();
    bool FUN_004f3304(uCharaBase* target);
    uCharaBase* FUN_004fb67c();
    // Probably the side of the enemy a point is on, as one of four.
    u32 FUN_004fc714(const MtVector3& from, const MtVector3& to, f32 angle);
    bool FUN_004fb9c4();
    uCharaBase* FUN_004fcd1c(u32 no);                          // probably the player of a number
    bool FUN_004fc878(uCharaBase* target, u32 arg1, u32 arg2); // probably whether an attack hits
    uCharaBase* FUN_004fab58();
    void FUN_004f3bbc(uCharaBase* target);
    u32 FUN_004f8518(u32 range); // probably a random number below range
    bool FUN_004f1ea0(const MtVector3& from, const MtVector3& to);
    f32 FUN_004e6cb4(const MtVector3& pos); // probably the direction to a point
    void FUN_004f90e0();
    void FUN_004f9e5c();
    void FUN_004fa7a0(u32 arg1, u32 arg2, u32 arg3);
    void FUN_004f9de0();
    void FUN_004f8160();
    void FUN_004ed208(f32 value);
    bool FUN_004f8124(u32 shift); // probably a random check
    u32 FUN_004fcd9c(u32 no);     // entry no of unk119C, or zero
    void FUN_004fcc18(u32 arg, const MtVector3& pos, f32 value1, f32 value2);
    bool FUN_004fc3f4();

    char unk1110[0x14];
    f32 unk1124;
    MtVector3 unk1128;
    u8 unk1138; // probably the kind of damage
    char unk1139[0x17];
    u8 unk1150;
    char unk1151[3];
    u32 unk1154; // probably the kind of action
    char unk1158[4];
    f32 unk115C; // probably the damage counted so far
    f32 unk1160; // probably a time
    char unk1164[0x20];
    u8 unk1184;
    u8 unk1185;
    bool unk1186;
    u8 unk1187;
    u32 unk1188; // probably flags of the last damage
    char unk118C[8];
    u32 unk1194;
    u32 unk1198;  // the value unk1194 had before
    u32* unk119C; // probably the parts of its motions
    u32 unk11A0;  // how many there are
    char unk11A4[0x7c];
    uMerceThink* unk1220; // what thinks for it
    u32 unk1224;          // probably a level
    char unk1228[0x1c];
    f32 unk1244;
    f32 unk1248;
    char unk124C[0x14];
    MtVector3 unk1260;
    char unk1270[4];
    u32 unk1274;
    cCharaEffect::Handle unk1278;
    char unk1280[0x1c];
    u32 unk129C;
    MtVector3 unk12A0;
    f32 unk12B0;
    f32 unk12B4;
    f32 unk12B8;
    char unk12BC[5];
    u8 unk12C1;
    char unk12C2[0xaa];
    s32 unk136C;
    char unk1370[4];
    s32 unk1374;
    char unk1378[4];
    u32 unk137C;
    bool unk1380;
    char unk1381[3];
    // The members end here, at 0x1384: the first member of a derived class fills the padding up to sizeof.
};

} // namespace mercs

#endif
