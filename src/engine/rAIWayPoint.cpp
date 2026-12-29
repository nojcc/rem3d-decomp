#include "engine/rAIWayPoint.h"
#include "engine/MtPropertyList.h"
#include <string.h>

rAIWayPoint::Link::MyDTI rAIWayPoint::Link::DTI("rAIWayPoint::Link", dtiOf<MtObject>(), sizeof(rAIWayPoint::Link));
rAIWayPoint::Node::MyDTI rAIWayPoint::Node::DTI("rAIWayPoint::Node", dtiOf<MtObject>(), sizeof(rAIWayPoint::Node));
rAIWayPoint::MyDTI rAIWayPoint::DTI("rAIWayPoint", dtiOf<cResource>(), sizeof(rAIWayPoint));

MT_NEW_INSTANCE(rAIWayPoint)
MT_NEW_INSTANCE(rAIWayPoint::Link)
MT_NEW_INSTANCE(rAIWayPoint::Node)

u32 rAIWayPoint::Link::getAttribute(u32 i) {
    if (i >= mNumberOfAttribute) {
        return 0;
    }
    return mpAttribute[i];
}

void rAIWayPoint::Link::setAttribute(u32 attribute, u32 i) {
    if (i < mNumberOfAttribute) {
        mpAttribute[i] = attribute;
    }
}

void rAIWayPoint::Link::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mID", &mID));
    list->FUN_002234b8(MtProperty(this, "mNumberOfAttribute", &mNumberOfAttribute));
    list->FUN_002234b8(MtProperty(this, "mpAttribute", MtProperty::TYPE_U32, &Link::getAttribute, &Link::setAttribute,
                                  0, &Link::FUN_001cc7a8, &Link::FUN_001cc7b0));
    list->FUN_002234b8(MtProperty(this, "mCost", &mCost));
    list->FUN_002234b8(MtProperty(this, "mSize", &mSize));
    list->FUN_002234b8(MtProperty(this, "mHeight", &mHeight));
}

u32 rAIWayPoint::Link::FUN_001cc7a8() {
    return mNumberOfAttribute;
}

void rAIWayPoint::Link::FUN_001cc7b0(u32 num) {
    if (mpAttribute) {
        DTI.FUN_008048e0()->memFree(mpAttribute);
        mpAttribute = 0;
    }
    if (num) {
        mpAttribute = static_cast<u32*>(DTI.FUN_008048e0()->memAlloc(num * sizeof(u32), 16));
        memset(mpAttribute, 0, num * sizeof(u32));
    }
    mNumberOfAttribute = num;
}

rAIWayPoint::Link::Link() {
    mID = 0;
    mNumberOfAttribute = 0;
    mpAttribute = 0;
    mCost = 0.0f;
    mSize = 0.0f;
    mHeight = 0.0f;
    unk4 = 0;
}

rAIWayPoint::Link::~Link() {
    if (!unk4 && mpAttribute) {
        DTI.FUN_008048e0()->memFree(mpAttribute);
    }
}

u32 rAIWayPoint::Node::getExpData(u32 i) {
    if (i >= mNumberOfExpData) {
        return 0;
    }
    return mpExpData[i];
}

void rAIWayPoint::Node::setExpData(u32 data, u32 i) {
    if (i < mNumberOfExpData) {
        mpExpData[i] = data;
    }
}

MtObject* rAIWayPoint::Node::getGeometry() {
    return mpGeometry;
}

void rAIWayPoint::Node::setGeometry(MtObject* geometry) {
    if (mpGeometry) {
        delete mpGeometry;
    }
    mpGeometry = geometry;
}

u32 rAIWayPoint::Node::getAttribute(u32 i) {
    if (i >= mNumberOfAttribute) {
        return 0;
    }
    return mpAttribute[i];
}

void rAIWayPoint::Node::setAttribute(u32 attribute, u32 i) {
    if (i < mNumberOfAttribute) {
        mpAttribute[i] = attribute;
    }
}

