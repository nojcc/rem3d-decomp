// The height fields among the sbcs. One static initialiser registers these classes; it is not here yet.
#include "engine/sCollision.h"
#include "engine/MtPropertyList.h"

MT_NEW_INSTANCE(sCollision::cSbcHeightField::cHeightField)
MT_NEW_INSTANCE(sCollision::cSbcHeightField)

sCollision::cSbcHeightField::cHeightField::~cHeightField() {
    releaseResource(mpHeightField);
}

cResource* sCollision::cSbcHeightField::cHeightField::FUN_0015334c() {
    return mpHeightField;
}

void sCollision::cSbcHeightField::cHeightField::FUN_00153354(cResource* resource) {
    releaseResource(mpHeightField);
    mpHeightField = resource;
    if (mpHeightField) {
        mpHeightField->FUN_00697924();
        unk04 = true;
    }
}

void sCollision::cSbcHeightField::cHeightField::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Active", &unk04));
    unk08.FUN_001384d0(list, this, "mType", "mGroup", "mGroupIndex");
    list->FUN_002234b8(MtProperty(this, "mpHeightField", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cHeightField::FUN_0015334c),
                                  reinterpret_cast<MtProperty::SetResource>(&cHeightField::FUN_00153354)));
}

// The group is called, in Japanese, the list of the registered height fields.
void sCollision::cSbcHeightField::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "\x93o\x98^\x83n\x83\x43\x83g\x83t\x83\x42\x81[\x83\x8b\x83h\x88\xea\x97\x97",
                                  MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mHeightFieldArray", mHeightFieldArray));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

sCollision::cSbcHeightField::~cSbcHeightField() {
    mHeightFieldArray.deleteAll();
}

void sCollision::cSbcHeightField::FUN_00153600() {
    mHeightFieldArray.deleteAll();
}
