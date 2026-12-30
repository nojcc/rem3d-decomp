#ifndef GAME_R_ATTACK_PARAM_H
#define GAME_R_ATTACK_PARAM_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace mercs {

class rAttackParam : public cResource {
    MT_CLASS(rAttackParam)

    // Probably what one attack does.
    class AttackParam : public MtObject {
        MT_CLASS(AttackParam)

        AttackParam();
        virtual ~AttackParam();
        virtual void vf10(MtPropertyList* list);

        u32 getID() const { // the name is ours, after the property
            return unk04;
        }

        // The comments give the labels of the properties and their translations.
        u32 unk04; // ＩＤ: ID
        u32 unk08; // 攻撃タイプ: attack type
        f32 unk0C; // 基本攻撃力: base attack power
        f32 unk10; // 部位攻撃力: body part attack power
        f32 unk14; // 特殊攻撃力: special attack power
        f32 unk18; // AZG用の特殊攻撃力: special attack power for AZG
        f32 unk1C; // 衝撃値(よろけ値): impact (stagger value)
        f32 unk20; // ストッピングパワー: stopping power
        f32 unk24; // クリティカル率: critical rate
        f32 unk28; // 貫通数: penetration count
        f32 unk2C; // ランク係数: rank coefficient
        u32 unk30; // 攻撃属性: attack attribute
        u32 unk34; // 攻撃属性２: attack attribute 2
        u32 unk38; // 付加効果: added effect
        s32 unk3C; // リアクションタイプ: reaction type
        u32 unk40; // 攻撃対象: attack target
        u32 unk44; // 発生源タイプ: source type
        f32 unk48; // ヘイト値: hate value
        s32 unk4C; // SE番号: sound effect number
        s32 unk50; // 血の種類: kind of blood
        u32 unk54; // 攻撃ノード: attack node
        f32 unk58; // 無敵タイマー: invincibility timer
    };

    virtual ~rAttackParam();
    virtual void vf10(MtPropertyList* list);

    // The accessors of the property paramList.
    AttackParam* FUN_005ae298(u32 index);
    void FUN_005ae2b0(AttackParam* param, u32 index);
    u32 FUN_005adbd0();
    void FUN_005adbd8(u32 num);

    u32 magic;
    u32 version;
    u32 num;
    MtArray paramList;
};

} // namespace mercs

#endif
