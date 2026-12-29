#include "engine/cArea.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk008edcc0.h"

cArea::MyDTI cArea::DTI("cArea", dtiOf<MtObject>(), sizeof(cArea), 0, 1, 0, 0);

// Some files keep this pointer and never read it.
static Unk008edcc0* const spAllocator = Unk008edcc0::getInstance();

MtObject* cArea::MyDTI::newInstance() const {
    return 0;
}

const MtDTI* cArea::vf28() {
    return &DTI;
}

void cArea::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Area", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mInit", &mInit, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mRno", &mRno, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAreaPt", &mAreaPt, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void cArea::vf1C() {
}

bool cArea::vf18() {
    return true;
}

void cArea::vf20() {
}

void cArea::vf24() {
}

const char* cArea::vf2C() {
    return getDTI()->getName();
}

#ifdef NON_MATCHING
// The original has the critical section's constructor in place.
cArea::cArea() : mRno(0), mInit(false), mAreaPt(0) {
}
#endif

cArea::~cArea() {
}
