#include "engine/sArea.h"
#include "engine/MtPropertyList.h"

#include <string.h>

MT_NEW_INSTANCE(sArea::AreaInfo)
MT_NEW_INSTANCE(sArea)

sArea::AreaInfo::MyDTI sArea::AreaInfo::DTI("sArea::AreaInfo", dtiOf<MtObject>(), sizeof(sArea::AreaInfo));
sArea::MyDTI sArea::DTI("sArea", dtiOf<cSystem>(), sizeof(sArea));

void sArea::FUN_00607634(u32) {
}

sArea::AreaInfo* sArea::FUN_00607638(const MtDTI* dti) {
    for (u32 i = 0; i < mAreaInfoNum; i++) {
        if (mAreaInfo[i].mpDTI == dti) {
            return &mAreaInfo[i];
        }
    }
    AreaInfo* info = &mAreaInfo[mAreaInfoNum++];
    info->mpDTI = dti;
    return info;
}

void sArea::FUN_006076f4(const MtDTI* dti) {
    for (const MtDTI* child = dti->mpChild; child; child = child->mpNext) {
        bool abstract = child->mAttr & 1;
        if (!abstract && (child->unk20 == 0 || child->unk20 == DAT_008b6554)) {
            AreaInfo* info = FUN_00607638(child);
            cArea* area = static_cast<cArea*>(child->newInstance());
            info->mpDTI = child;
            info->mName = area->vf2C();
            AreaInfo* parent = FUN_00607638(area->vf28());
            if (!parent->mpChild) {
                parent->mpChild = info;
            } else {
                AreaInfo* last = parent->mpChild;
                while (AreaInfo* next = last->mpNext) {
                    last = next;
                }
                last->mpNext = info;
                info->mpPrev = last;
                parent = last->mpParent;
            }
            info->mpParent = parent;
            delete area;
        }
        FUN_006076f4(child);
    }
}

#ifdef NON_MATCHING
// The original calls the list's adding function here; this file's two calls are few enough that it is inlined.
void sArea::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpArea", MtProperty::TYPE_CLASS_REF, &sArea::getArea, &sArea::setArea, 0,
                                  &sArea::FUN_00718554, &sArea::FUN_00607634));
    list->FUN_002234b8(MtProperty(this, "mAreaPt", &mAreaPt, MtProperty::ATTR_READ_ONLY));
}
#endif

void sArea::vf2C(const MtDTI* dti) {
    mpRequest = dti;
}

void sArea::vf1C() {
    for (s32 i = 0; i < 8; i++) {
        if (!mpArea[i]) {
            break;
        }
        if (!mpArea[i]->mInit) {
            if (!mpArea[i]->vf18()) {
                break;
            }
            mpArea[i]->vf1C();
            mpArea[i]->mInit = true;
        }
        mpArea[i]->vf20();
    }
    if (mpRequest && (mAreaPt == 0 || mpArea[mAreaPt - 1]->mInit)) {
        FUN_00607b7c(mpRequest);
        mpRequest = 0;
    }
}

void sArea::vf18() {
    for (s32 i = 7; i >= 0; i--) {
        if (mpArea[i]) {
            if (mpArea[i]->mInit) {
                mpArea[i]->vf24();
            }
            delete mpArea[i];
            mpArea[i] = 0;
        }
    }
    mpRequest = 0;
    mAreaPt = 0;
}

void sArea::vf28() {
    const MtDTI* dtis[8];
    for (u32 i = 0; i < mAreaPt; i++) {
        dtis[i] = mpArea[i]->getDTI();
    }
    for (s32 i = mAreaPt - 1; i >= 0; i--) {
        mpArea[i]->vf24();
        delete mpArea[i];
        mpArea[i] = 0;
    }
    for (u32 i = 0; i < mAreaPt; i++) {
        mpArea[i] = static_cast<cArea*>(dtis[i]->newInstance());
        mpArea[i]->mAreaPt = i;
    }
}

void sArea::setArea(cArea* pArea, u32 no) {
    mpArea[no] = pArea;
}

#ifdef NON_MATCHING
// Only the address of the string differs: the file's constant table starts with more constants than vf10 makes.
sArea::AreaInfo::AreaInfo() : mName("") {
    mpDTI = 0;
    mpNext = 0;
    mpPrev = 0;
    mpChild = 0;
    mpParent = 0;
}
#endif

void sArea::FUN_00607b7c(const MtDTI* dti) {
    AreaInfo* info = FUN_00607638(dti);
    s32 num = -1;
    for (AreaInfo* p = info; p; p = p->mpParent) {
        num++;
    }
    AreaInfo* path[8];
    s32 no = num;
    for (AreaInfo* p = info; p; p = p->mpParent) {
        path[--no] = p;
        if (no == 0) {
            break;
        }
    }
    s32 keep = 0;
    for (s32 i = 0; i < static_cast<s32>(mAreaPt); i++) {
        if (i >= num) {
            break;
        }
        bool other = !mpArea[i]->getDTI()->isKindOf(*path[i]->mpDTI);
        if (other) {
            break;
        }
        keep++;
    }
    if (keep && static_cast<s32>(mAreaPt) == num && static_cast<s32>(mAreaPt) == keep) {
        keep--;
    }
    for (s32 i = mAreaPt - 1; i >= keep; i--) {
        mpArea[i]->vf24();
        delete mpArea[i];
        mpArea[i] = 0;
    }
    for (s32 i = keep; i < num; i++) {
        mpArea[i] = static_cast<cArea*>(path[i]->mpDTI->newInstance());
        mpArea[i]->mAreaPt = i;
    }
    mAreaPt = num;
}

#ifdef NON_MATCHING
// Only the address of the string differs: the file's constant table starts with more constants than vf10 makes.
sArea::sArea() {
    mpInstance = this;
    mAreaInfoNum = 0;
    mAreaPt = 0;
    mpRequest = 0;
    memset(mpArea, 0, sizeof(mpArea));
    FUN_00607638(&cArea::DTI)->mName = "AreaRoot";
    FUN_006076f4(&cArea::DTI);
}
#endif

sArea::~sArea() {
    for (s32 i = 7; i >= 0; i--) {
        if (mpArea[i]) {
            mpArea[i]->vf24();
            delete mpArea[i];
            mpArea[i] = 0;
        }
    }
    mpInstance = 0;
}
