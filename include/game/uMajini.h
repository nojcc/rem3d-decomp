#ifndef GAME_U_MAJINI_H
#define GAME_U_MAJINI_H

#include "engine/MtNullptr.h"
#include "engine/cRemoteProcedure.h"
#include "game/Owned.h"
#include "game/cCharaEffect.h"
#include "game/cNeckControl.h"
#include "game/uCnsWaistControl.h"
#include "game/uMerceEnemy.h"

namespace mercs {

class uWeapon;

// Probably makes an attack on a character: whose, what, by and on whom, and where. The names are ours.
void FUN_005ec724(u32 serial, const rAttackParam::AttackParam* attack, uCharaBase* attacker, uCharaBase* target,
                  s32 arg, const MtVector3& pos);
class uLaserSight;

// Paths of resources, between two pointers. The names are ours.
struct UnkPathList {
    u32 size() const {
        return end - begin;
    }
    const char* get(s32 no) const {
        if (no >= 0 && size() > static_cast<u32>(no)) {
            const char* const* paths = begin;
            return paths[no];
        }
        return 0;
    }

    const char* const* begin;
    const char* const* end;
};

// The member names that are words are the game's, from the property list; comments give the labels that are in
// Japanese.
class uMajini : public uMerceEnemy {
    MT_CLASS(uMajini)

    // What the players of a session tell each other about one; only what is used is declared.
    class cNetSyncData {
      public:
        // Probably sent every ten seconds by a console that does not run the character.
        class cCheckOriginalData : public cRemoteCallWithAttribute<2> {
            MT_CLASS(cCheckOriginalData)
        };
    };

    uMajini();
    virtual ~uMajini();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual u32 vf94(const Unk00498bf0& hit);
    virtual f32 vf98(const Unk00498bf0& hit);
    virtual MtVector3 vfA0() const;
    virtual u32 vfB0() const;
    virtual void vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect);
    virtual void vfC0(s32 state);
    virtual u32 vfC4(s32 jointNo);
    virtual void vfDC(u32 state, u32 arg1);
    virtual bool vfE0(u32 state);
    virtual bool vfF4();
    virtual const char* vf114(s32 no); // probably the path of a set of its parts' materials
    virtual UnkPathList vf118();       // probably the materials it can be given
    virtual void vf11C();
    virtual void vf120();
    // The original has zero in the slot of vf124: nothing is known of its body.
    virtual void vf124();
    virtual bool vf128(); // probably whether it must turn around to face its target
    virtual bool vf12C(); // probably whether it can attack the point unk1260 from where it is
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();

