#include "game/rSwitchParts.h"
#include "game/cSwitchParam.h"
#include "engine/MtDTI.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk001de250.h"
#include <string.h>

namespace mercs {

#ifdef NON_MATCHING
// The inlined constructor stores the list's members through a register of their own.
MT_NEW_INSTANCE(rSwitchParts)
#endif

rSwitchParts::~rSwitchParts() {
}

void rSwitchParts::vf10(MtPropertyList* list) {
    cResource::vf10(list);
}

#ifdef NON_MATCHING
// The original has a call here that the linker removed, probably to an empty function of the base; cResource::vf18
// has no address to name.
void rSwitchParts::vf3C() {
    cResource::vf18();
    mSetList.deleteAll();
}
#endif

u32* rSwitchParts::FUN_006fdae8(u32 crc) const {
    for (u32 i = 0; i < mSetList.mLength; i++) {
        cSwitchParam* param = static_cast<cSwitchParam*>(mSetList.mpArray[i]);
        if (FUN_00478bfc(param->mSet.mName.c_str(), 0xffffffff) == crc) {
            return param->mSet.mParts;
        }
    }
    return 0;
}

cSwitchParam::~cSwitchParam() {
}

#ifdef NON_MATCHING
// The compiler inlines the reset function, which the original calls, so the factory and the two functions that add
// sets differ; their string assignments also differ, as the original checks the source for null. The original's
// constant table, which vf10 reads, starts with a zero word that nothing reads.
MT_NEW_INSTANCE(cSwitchParam)

void cSwitchParam::Set::FUN_00502314() {
    for (u32 i = 0; i < 4; i++) {
        mParts[i] = 0;
    }
    mName = "";
}

void cSwitchParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mSet.mName, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "param", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mParts", mSet.mParts, MtProperty::ATTR_ARRAY, 4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    if (mpTarget) {
        MtPropertyList properties;
        mpTarget->mpObject->vf10(&properties);
        MtProperty* prop = properties.FUN_006c34a8("Parts");
        if (prop) {
            list->FUN_002234b8(
                MtProperty(this, "Parts", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
            for (prop = prop->mpNext; prop; prop = prop->mpNext) {
                prop->mAttr |= MtProperty::ATTR_GROUP;
                list->FUN_002234b8(*prop);
                if (strcmp(prop->mName, "PartsDisp") == 0) {
                    break;
                }
            }
            list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
        }
    }
}

void rSwitchParts::FUN_005023d8() {
    struct DefaultSet {
        const char* mName;
        u32 mBits; // the names are ours
    };

    mSetList.deleteAll();
    const DefaultSet sets[2] = { { "Default", 0xffffffff }, { "Sequence", 0 } };
    for (u32 i = 0; i < 2; i++) {
        cSwitchParam* param = new cSwitchParam;
        for (u32 j = 0; j < 4; j++) {
            param->mSet.mParts[j] = sets[i].mBits;
        }
        param->mSet.mName = sets[i].mName;
        mSetList.push(param);
    }
}

bool rSwitchParts::vf2C(MtStream& stream) {
    vf3C();
    Unk001de250 reader(&stream, 0x1000);
    u32 magic = reader.vf0C();
    u32 version = reader.vf0C();
    if (magic != 0x707773 || version != 0x100) {
        return false;
    }
    u32 num = reader.vf0C();
    for (u32 i = 0; i < num; i++) {
        cSwitchParam* param = new cSwitchParam;
        reader.FUN_001ddd30(param->mSet.mParts, sizeof(param->mSet.mParts));
        u32 length = reader.vf0C();
        char* str = new ((Unk00722300())) char[length + 1];
        reader.FUN_001dd668(str, length + 1);
        param->mSet.mName = str;
        if (strcmp("Default", param->mSet.mName.c_str()) == 0 || strcmp("Sequence", param->mSet.mName.c_str()) == 0) {
            param->unk1C = true;
        }
        mSetList.push(param);
        delete[] str;
    }
    return true;
}
#endif

} // namespace mercs
