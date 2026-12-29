#include "game/rItemParam.h"

#include "engine/MtNew.h"
#include "game/classId.h"

#include <string.h>

namespace mercs {

void rItemParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "magic", &magic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "version", &version, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "num", &num, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "paramList", MtProperty::TYPE_CLASS_REF, &rItemParam::FUN_004ec4f0,
                                  &rItemParam::FUN_004ec508, 0, &rItemParam::FUN_004ebcd0, &rItemParam::FUN_004ebcd8));
    cResource::vf10(list);
}

void rItemParam::ItemParam::vf10(MtPropertyList* list) {
    // 名前: name
    list->FUN_002234b8(MtProperty(this, "\x96\xbc\x91O", &mName));
    // ＩＤ: ID
    list->FUN_002234b8(MtProperty(this,
                                  "\x82h\x82"
                                  "c",
                                  &mId, MtProperty::ATTR_READ_ONLY));
    // タイプ: type
    list->FUN_002234b8(MtProperty(this,
                                  "\x83^\x83"
                                  "C\x83v",
                                  reinterpret_cast<u32*>(&mType), MtProperty::ATTR_READ_ONLY));
    // 値の数: number of values
    list->FUN_002234b8(MtProperty(this, "\x92l\x82\xcc\x90\x94", &mValueNum, MtProperty::ATTR_READ_ONLY));
    // 値リスト: list of values
    list->FUN_002234b8(MtProperty(this, "\x92l\x83\x8a\x83X\x83g", mpValue,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_ARRAY, mValueNum));
    // 配置データ: placement data
    list->FUN_002234b8(MtProperty(this,
                                  "\x94z\x92u\x83"
                                  "f\x81[\x83^",
                                  mPlacementData, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_ARRAY, 3));
    // ドロップデータ: drop data
    list->FUN_002234b8(MtProperty(this,
                                  "\x83h\x83\x8d\x83"
                                  "b\x83v\x83"
                                  "f\x81[\x83^",
                                  mDropData, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_ARRAY, 3));
    // フラグ: flags
    list->FUN_002234b8(MtProperty(this, "\x83t\x83\x89\x83O", &mFlag, MtProperty::ATTR_READ_ONLY));
}

rItemParam::ItemParam::ItemParam()
    : mId(ID_IT_GREEN_HERB), mType(1), mValueNum(1), mpValue(new((Unk00722300())) f32[mValueNum]) {
    for (u32 i = 0; i < mValueNum; i++) {
        mpValue[i] = 0.0f;
    }
    for (u32 i = 0; i < 3; i++) {
        mPlacementData[i] = 0.0f;
    }
    for (u32 i = 0; i < 3; i++) {
        mDropData[i] = 0.0f;
    }
    mFlag = 0;
}

rItemParam::ItemParam::~ItemParam() {
    if (mpValue) {
        delete[] mpValue;
        mpValue = 0;
    }
}

} // namespace mercs