    void FUN_00575bd4(); // probably clears flags of unkCB0 by the state
    void FUN_0057413c(); // probably puts dynamite away
    void FUN_005740cc(); // probably puts the second weapon away if it is a grenade
    f32 FUN_005763b4();  // probably a random time that goes with its rank
    bool FUN_00576408(u32 no, u32 attr, f32 interp, f32 frame, f32 speed); // probably plays a motion
    u32 FUN_005788e4(u32 no);      // probably the number of a motion in the bank it uses
    void FUN_00577bb8();           // probably puts its weapon away
    void FUN_00578a58(f32 height); // probably hurts it when it has fallen from a height
    void FUN_00578b24();           // probably hurts it for what the stage check found
    bool FUN_00578c80(u32 no, u32 attr, f32 interp, f32 frame, f32 speed); // probably plays a motion with its voice
    bool FUN_00578f30(); // probably whether the target is within walking range of a parasite
    void FUN_00577dbc(u32 state, u32 arg1);
    void FUN_00578718(u32 state); // probably turns it to where a state starts
    // Goes to the state that waits in unk1414 and clears it. The name is ours.
    void startNextState() {
        if (unk1424) {
            FUN_004f3bbc(unk1424);
            unk1424 = nullptr;
        }
        vfDC(unk1414, unk141C);
        unk1414 = 0;
        unk1418 = 0;
        unk141C = 0;
    }
    bool FUN_0057607c();
    void FUN_0057b900(const Unk00498bf0* hit); // probably what it does about a hit
    bool FUN_0057336c();                       // probably whether it is to dodge the sight of its target
    void FUN_005734e4();                       // probably hides its parasite
    // Probably picks whether it is to step to a side of its target, and which way.
    u32 FUN_00578564(u32* kind);
    bool FUN_005779dc();          // probably whether it is to draw back from its target
    void FUN_0057d4b8(u32 id);    // probably sets the second weapon, if the first allows it
    void FUN_0057d7fc();          // probably shows the parts of a cephalo
    void FUN_0057d93c();          // probably shows the parts of a duvalia
    void FUN_0057f4b0(s32 angle); // probably fires the gun it holds, raised by angle degrees
    void FUN_0057e0e8();          // probably puts both weapons away
    void FUN_0057e2f0(bool on);   // probably starts or ends the effects of its weapon
    void FUN_0057e368(const MtVector3& from, const MtVector3& to); // probably bends its waist towards a point
    void FUN_0057e430(u32 id);    // probably sets its weapon to one that its kind can hold
    u32 FUN_0057e424();           // the getter of "PlagaType"
    void FUN_0057e630(u32 type);  // the setter of "PlagaType"
    void FUN_0057e77c(bool move); // probably takes the second weapon out
    f32 FUN_0057e8b0();           // of its rank
    bool FUN_0057e8cc();          // probably whether it is in one of two states
    f32 FUN_0057e9c8();           // probably the speed of the motion of the state
    bool FUN_00580ca0();          // probably whether something is between it and its target
    u32 FUN_0057ebb0();           // of its rank
    u32 FUN_0057ebc8();           // of its rank and of whether it is a believer
    void FUN_00580f18(bool on);
    void FUN_00578d54(f32 damage);
    s8 FUN_0057daf8(const Unk00498bf0* hit); // probably whether its armour stops the hit
    // Probably whether the hit comes at the front of that joint. The name is ours.
    bool isHitFromFront(u32 jointNo, const Unk00498bf0& hit) const {
        Joint* joint = getJoint(jointNo);
        const MtMatrix& world = joint ? joint->unk08 : vf4C(-1);
        const MtVector4& front = world.v[2];
        return MtDot(MtVector3(front), hit.unk18) < 0.0f;
    }
    bool FUN_0057f7b8();

    // The speeds of the property list's group "追加配置モーション速度", motion speeds for added placements.
    static f32 DAT_008abb98; // "デフォルト速度" (default)
    static f32 DAT_008abb9c; // "歩き速度" (walking)
    static f32 DAT_008abba0; // "走り速度" (running)
    static f32 DAT_008abba4; // "よじ登り速度" (climbing up)
    static f32 DAT_008abba8; // "飛び降り速度" (jumping down)
    static f32 DAT_008abbac; // "壁のぼり速度" (climbing a wall)
    static f32 DAT_008abbb0; // "壁越え速度" (crossing a wall)
    static f32 DAT_008abbb4; // "窓飛び降り速度" (jumping from a window)