void rAIWayPoint::Node::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mID", &mID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mNumberOfAttribute", &mNumberOfAttribute, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mNumberOfLink", &mNumberOfLink, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mNumberOfExpData", &mNumberOfExpData, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpAttribute", MtProperty::TYPE_U32, &Node::getAttribute, &Node::setAttribute,
                                  0, &Node::FUN_001ccefc, &Node::FUN_001ccf04));
    list->FUN_002234b8(MtProperty(this, "mpLink", MtProperty::TYPE_CLASS, &Node::getLink, &Node::setLink, 0,
                                  &Node::FUN_001ccdbc, &Node::FUN_001ccdc4));
    list->FUN_002234b8(MtProperty(this, "mpExpData", MtProperty::TYPE_U32, &Node::getExpData, &Node::setExpData, 0,
                                  &Node::FUN_001cce7c, &Node::FUN_001cce84));
    list->FUN_002234b8(MtProperty(this, "mType", &mType));
    list->FUN_002234b8(
        MtProperty(this, "mpGeometry", MtProperty::TYPE_CLASS_REF, &Node::getGeometry, &Node::setGeometry));
}

u32 rAIWayPoint::Node::FUN_001ccdbc() {
    return mNumberOfLink;
}

void rAIWayPoint::Node::FUN_001ccdc4(u32 num) {
    if (mpLink) {
        delete[] mpLink;
        mpLink = 0;
    }
    if (num) {
        mpLink = new Link[num];
    }
    mNumberOfLink = num;
}

u32 rAIWayPoint::Node::FUN_001cce7c() {
    return mNumberOfExpData;
}

void rAIWayPoint::Node::FUN_001cce84(u32 num) {
    if (mpExpData) {
        DTI.FUN_008048e0()->memFree(mpExpData);
        mpExpData = 0;
    }
    if (num) {
        mpExpData = static_cast<u32*>(DTI.FUN_008048e0()->memAlloc(num * sizeof(u32), 16));
        memset(mpExpData, 0, num * sizeof(u32));
    }
    mNumberOfExpData = num;
}

u32 rAIWayPoint::Node::FUN_001ccefc() {
    return mNumberOfAttribute;
}

void rAIWayPoint::Node::FUN_001ccf04(u32 num) {
    if (mpAttribute) {
        DTI.FUN_008048e0()->memFree(mpAttribute);
        mpAttribute = 0;
    }
    if (num) {
        mpAttribute = static_cast<u32*>(DTI.FUN_008048e0()->memAlloc(num * sizeof(u32), 16));
        memset(mpAttribute, 0, num * sizeof(u32));
    }
    mNumberOfAttribute = num;
}

rAIWayPoint::Link* rAIWayPoint::Node::getLink(u32 i) {
    if (i >= mNumberOfLink) {
        return 0;
    }
    return &mpLink[i];
}

// Not matching: the original works out the address of the link before it loads the value to store in it, and branches
// around the two loads of the source's attribute; the calls, the stores and their order are the same.
#ifdef NON_MATCHING
void rAIWayPoint::Node::setLink(Link* link, u32 i) {
    if (i < mNumberOfLink) {
        mpLink[i].mID = link->mID;
        mpLink[i].FUN_001cc7b0(link->mNumberOfAttribute);
        for (u32 n = 0; n < link->mNumberOfAttribute; n++) {
            mpLink[i].setAttribute(link->getAttribute(n), n);
        }
        mpLink[i].mCost = link->mCost;
    }
}
#endif

rAIWayPoint::Node::~Node() {
    if (mpLink) {
        delete[] mpLink;
    }
    if (mpGeometry) {
        delete mpGeometry;
    }
    if (!unk30) {
        if (mpAttribute) {
            DTI.FUN_008048e0()->memFree(mpAttribute);
        }
        if (mpExpData) {
            DTI.FUN_008048e0()->memFree(mpExpData);
        }
    }
}

void rAIWayPoint::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCoreHeader.magic", &mCoreHeader.magic));
    list->FUN_002234b8(MtProperty(this, "mCoreHeader.version", &mCoreHeader.version));
    list->FUN_002234b8(MtProperty(this, "mCoreHeader.expansion", &mCoreHeader.expansion));
}

const char* rAIWayPoint::vf1C() const {
    return "way";
}

rAIWayPoint::~rAIWayPoint() {
    if (unk6C) {
        delete unk6C;
    }
    if (unk78) {
        for (u32 i = 0; i < unk74; i++) {
            if (unk78[i]) {
                delete unk78[i];
            }
        }
        delete[] unk78;
    }
    if (unk7C) {
        DTI.FUN_008048e0()->memFree(unk7C);
    }
}
