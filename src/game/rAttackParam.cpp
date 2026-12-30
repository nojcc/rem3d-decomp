#include "game/rAttackParam.h"

#include "engine/MtPropertyList.h"

namespace mercs {

// The names are Shift-JIS, like the rest of the executable's text.
void rAttackParam::AttackParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this,
                                  "\x82h\x82"
                                  "c",
                                  &unk04)); // ＩＤ: ID
    list->FUN_002234b8(MtProperty(this,
                                  "\x8dU\x8c\x82\x83^\x83"
                                  "C\x83v",
                                  &unk08));                                             // 攻撃タイプ: attack type
    list->FUN_002234b8(MtProperty(this, "\x8a\xee\x96{\x8dU\x8c\x82\x97\xcd", &unk0C)); // 基本攻撃力: base attack power
    list->FUN_002234b8(
        MtProperty(this, "\x95\x94\x88\xca\x8dU\x8c\x82\x97\xcd", &unk10)); // 部位攻撃力: body part attack power
    list->FUN_002234b8(
        MtProperty(this, "\x93\xc1\x8e\xea\x8dU\x8c\x82\x97\xcd", &unk14)); // 特殊攻撃力: special attack power
    list->FUN_002234b8(MtProperty(this, "AZG\x97p\x82\xcc\x93\xc1\x8e\xea\x8dU\x8c\x82\x97\xcd",
                                  &unk18)); // AZG用の特殊攻撃力: special attack power for AZG
    list->FUN_002234b8(MtProperty(this, "\x8f\xd5\x8c\x82\x92l(\x82\xe6\x82\xeb\x82\xaf\x92l)",
                                  &unk1C)); // 衝撃値(よろけ値): impact (stagger value)
    list->FUN_002234b8(MtProperty(this,
                                  "\x83X\x83g\x83"
                                  "b\x83s\x83\x93\x83O\x83p\x83\x8f\x81[",
                                  &unk20)); // ストッピングパワー: stopping power
    list->FUN_002234b8(MtProperty(this,
                                  "\x83N\x83\x8a\x83"
                                  "e\x83"
                                  "B\x83J\x83\x8b\x97\xa6",
                                  &unk24));                                             // クリティカル率: critical rate
    list->FUN_002234b8(MtProperty(this, "\x8a\xd1\x92\xca\x90\x94", &unk28));           // 貫通数: penetration count
    list->FUN_002234b8(MtProperty(this, "\x83\x89\x83\x93\x83N\x8cW\x90\x94", &unk2C)); // ランク係数: rank coefficient
    list->FUN_002234b8(MtProperty(this, "\x8dU\x8c\x82\x91\xae\x90\xab", &unk30));      // 攻撃属性: attack attribute
    list->FUN_002234b8(
        MtProperty(this, "\x8dU\x8c\x82\x91\xae\x90\xab\x82Q", &unk34));           // 攻撃属性２: attack attribute 2
    list->FUN_002234b8(MtProperty(this, "\x95t\x89\xc1\x8c\xf8\x89\xca", &unk38)); // 付加効果: added effect
    list->FUN_002234b8(MtProperty(this,
                                  "\x83\x8a\x83"
                                  "A\x83N\x83V\x83\x87\x83\x93\x83^\x83"
                                  "C\x83v",
                                  &unk3C));                                        // リアクションタイプ: reaction type
    list->FUN_002234b8(MtProperty(this, "\x8dU\x8c\x82\x91\xce\x8f\xdb", &unk40)); // 攻撃対象: attack target
    list->FUN_002234b8(MtProperty(this,
                                  "\x94\xad\x90\xb6\x8c\xb9\x83^\x83"
                                  "C\x83v",
                                  &unk44)); // 発生源タイプ: source type
    list->FUN_002234b8(MtProperty(this,
                                  "\x83w\x83"
                                  "C\x83g\x92l",
                                  &unk48));                                           // ヘイト値: hate value
    list->FUN_002234b8(MtProperty(this, "SE\x94\xd4\x8d\x86", &unk4C));               // SE番号: sound effect number
    list->FUN_002234b8(MtProperty(this, "\x8c\x8c\x82\xcc\x8e\xed\x97\xde", &unk50)); // 血の種類: kind of blood
    list->FUN_002234b8(MtProperty(this, "\x8dU\x8c\x82\x83m\x81[\x83h", &unk54));     // 攻撃ノード: attack node
    list->FUN_002234b8(MtProperty(this,
                                  "\x96\xb3\x93G\x83^\x83"
                                  "C\x83}\x81[",
                                  &unk58)); // 無敵タイマー: invincibility timer
}

rAttackParam::AttackParam::AttackParam() {
    unk04 = 0;
    unk08 = 0;
    unk0C = 0.0f;
    unk10 = 0.0f;
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk1C = 0.0f;
    unk20 = 0.0f;
    unk24 = 0.0f;
    unk28 = 0.0f;
    unk2C = 0.0f;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0.0f;
    unk4C = 0;
    unk50 = 0;
    unk54 = 0;
    unk58 = 0.0f;
}

rAttackParam::AttackParam::~AttackParam() {
}

MT_NEW_INSTANCE(rAttackParam::AttackParam)

rAttackParam::MyDTI rAttackParam::DTI("rAttackParam", dtiOf<cResource>(), sizeof(rAttackParam), 0, 0, 0, 1);
rAttackParam::AttackParam::MyDTI rAttackParam::AttackParam::DTI("rAttackParam::AttackParam", dtiOf<MtObject>(),
                                                                sizeof(rAttackParam::AttackParam), 0, 0, 0, 1);

#ifdef NON_MATCHING
// 34 of the original's 78 words differ, and this is 1 word shorter. For "paramList" it holds the attribute 0xa0 in r10,
// which takes one more saved register and leaves a frame 4 bytes smaller, and stores two of the words with one strd.
void rAttackParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "magic", &magic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "version", &version, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "num", &num, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "paramList", MtProperty::TYPE_CLASS_REF, &rAttackParam::FUN_005ae298,
                                  &rAttackParam::FUN_005ae2b0, 0, &rAttackParam::FUN_005adbd0,
                                  &rAttackParam::FUN_005adbd8));
    cResource::vf10(list);
}
#endif

} // namespace mercs