    s32 mDominantArm;
    uWeapon* mpWeapon;
    uWeapon* unk138C; // probably the second weapon
    uLaserSight* unk1390;
    u32 unk1394; // "メイン武器" (main weapon)
    u32 unk1398; // "サブ武器" (second weapon)
    u32 unk139C;
    u32 unk13A0;
    char unk13A4[64]; // the name of a set of parts, before a suffix
    u8 unk13E4;
    bool mForcePlaga;
    uCharaBase* mpPlaga; // the parasite that has come out of it
    uModel* unk13EC;
    bool unk13F0;
    bool unk13F1;
    MtVector3 mAimOffset;
    cCharaEffect::Handle unk1408;
    u32 unk1410; // "ステータス" (status), flags
    u32 unk1414;
    u32 unk1418;
    u32 unk141C;
    u8 unk1420;
    uCharaBase* unk1424; // probably the player whose hit brought it down
    f32 mNotAttackTimer;
    f32 mNotFarAttackTimer;
    f32 unk1430;
    f32 unk1434;
    f32 unk1438;  // "基本待機時間" (base waiting time)
    f32 unk143C;  // "指定待機時間" (given waiting time)
    f32 unk1440;  // "通常地形モーション速度" (motion speed on usual ground)
    u32 unk1444;  // "ヒット段数" (number of hits in a combination)
    bool unk1448; // "初回は前方" (the first from the front)
    bool unk1449; // "初回は２Ｐ" (the first on the second player)
    MtVector3 unk1450;
    uCharaBase* unk1460; // probably who struck it, to turn to
    f32 unk1464;
    OwnedPtr<uCnsWaistControl> mWaistControl;
    u32 unk146C;
    MtVector2 mWaistRotate;
    cNeckControl unk1478; // turns the neck
    u32 unk1570;
    OwnedPtr<cRemoteProcedure> unk1574;
    u32 unk1578;
    f32 mCheckRetreatRange;
    f32 mCheckTurn180Angle;
    f32 mCheckRunRange;
    f32 unk1588; // "攻撃範囲下限" (least range of attack), of the bowgun
    f32 unk158C; // "攻撃範囲上限" (greatest range of attack), of the bowgun
    f32 mCheckSideModeRange;
    f32 mCheckSideModeAngle;
    f32 mCheckSideModeAngleFront;
    u32 mCheckSideModeRateFront;
    u32 mCheckSideModeRateBack;
    f32 unk15A4; // "基本速度" (base speed) of the waiting motion
    f32 unk15A8; // "速度単位" (step of the speed)
    u32 unk15AC; // "範囲" (spread)
    f32 unk15B0; // "武器攻撃角度" (angle of attack with a weapon)
    f32 unk15B4;
    // "片手" (one hand): the near attack, the throw, the second throw and the far attack
    f32 unk15B8; // "近距離範囲下限"
    f32 unk15BC; // "近距離攻撃角度"
    u32 unk15C0; // "近距離攻撃確率"
    f32 unk15C4; // "遠距離範囲下限"
    f32 unk15C8; // "遠距離範囲上限"
    f32 unk15CC; // "遠距離攻撃角度"
    u32 unk15D0; // "遠距離攻撃確率"
    f32 unk15D4; // "投擲範囲下限"
    f32 unk15D8; // "投擲範囲上限"
    f32 unk15DC; // "投擲攻撃角度"
    u32 unk15E0; // "投擲攻撃確率"
    f32 unk15E4; // "投擲の垂直角度"
    f32 unk15E8; // "サブ投擲範囲下限"
    f32 unk15EC; // "サブ投擲範囲上限"
    f32 unk15F0; // "サブ投擲攻撃角度"
    u32 unk15F4; // "サブ投擲攻撃確率"
    f32 unk15F8; // "サブ投擲の垂直角度"
    // "両手" (both hands)
    f32 unk15FC; // "近距離範囲下限"
    f32 unk1600; // "近距離攻撃角度"
    u32 unk1604; // "近距離攻撃確率"
    f32 unk1608; // "遠距離範囲下限"
    f32 unk160C; // "遠距離範囲上限"
    f32 unk1610; // "遠距離攻撃角度", also that of the grab
    u32 unk1614; // "遠距離攻撃確率"
    f32 unk1618; // "大鎌投擲攻撃角度" (throw of the scythe)
    u32 unk161C; // "大鎌投擲攻撃確率"
    f32 unk1620; // "大鎌投擲の垂直角度"
    f32 unk1624; // "大鎌投擲範囲の下限"
    f32 unk1628; // "大鎌投擲範囲の上限"
    // "ボウガン" (bowgun)
    f32 unk162C; // "狙う時間" (time of aiming)
    f32 unk1630; // "範囲下限"
    f32 unk1634; // "範囲上限"
    f32 unk1638; // "攻撃角度"
    u32 unk163C; // "攻撃確率"
    // "ロケラン" (rocket launcher)
    f32 unk1640; // "範囲下限"
    f32 unk1644; // "範囲上限"
    f32 unk1648; // "攻撃角度"
    u32 unk164C; // "攻撃確率"
    f32 unk1650; // "殴り範囲下限" (striking)
    f32 unk1654; // "殴り範囲上限"
    f32 unk1658; // "殴り攻撃角度"
    u32 unk165C; // "殴り攻撃確率"
    f32 unk1660; // "狙い時間" (time of aiming)
    // "シールド" (shield): the tackle of the armed and that of the cultist
    f32 unk1664; // "武装タックル範囲下限"
    f32 unk1668; // "武装タックル範囲上限"
    f32 unk166C; // "武装タックル攻撃角度"
    u32 unk1670; // "武装タックル攻撃確率"
    f32 unk1674; // "邪教徒タックル範囲下限"
    f32 unk1678; // "邪教徒タックル範囲上限"
    f32 unk167C; // "邪教徒タックル攻撃角度"
    u32 unk1680; // "邪教徒タックル攻撃確率"
    // "ダイナマイト" (dynamite)
    f32 unk1684; // "範囲下限"
    f32 unk1688; // "範囲上限"
    f32 unk168C; // "攻撃角度"
    u32 unk1690; // "攻撃確率"
    f32 unk1694; // "つかみ範囲" (range of the grab)
    f32 unk1698; // "投げ角度" (angle of the throw)
    f32 unk169C; // "投げ速さ" (speed of the throw)
    // "掴み" (grab)
    f32 unk16A0; // "近距離範囲下限"
    f32 unk16A4; // "近距離範囲上限"
    f32 unk16A8; // "近距離攻撃角度"
    u32 unk16AC; // "近距離攻撃確率"
    f32 unk16B0; // "遠距離範囲下限"
    f32 unk16B4; // "遠距離範囲上限"
    f32 unk16B8;
    u32 unk16BC; // "遠距離攻撃確率"
    // "キック" (kick)
    f32 unk16C0; // "範囲下限"
    f32 unk16C4; // "範囲上限"
    u32 unk16C8; // "攻撃角度"
    f32 unk16CC; // "攻撃確率"
    // "ケファロ" (cephalo)
    f32 unk16D0; // "範囲下限"
    f32 unk16D4; // "範囲上限"
    f32 unk16D8; // "攻撃角度"
    u32 unk16DC; // "攻撃確率"
    f32 unk16E0; // "歩きの範囲" (range of walking)
    // "デュバリア" (duvalia)
    f32 unk16E4; // "近距離範囲下限"
    f32 unk16E8; // "近距離範囲上限"
    f32 unk16EC; // "遠距離範囲下限"
    f32 unk16F0; // "遠距離範囲上限"
    f32 unk16F4; // "背後範囲下限" (from behind)
    f32 unk16F8; // "背後範囲上限"
    u32 unk16FC; // "噛みつき確率" (chance of a bite)
    u32 unk1700; // "背後噛みつき確率"
    f32 unk1704; // "歩きの範囲"
    f32 unk1708; // "回避範囲下限" (evasion)
    f32 unk170C; // "回避範囲上限"
    f32 unk1710; // "瀕死時の待ち時間" (waiting time when dying)
    f32 unk1714;
    f32 unk1718;
    f32 unk171C;
    // "部位ダメージ倍率" (damage rates of the parts)
    f32 unk1720; // "Head"
    f32 unk1724; // "Body"
    f32 unk1728; // "Arm"
    f32 unk172C; // "Leg"
    f32 unk1730; // "Weak"
    f32 unk1734;
    f32 unk1738;
};

// The registered parent of MajiniArmed00 to MajiniArmed05 and MajiniArmedSetA to MajiniArmedSetC.
class uMajiniArmed : public uMajini {
    MT_CLASS(uMajiniArmed)

    uMajiniArmed() {
    }
};

class uMajiniEvilBeliever : public uMajini {
    MT_CLASS(uMajiniEvilBeliever)

    uMajiniEvilBeliever() {
    }
};

class uMajiniBigman : public uMajini {
    MT_CLASS(uMajiniBigman)

    uMajiniBigman() {
        unk13F0 = false;
    }
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
    virtual u32 vfB0() const;
    virtual void vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect);
};

} // namespace mercs

#endif
