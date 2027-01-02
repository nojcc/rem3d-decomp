#ifndef GAME_U_MERCE_ENEMY_H
#define GAME_U_MERCE_ENEMY_H

#include "engine/cScopedResource.h"
#include "engine/rCameraList.h"
#include "game/cActionCommand.h"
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
extern const f32 DAT_00814314[]; // probably the three squared distances that pick one of them
// Probably the attack numbers vf100 picks from, four rows of eight.
extern u32 DAT_008d93a0[4][8];

class uMerceEnemy : public uEnemyBase {
    MT_CLASS(uMerceEnemy)

    static const u32 ATTACK_NUM = 60; // the attack numbers that may have a part; the name is ours

    uMerceEnemy();
    virtual ~uMerceEnemy();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf7C();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual f32 vf98(const Unk00498bf0& hit);
    virtual void vfC0(s32 state);
    // The original has zero in the slots of vfCC, vfE4, vfE8, vfEC and vfF0: nothing is known of their bodies.
    virtual void vfC8(u32 arg1, u32 arg2, u32 arg3);
    virtual void vfCC();
    virtual bool vfD0(const Unk00498bf0& hit);           // probably takes a hit
    virtual void vfD4(const Unk00498bf0& hit);           // probably counts the hit's damage
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value); // probably changes the damage
    virtual void vfDC(u32 state, u32 arg1);              // enters the state of a number
    virtual bool vfE0(u32 state);
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual bool vfF4();
    virtual void vfF8();
    virtual void vfFC(u32 no, u32 attr);
    virtual void vf100(u32 type, u32 count);
    virtual void vf104();
    virtual void vf108();
    virtual s8 vf10C();
    virtual bool vf110();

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
    void FUN_004f8dec(); // probably makes every player forget it
    void FUN_004f8efc(); // probably lets go of the player it targets
    bool FUN_004f9dac(); // whether it has nowhere to be added next
    void FUN_004f9dc0(bool flag);
    bool FUN_004f90c4(); // whether it has somewhere to be added next
    bool FUN_004f9f94();
    void FUN_004f8868(const Unk00498bf0* hit); // probably what a hit does besides its damage
    s8 FUN_004f8540();                         // called through a table of members, as the next
    s8 FUN_004f8adc();
    s8 FUN_004f9fc0();   // called through a table of members, as the one before
    bool FUN_004faa10(); // probably whether it has arrived where it was to be added
    void FUN_004fab6c();
    void FUN_004fad00();
    void FUN_004fad28();
    void FUN_004fa5fc(); // lifts it back when it is below unk11CC
    void FUN_004fae68();
    void FUN_004fb744(cResource* resource, u32 no); // sets one of mCameraList
    bool FUN_004fb78c();
    void FUN_004fb7ac();
    void FUN_004fb83c(); // sets the last motion of unk11D4
    bool FUN_004fb924();
    bool FUN_004fb93c();
    void FUN_004fb96c();      // sets the fourth
    u32 FUN_004fab1c(u32 no); // probably what of sequence no of its motion has just been set
    void FUN_004fbbc4(u8 arg1, u8 arg2);
    void FUN_004fbee4(const u8* table, bool own);
    bool FUN_004fb868(u32 no, const MtVector3& pos);
    void FUN_004fc1f8();
    static f32 FUN_004fc284(f32 from, f32 to); // to, turned to lie within half a turn of from
    // The accessors of mCameraList as a property.
    void FUN_004fb9dc(u32 num); // does nothing
    rCameraList* FUN_006fd4a0(u32 no) const;
    u32 FUN_006fd4b8() const;
    bool FUN_004fadcc(const Unk00498bf0* hit); // false when a player's hit comes from far off
    void FUN_004fabac();                       // sets the second
    void FUN_004faeac();                       // sets the first
    void FUN_004fb004();
    void FUN_004fae64();                            // does nothing
    void FUN_004fb0e0();                            // does nothing
    void FUN_004fb608(const f32* chances, u32 num); // sets unk1228; those past num are zero
    void FUN_004fb674();                            // does nothing
    void FUN_004fb678();                            // does nothing
    bool FUN_004fca80();
    void FUN_004fb998(); // sets the third
    void FUN_004f9c58();
    void FUN_004f9cec(u32 arg1, u32 arg2, bool flag);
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
    MtVector3 getUnk1260() const {
        return unk1260;
    }
    // Where it is to be added next: taken if it has nowhere yet, or called off. The names are ours.
    void setAddPosition(const MtVector3& pos) {
        if (!unk11A8.unk10) {
            unk11A8.set(pos);
        }
    }
    void cancelAddPosition() {
        unk11A8.cancel();
    }
    void setUnk1124(f32 direction) {
        unk1124 = direction;
    }
    void FUN_004f87e0(const MtVector3& pos, u32 arg);
    void FUN_004faac8();
    // Probably looks for a wall in front, within a length and at a height.
    bool FUN_004ef5f0(u32 kind, UnkWallHit* hit, MtVector3* pos, f32 length, f32 height);
    uCharaBase* FUN_004fb67c(); // the nearest drum or gas cylinder, or zero
    // Probably the side of the enemy a point is on, as one of four.
    u32 FUN_004fc714(const MtVector3& from, const MtVector3& to, f32 angle);
    bool FUN_004fb9c4();
    uCharaBase* FUN_004fcd1c(u32 no);                       // probably the player of a number
    bool FUN_004fc7c0(uCharaBase* target);                  // probably whether an attack has hit a player
    bool FUN_004fc878(uCharaBase* target, u32 no, u32 num); // probably the same, of one attack's parts
    bool FUN_004fc998();                                    // probably whether a laser sight is on it, to evade
    uCharaBase* FUN_004fab58();
    u32 FUN_004f8518(u32 range); // probably a random number below range
    void FUN_004f90e0();
    void FUN_004f9e5c();
    // Probably plays camera motion no of list type for the player who strikes it, or for the screen's player.
    bool FUN_004fa7a0(u32 type, u32 no, uCharaBase* target);
    void FUN_004f9de0();
    void FUN_004f8160();
    bool FUN_004f8124(u32 shift); // probably a random check
    bool FUN_004f20fc();
    u32 FUN_004fcd9c(u32 no); // entry no of unk119C, or zero
    // Probably these play the effects of a hit, of an explosion and of a number.
    void FUN_004fb1a8(const Unk00498bf0* hit, cCharaEffect::Handle* effect);
    void FUN_004fa190(u32 no, const Unk00498bf0& hit, cCharaEffect::Handle& effect);
    // Probably both play an effect at a hit. FUN_004fa030 turns it against the hit's normal; FUN_004f98c0 does that only
    // when Jill made the hit, and otherwise takes the direction from the first joint of whoever did.
    void FUN_004f98c0(u32 type, u32 no, const Unk00498bf0* hit, cCharaEffect::Handle* effect);
    void FUN_004fa030(u32 no, const Unk00498bf0* hit, cCharaEffect::Handle* effect);
    void FUN_004fcc18(u32 arg, const MtVector3& pos, f32 value1, f32 value2);
    bool FUN_004fc3f4();

    // Whether any of the four lowest flags of unk1194 is set. The name is ours.
    bool isLowUnk1194() const {
        for (u32 i = 0; i < 4; i++) {
            if (unk1194 & (1 << i)) {
                return true;
            }
        }
        return false;
    }

    // Where the enemy is to be placed in addition, probably. The names are ours.
    struct AddPlacement {
        AddPlacement() : unk10(0) {
        }
        void set(const MtVector3& pos) {
            unk00 = pos;
            unk10 = 1;
        }
        void cancel() {
            unk10 = 2;
        }
        MtVector3 unk00; // property 移動先 (destination)
        u8 unk10;        // property 状態 (state)
    };
    AddPlacement* FUN_004f9da0(); // where it is to be added next
    // Counts of a row of attacks, probably. The names are ours.
    struct UnkRow {
        s32 unk00; // the next entry
        s32 unk04; // entries below it go with 16, the others with 24
        s32 unk08;
        u32* unk0C; // the entries
        u32 unk10;
        bool unk14;
    };

    f32 unk1110;
    f32 unk1114;
    f32 unk1118;
    u32 unk111C;
    u8 unk1120;
    u8 unk1121;
    f32 unk1124;       // property 方向 (direction)
    MtVector3 unk1128; // property 座標 (position)
    u8 unk1138;        // probably the kind of damage
    u8 unk1139;
    MtVector3 unk1140;
    s8 unk1150;
    u32 unk1154; // probably the kind of action
    u32 unk1158;
    f32 unk115C; // probably the damage counted so far
    f32 unk1160; // probably a time
    f32 unk1164;
    f32 unk1168;
    f32 unk116C[3]; // probably times left
    f32 unk1178[3]; // probably the times to start them from
    u8 unk1184;
    u8 unk1185;
    bool unk1186;
    u8 unk1187;
    u32 unk1188; // probably flags of the last damage
    u8 unk118C;
    f32 unk1190;
    u32 unk1194;
    u32 unk1198;        // the value unk1194 had before
    const u32* unk119C; // probably the parts of its motions
    u32 unk11A0;        // how many there are
    AddPlacement unk11A8;
    f32 unk11C0;
    f32 unk11C4;
    f32 unk11C8;
    f32 unk11CC;
    // A motion it may be set to: its number and how it is blended and played. The names are ours.
    struct UnkMotion {
        u32 no;
        f32 interp;
        f32 speed;
    };

    // Sets a motion from its first frame. The name is ours.
    void setMotion(u32 layer, u32 no, u32 attr, f32 interp, f32 speed) {
        vf68(layer, no, attr, interp, 0.0f, speed);
    }

    u32 unk11D0; // probably the layer of the motions below
    UnkMotion unk11D4[5];
    u32 unk1210[4];
    uMerceThink* unk1220; // what thinks for it
    u32 unk1224;          // property 敵ランク (enemy rank); probably a level
    f32 unk1228[5];       // property 攻撃確率 (chance to attack)
    u32 unk123C;
    f32 unk1240; // property 攻撃力倍率 (scale of its attack power)
    f32 unk1244; // property 移動速度倍率 (scale of its speed)
    f32 unk1248; // property 基本移動速度倍率 (scale of its base speed)
    f32 unk124C; // property 旋回角度 (angle it turns by)
    u32 unk1250;
    cUnit* unk1254;
    u32 unk1258;
    u32 unk125C;
    MtVector3 unk1260;
    u8 unk1270;
    u8 unk1271;
    u8 unk1272;
    s32 unk1274;
    cCharaEffect::Handle unk1278;
    cScopedResource<rCameraList> mCameraList[3];
    u32 unk1298;       // how many of mCameraList there are
    u32 unk129C;       // property 回避球のボーン (bone of the sphere it evades with)
    MtVector3 unk12A0; // property 回避球のオフセット (its offset)
    f32 unk12B0;       // property 回避球の半径 (its radius)
    f32 unk12B4;       // property 回避間隔 (time between evasions)
    f32 unk12B8;       // property 回避タイマー (time left of it)
    cActionCommand unk12BC;
    u8 unk1360;
    u8 unk1361;
    bool unk1362;
    s8 unk1363;
    u32 unk1364;
    s8 unk1368;
    UnkRow unk136C;
    // The members end here, at 0x1384: the first member of a derived class fills the padding up to sizeof.
};

} // namespace mercs

#endif
