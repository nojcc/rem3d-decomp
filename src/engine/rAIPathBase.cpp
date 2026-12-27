#include "engine/rAIPathBase.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"

#include <string.h>

// 001cb0c4 is not written: the original calls it from FUN_001cba28, and written in this file it is inlined there.

MtObject* rAIPathBase::HierarchyArea::FUN_001cb120(u32 index) {
    if (index >= mNumberOfGeometry) {
        return 0;
    }
    return mpGeometryList[index];
}

void rAIPathBase::HierarchyArea::FUN_001cb138(MtObject* geometry, u32 index) {
    if (index < mNumberOfGeometry) {
        mpGeometryList[index] = geometry;
    }
}

void rAIPathBase::HierarchyArea::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
    list->FUN_002234b8(MtProperty(this, "mNumberOfGeometry", &mNumberOfGeometry));
    list->FUN_002234b8(MtProperty(this, "mpGeometryList", MtProperty::TYPE_CLASS_REF, &HierarchyArea::FUN_001cb120,
                                  &HierarchyArea::FUN_001cb138, 0, &HierarchyArea::FUN_001cb6e4,
                                  &HierarchyArea::FUN_001cb6ec));
    list->FUN_002234b8(MtProperty(this, "mID", &mID));
    list->FUN_002234b8(MtProperty(this, "mFirstIndex", &mFirstIndex));
    list->FUN_002234b8(MtProperty(this, "mLastIndex", &mLastIndex));
    list->FUN_002234b8(MtProperty(this, "mAttribute", &mAttribute));
    list->FUN_002234b8(MtProperty(this, "mParentID", &mParentID));
    list->FUN_002234b8(MtProperty(this, "mNumberOfChild", &mNumberOfChild));
    list->FUN_002234b8(MtProperty(this, "mpChild", MtProperty::TYPE_U8, &HierarchyArea::FUN_001cb7dc,
                                  &HierarchyArea::FUN_001cb7f4, 0, &HierarchyArea::FUN_001cb670,
                                  &HierarchyArea::FUN_001cb678));
    list->FUN_002234b8(MtProperty(this, "mNumberOfLink", &mNumberOfLink));
    list->FUN_002234b8(MtProperty(this, "mpLink", MtProperty::TYPE_U8, &HierarchyArea::FUN_001cb7b0,
                                  &HierarchyArea::FUN_001cb7c8, 0, &HierarchyArea::FUN_001cb5fc,
                                  &HierarchyArea::FUN_001cb604));
}

u32 rAIPathBase::HierarchyArea::FUN_001cb5fc() {
    return mNumberOfLink;
}

void rAIPathBase::HierarchyArea::FUN_001cb604(u32 num) {
    if (mpLink) {
        DTI.getAllocator()->memFree(mpLink);
    }
    if (num) {
        mpLink = static_cast<u8*>(DTI.getAllocator()->memAlloc(num, 16));
        memset(mpLink, 0, num);
        mNumberOfLink = num;
    }
}

u32 rAIPathBase::HierarchyArea::FUN_001cb670() {
    return mNumberOfChild;
}

void rAIPathBase::HierarchyArea::FUN_001cb678(u32 num) {
    if (mpChild) {
        DTI.getAllocator()->memFree(mpChild);
    }
    if (num) {
        mpChild = static_cast<u8*>(DTI.getAllocator()->memAlloc(num, 16));
        memset(mpChild, 0, num);
        mNumberOfChild = num;
    }
}

u32 rAIPathBase::HierarchyArea::FUN_001cb6e4() {
    return mNumberOfGeometry;
}

void rAIPathBase::HierarchyArea::FUN_001cb6ec(u32 num) {
    if (mpGeometryList) {
        for (u32 i = 0; i < mNumberOfGeometry; i++) {
            delete mpGeometryList[i];
        }
        delete[] mpGeometryList;
    }
    mpGeometryList = new ((Unk00722300())) MtObject*[num];
    for (u32 i = 0; i < num; i++) {
        mpGeometryList[i] = 0;
    }
    mNumberOfGeometry = num;
}

u32 rAIPathBase::HierarchyArea::FUN_001cb7b0(u32 index) {
    if (index >= mNumberOfLink) {
        return -1;
    }
    return mpLink[index];
}

void rAIPathBase::HierarchyArea::FUN_001cb7c8(u32 link, u32 index) {
    if (index < mNumberOfLink) {
        mpLink[index] = link;
    }
}

u32 rAIPathBase::HierarchyArea::FUN_001cb7dc(u32 index) {
    if (index >= mNumberOfChild) {
        return -1;
    }
    return mpChild[index];
}

void rAIPathBase::HierarchyArea::FUN_001cb7f4(u32 child, u32 index) {
    if (index < mNumberOfChild) {
        mpChild[index] = child;
    }
}

rAIPathBase::HierarchyArea::~HierarchyArea() {
    if (mpChild) {
        DTI.getAllocator()->memFree(mpChild);
    }
    if (mpLink) {
        DTI.getAllocator()->memFree(mpLink);
    }
    if (mpGeometryList) {
        for (u32 i = 0; i < mNumberOfGeometry; i++) {
            delete mpGeometryList[i];
        }
        delete[] mpGeometryList;
    }
}

void rAIPathBase::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mNumberOfArea", &mNumberOfArea));
    list->FUN_002234b8(MtProperty(this, "mpHierarchyArea", MtProperty::TYPE_CLASS_REF, &rAIPathBase::FUN_001cc2fc,
                                  &rAIPathBase::FUN_001cc314, 0, &rAIPathBase::FUN_001cba20,
                                  &rAIPathBase::FUN_001cba28));
}

u32 rAIPathBase::FUN_001cba20() {
    return mNumberOfArea;
}

void rAIPathBase::FUN_001cba28(u32 num) {
    Unk00722300 tag;
    if (mpHierarchyArea) {
        FUN_001cb0c4();
    }
    if (num) {
        mpHierarchyArea = new (tag) HierarchyArea*[num];
        for (u32 i = 0; i < num; i++) {
            mpHierarchyArea[i] = 0;
        }
        mNumberOfArea = num;
    }
}

MtObject* rAIPathBase::FUN_001cc2fc(u32 index) {
    if (index >= mNumberOfArea) {
        return 0;
    }
    return mpHierarchyArea[index];
}

void rAIPathBase::FUN_001cc314(MtObject* area, u32 index) {
    if (mpHierarchyArea && index < mNumberOfArea) {
        mpHierarchyArea[index] = static_cast<HierarchyArea*>(area);
    }
}

MT_NEW_INSTANCE(rAIPathBase::HierarchyArea)
