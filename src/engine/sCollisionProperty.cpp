// The properties of the collision system.
#include "engine/sCollision.h"

#include "engine/MtPropertyList.h"

#ifdef NON_MATCHING
// 00150ad0. The original loads its member pointers from one table for the whole of sCollision.cpp. The null ones that
// the property constructors load lie 0x400 further into it there, past those of functions that are not written, and
// the registers differ with that. Ours also gives FUN_0014cdc8 a second entry where it is the length of an array. It
// stays in a file of its own until then.
void sCollision::vf10(MtPropertyList* list) {
    MtPropertyList unused; // the original builds a second list that nothing is added to

    list->FUN_002234b8(MtProperty(this, "Collision Version", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Collision Version Group", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "System", MtProperty::TYPE_U32, &sCollision::FUN_0015c554, &sCollision::FUN_0015a01c));
    list->FUN_002234b8(
        MtProperty(this, "Resource(Sbc)", MtProperty::TYPE_U32, &sCollision::FUN_00160d58, &sCollision::FUN_0015a01c));
    list->FUN_002234b8(MtProperty(this, "Resource(HeightField)", MtProperty::TYPE_U32, &sCollision::FUN_00174298,
                                  &sCollision::FUN_0015a01c));
    list->FUN_002234b8(
        MtProperty(this, "Core(BVH)", MtProperty::TYPE_U32, &sCollision::FUN_0014fddc, &sCollision::FUN_0015a01c));
    list->FUN_002234b8(
        MtProperty(this, "Core(Grid)", MtProperty::TYPE_U32, &sCollision::FUN_00152230, &sCollision::FUN_0015a01c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this,
                                  "\x8dX\x90V\x8a\xd6\x90\x94\x83\x8d\x83"
                                  "b\x83N",
                                  &mUpdateLock)); // 更新関数ロック: lock of the update function
    list->FUN_002234b8(MtProperty(
        this, "\x83X\x83N\x83\x8d\x81[\x83\x8b\x83R\x83\x8a\x83W\x83\x87\x83\x93\x8b\xa4\x92\xca\x90\xdd\x92\xe8",
        MtProperty::TYPE_PAGE_BEGIN,
        MtProperty::ATTR_4)); // スクロールコリジョン共通設定: common settings of scroll collision
    list->FUN_002234b8(MtProperty(this, "\x92n\x8c`\x8ap\x93x", MtProperty::TYPE_GROUP,
                                  MtProperty::ATTR_4)); // 地形角度: terrain angles
    list->FUN_002234b8(MtProperty(this, "\x92n\x8c`\x8ap\x93x(\x8d\xe2)", MtProperty::TYPE_F32,
                                  &sCollision::FUN_00152240, &sCollision::FUN_00152430,
                                  MtProperty::ATTR_READ_ONLY)); // 地形角度(坂): slope
    list->FUN_002234b8(MtProperty(this, "\x92n\x8c`\x8ap\x93x(\x95\xc7)", MtProperty::TYPE_F32,
                                  &sCollision::FUN_0014fdec, &sCollision::FUN_0014fdfc,
                                  MtProperty::ATTR_READ_ONLY)); // 地形角度(壁): wall
    list->FUN_002234b8(MtProperty(this, "\x92n\x8c`\x8ap\x93x(\x93V\x88\xe4)", MtProperty::TYPE_F32,
                                  &sCollision::FUN_00156104, &sCollision::FUN_00156678,
                                  MtProperty::ATTR_READ_ONLY)); // 地形角度(天井): ceiling
    list->FUN_002234b8(
        MtProperty(this, "\x92n\x96\xca\x94\xbb\x92\xe8\x8ap\x93x\x94\xcd\x88\xcd", MtProperty::TYPE_RANGEF,
                   &sCollision::FUN_00165884, &sCollision::FUN_00165b54,
                   MtProperty::ATTR_800 | MtProperty::ATTR_GROUP)); // 地面判定角度範囲: angles taken for ground
    list->FUN_002234b8(
        MtProperty(this, "\x8d\xe2\x94\xbb\x92\xe8\x8ap\x93x\x94\xcd\x88\xcd", MtProperty::TYPE_RANGEF,
                   &sCollision::FUN_0016404c, &sCollision::FUN_00164074,
                   MtProperty::ATTR_800 | MtProperty::ATTR_GROUP)); // 坂判定角度範囲: angles taken for a slope
    list->FUN_002234b8(MtProperty(this, "\x95\xc7\x94\xbb\x92\xe8\x8ap\x93x\x94\xcd\x88\xcd(+\x92l)",
                                  MtProperty::TYPE_RANGEF, &sCollision::FUN_0016b948, &sCollision::FUN_0014fdf4,
                                  MtProperty::ATTR_800 |
                                      MtProperty::ATTR_GROUP)); // 壁判定角度範囲(+値): angles taken for a wall, plus
    list->FUN_002234b8(MtProperty(this, "\x95\xc7\x94\xbb\x92\xe8\x8ap\x93x\x94\xcd\x88\xcd(-\x92l)",
                                  MtProperty::TYPE_RANGEF, &sCollision::FUN_0016d7ac, &sCollision::FUN_0016d8f8,
                                  MtProperty::ATTR_800 |
                                      MtProperty::ATTR_GROUP)); // 壁判定角度範囲(-値): angles taken for a wall, minus
    list->FUN_002234b8(
        MtProperty(this, "\x93V\x88\xe4\x94\xbb\x92\xe8\x8ap\x93x\x94\xcd\x88\xcd", MtProperty::TYPE_RANGEF,
                   &sCollision::FUN_0016a850, &sCollision::FUN_0016a87c,
                   MtProperty::ATTR_800 | MtProperty::ATTR_GROUP)); // 天井判定角度範囲: angles taken for a ceiling
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\x91\xae\x90\xab\x92l", MtProperty::TYPE_GROUP,
                                  MtProperty::ATTR_4)); // 属性値: attribute values
    list->FUN_002234b8(MtProperty(this, "\x8b\xad\x90\xa7\x91\xae\x90\xab\x92l(\x92n\x96\xca)",
                                  &mForceAttrGround)); // 強制属性値(地面): forced attribute, ground
    list->FUN_002234b8(MtProperty(this, "\x8b\xad\x90\xa7\x91\xae\x90\xab\x92l(\x8d\xe2)",
                                  &mForceAttrSlope)); // 強制属性値(坂): forced attribute, slope
    list->FUN_002234b8(MtProperty(this, "\x8b\xad\x90\xa7\x91\xae\x90\xab\x92l(\x95\xc7)",
                                  &mForceAttrWall)); // 強制属性値(壁): forced attribute, wall
    list->FUN_002234b8(MtProperty(this,
                                  "\x83"
                                  "f\x83t\x83H\x83\x8b\x83g\x83}\x83"
                                  "e\x83\x8a\x83"
                                  "A\x83\x8b",
                                  &mDefaultMaterial)); // デフォルトマテリアル: default material
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(
        this, "adjustPosition\x93\xe0\x95\x94\x8f\x88\x97\x9d\x97p\x83p\x83\x89\x83\x81\x81[\x83^\x90\xdd\x92\xe8",
        MtProperty::TYPE_PAGE_BEGIN)); // adjustPosition内部処理用パラメータ設定: parameters of adjustPosition
    list->FUN_002234b8(MtProperty(
        this, "\x92n\x96\xca\x90\x82\x92\xbc\x97\x8e\x89\xba\x95\xe2\x90\xb3\x92\xe2\x8e~\xe8\x87\x92l(\x92\xe2\x8e~)",
        &unk44)); // 地面垂直落下補正停止閾値(停止): when to stop correcting a fall, at rest
    list->FUN_002234b8(MtProperty(
        this,
        "\x92n\x96\xca\x90\x82\x92\xbc\x97\x8e\x89\xba\x95\xe2\x90\xb3\x92\xe2\x8e~\xe8\x87\x92l(\x88\xda\x93\xae)",
        &unk48)); // 地面垂直落下補正停止閾値(移動): the same, moving
    list->FUN_002234b8(MtProperty(this, "mAdjPosMvSkipEpsilon", &mAdjPosMvSkipEpsilon));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "SbcListInfo", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "SbcNum", MtProperty::TYPE_U32, &sCollision::FUN_0014cdc8,
                                  &sCollision::FUN_0015242c, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Sbc", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "SBC Info", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mSbcList", MtProperty::TYPE_CLASS_REF, &sCollision::FUN_0017b5f4,
                                  &sCollision::FUN_0017b60c, MtProperty::ATTR_GROUP, &sCollision::FUN_0014cdc8,
                                  &sCollision::FUN_0014ce5c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(
        MtProperty(this, "\x91SSbc\x93o\x98^\x8b\xad\x90\xa7\x89\xf0\x8f\x9c",
                   static_cast<MtProperty::Func>(&sCollision::FUN_0015e7f4),
                   MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON)); // 全Sbc登録強制解除: take every sbc off
    list->FUN_002234b8(MtProperty(this, "\x88\xea\x8a\x87\x90\xdd\x92\xe8", MtProperty::TYPE_GROUP,
                                  MtProperty::ATTR_4)); // 一括設定: set all at once
    list->FUN_002234b8(MtProperty(this, "\x91SSbc\x95\x5c\x8e\xa6ON",
                                  static_cast<MtProperty::Func>(&sCollision::FUN_001523a4),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON)); // 全Sbc表示ON: show every sbc
    list->FUN_002234b8(MtProperty(this, "\x91SSbc\x95\x5c\x8e\xa6OFF",
                                  static_cast<MtProperty::Func>(&sCollision::FUN_001540c0),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON)); // 全Sbc表示OFF: hide every sbc
    list->FUN_002234b8(MtProperty(this, "\x91SSbc\x97L\x8c\xf8\x89\xbb",
                                  static_cast<MtProperty::Func>(&sCollision::FUN_00156634),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON)); // 全Sbc有効化: enable every sbc
    list->FUN_002234b8(MtProperty(this, "\x91SSbc\x96\xb3\x8c\xf8\x89\xbb",
                                  static_cast<MtProperty::Func>(&sCollision::FUN_00158f20),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON)); // 全Sbc無効化: disable every sbc
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "ThresholdRayLength", MtProperty::TYPE_F32, &sCollision::FUN_001730ec,
                                  &sCollision::FUN_00173294));
    list->FUN_002234b8(MtProperty(this, "adjPos Setting", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "ThresholdLen", &unk5C));
    list->FUN_002234b8(MtProperty(this, "StopLenSq", &unk60));
    list->FUN_002234b8(MtProperty(this, "Epsilon(LT)", &unk64));
    list->FUN_002234b8(MtProperty(this, "Epsilon(GE)", &unk68));
    list->FUN_002234b8(MtProperty(this, "mAdjPosSinkIn2AdjConvexNum", &mAdjPosSinkIn2AdjConvexNum));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "\x8a\xee\x96{\x8c`\x8f\xf3SCR\x93o\x98^\x8f\xee\x95\xf1",
                                  unk3290)); // 基本形状SCR登録情報: registrations of basic shapes
    list->FUN_002234b8(MtProperty(this,
                                  "\x83X\x83L\x83\x93\x83\x81\x83"
                                  "b\x83V\x83\x85\x83R\x83\x8a\x83W\x83\x87\x83\x93\x93o\x98^\x8f\xee\x95\xf1",
                                  unk46C0)); // スキンメッシュコリジョン登録情報: registrations of skin meshes
    list->FUN_002234b8(MtProperty(this,
                                  "\x83n\x83"
                                  "C\x83g\x83t\x83"
                                  "B\x81[\x83\x8b\x83h\x83R\x83\x8a\x83W\x83\x87\x83\x93\x93o\x98^\x8f\xee\x95\xf1",
                                  unk4730)); // ハイトフィールドコリジョン登録情報: registrations of height fields
    list->FUN_002234b8(MtProperty(this, "Sbc Detail Info", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mSbcArray", mSbcArray, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "HiDetail", MtProperty::TYPE_PAGE_BEGIN));
    mSbcArray.vf10(list);
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "Collider Info", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mFlgRunColliderInSystem", &mFlgRunColliderInSystem));
    list->FUN_002234b8(MtProperty(this, "mCollider", mCollider, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ResetNodeSize", static_cast<MtProperty::Func>(&sCollision::FUN_0017c65c),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

// The original has this with the node lists' other functions. There the constructor of the first property is called,
// not put in place, and the offsets into the table of member function constants are others.
#ifdef NON_MATCHING
void sCollision::NodeList::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mNodeListIndex", &mNodeListIndex));
    list->FUN_002234b8(MtProperty(this, "Active", &unk04));
    list->FUN_002234b8(MtProperty(this, "BVH", &unk0C));
    list->FUN_002234b8(MtProperty(this, "BVH(Force Update)", &unk0D, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mPassiveNodeBVH", mPassiveNodeBVH, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mTotalNodeNum", &mTotalNodeNum));
    list->FUN_002234b8(MtProperty(this, "mTotalRequestNum", &mTotalRequestNum));
}
#endif
