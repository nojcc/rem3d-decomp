#include "game/rEnemyParam.h"

namespace mercs {

MT_NEW_INSTANCE(rEnemyParam::cParam)

rEnemyParam::MyDTI rEnemyParam::DTI("rEnemyParam", dtiOf<cResource>(), sizeof(rEnemyParam), 0, 0, 0, 1);
rEnemyParam::cParam::MyDTI rEnemyParam::cParam::DTI("rEnemyParam::cParam", dtiOf<MtObject>(),
                                                    sizeof(rEnemyParam::cParam), 0, 0, 0, 1);

void rEnemyParam::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "magic", &magic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "num", &num, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "data", data, MtProperty::ATTR_READ_ONLY));
}

void rEnemyParam::cParam::vf10(MtPropertyList* list) {
    // The labels are Shift-JIS, as the executable holds them.
    // clang-format off
    list->FUN_002234b8(MtProperty(this, "HP", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "HP", &mHP));
    list->FUN_002234b8(MtProperty(this, "\x93\xc1\x8e\xeaHP", &unk8)); // special HP
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    // durability of body parts
    list->FUN_002234b8(MtProperty(this, "\x95\x94\x88\xca\x91\xcf\x8bv", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "PartsHp1", &mPartsHp[0]));
    list->FUN_002234b8(MtProperty(this, "PartsHp2", &mPartsHp[1]));
    list->FUN_002234b8(MtProperty(this, "PartsHp3", &mPartsHp[2]));
    list->FUN_002234b8(MtProperty(this, "PartsHp4", &mPartsHp[3]));
    list->FUN_002234b8(MtProperty(this, "PartsHp5", &mPartsHp[4]));
    list->FUN_002234b8(MtProperty(this, "PartsHp6", &mPartsHp[5]));
    list->FUN_002234b8(MtProperty(this, "PartsHp7", &mPartsHp[6]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Rank", &mRank));
    // resistance of body parts
    list->FUN_002234b8(MtProperty(this, "\x95\x94\x88\xca\x91\xcf\x90\xab",
                               MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ParasResist1", &mParasResist[0]));
    list->FUN_002234b8(MtProperty(this, "ParasResist2", &mParasResist[1]));
    list->FUN_002234b8(MtProperty(this, "ParasResist3", &mParasResist[2]));
    list->FUN_002234b8(MtProperty(this, "ParasResist4", &mParasResist[3]));
    list->FUN_002234b8(MtProperty(this, "ParasResist5", &mParasResist[4]));
    list->FUN_002234b8(MtProperty(this, "ParasResist6", &mParasResist[5]));
    list->FUN_002234b8(MtProperty(this, "ParasResist7", &mParasResist[6]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "LOD", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    // resistance to each kind of attack
    list->FUN_002234b8(MtProperty(this, "\x91\xae\x90\xab\x91\xcf\x90\xab",
                               MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "\x83n\x83\x93\x83h\x83K\x83\x93", &unk48)); // handgun
    list->FUN_002234b8(MtProperty(this, "\x83V\x83\x87\x83" "b\x83g\x83K\x83\x93", &unk4C)); // shotgun
    list->FUN_002234b8(MtProperty(this, "\x83X\x83i\x83" "C\x83p\x81[", &unk50)); // sniper rifle
    list->FUN_002234b8(MtProperty(this, "\x83}\x83V\x83\x93\x83K\x83\x93", &unk54)); // machine gun
    list->FUN_002234b8(MtProperty(this, "\x83}\x83O\x83i\x83\x80", &unk58)); // magnum
    list->FUN_002234b8(MtProperty(this, "\x83" "A\x83T\x83\x8b\x83g", &unk5C)); // assault rifle
    list->FUN_002234b8(MtProperty(this, "\x8c\xc2\x95\xca\x8f" "e", &unk60)); // individual guns
    list->FUN_002234b8(MtProperty(this, "\x83O\x83\x8c\x83l\x81[\x83h", &unk64)); // grenade
    list->FUN_002234b8(MtProperty(this, "\x83~\x83\x8a\x83" "B", &unk68)); // "Milly", probably a weapon
    list->FUN_002234b8(MtProperty(this, "\x94\x9a\x94\xad", &unk6C)); // explosion
    list->FUN_002234b8(MtProperty(this, "\x89\xce\x89\x8a", &unk70)); // fire
    list->FUN_002234b8(MtProperty(this, "\x91M\x8c\xf5", &unk74)); // flash
    list->FUN_002234b8(MtProperty(this, "\x93" "d\x8c\x82", &unk78)); // electricity
    list->FUN_002234b8(MtProperty(this, "\x97\xb0\x8e_", &unk7C)); // acid
    list->FUN_002234b8(MtProperty(this, "\x95X\x8c\x8b", &unk80)); // ice
    list->FUN_002234b8(MtProperty(this, "CQC", &unk84));
    list->FUN_002234b8(MtProperty(this, "\x8e" "d\x8a|\x82\xaf", &unk88)); // traps
    list->FUN_002234b8(MtProperty(this, "EmAtk1", &mEmAtk[0]));
    list->FUN_002234b8(MtProperty(this, "EmAtk2", &mEmAtk[1]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    // clang-format on
}

} // namespace mercs
