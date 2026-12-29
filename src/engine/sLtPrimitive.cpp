#include "engine/sLtPrimitive.h"

#include <string.h>

MT_NEW_INSTANCE(sLtPrimitive)

void sLtPrimitive::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mDrawPrimitive", &mDrawPrimitive, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mHDRLegacy", &mHDRLegacy, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDepthDiv", &mDepthDiv));
    list->FUN_002234b8(MtProperty(this, "mLineWidth", &mLineWidth));
    list->FUN_002234b8(MtProperty(this, "mZOffsetScale", &mZOffsetScale));
    list->FUN_002234b8(MtProperty(this, "mPrimModelLtNum", &mPrimModelLtNum));
    list->FUN_002234b8(MtProperty(this, "mPrimAlphaClip", &mPrimAlphaClip));
    list->FUN_002234b8(
        MtProperty(this, "Sprite Offset", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    addSpriteOffset(list);
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}

void sLtPrimitive::vf28() {
    mpBufferManager->reset();
    mpTagManager->FUN_0024e34c(mpPrim, PRIM_NUM);
    mpPrim[0]->FUN_0049236c();
    mpTexHandleManager->set0C(1);
}

cPrimTagList::Result sLtPrimitive::vf30() {
    return mpPrim[0]->FUN_00492314();
}

cPrimTagList::Result sLtPrimitive::vf34(cDraw* context) {
    cPrim* prim = mpPrim[0];
    u32 num = prim->mpTagList->getMarkNum();
    if (num != 0) {
        cPrimTagList::SortEntry* work =
            static_cast<cPrimTagList::SortEntry*>(DAT_008ee120[6]->memAlloc(num * sizeof(cPrimTagList::SortEntry), 16));
        prim->FUN_004925e0(work);
        DAT_008ee120[6]->memFree(work);
        DrawList list;
        list.mpEntries = prim->mpTagList->getMarkEntry(0);
        list.mNum = num;
        vf40(context, &list);
    }
    return prim->FUN_004922d4();
}

void sLtPrimitive::vf54() {
    mpPrim[0]->FUN_0049236c();
}

cPrim* sLtPrimitive::FUN_001f7714(cDraw* context, u32 type, const void* owner) {
    cPrim* prim = mpPrim[0];
    prim->FUN_004923d4(context);
    prim->setState(cPrim::State().type(type), owner);
    return prim;
}

cPrim* sLtPrimitive::FUN_001f774c(cDraw* context, u32 type, const void* owner) {
    cPrim* prim = mpPrim[0];
    if (type == 2) {
        prim->FUN_004923d4(context);
        prim->setState(cPrim::State().type(12), owner);
        return prim;
    }
    prim->FUN_004923d4(context);
    prim->setState(cPrim::State().type(6), owner);
    return prim;
}

sLtPrimitive::sLtPrimitive(u32 vertexSize, u32 indexSize, u32 tagNum)
    : unk14(0), unk38(0), mpTexHandleManager(0), mpBufferManager(0), mpTagManager(0) {
    mPrimModelLtNum = 8;
    mPrimAlphaClip = 0.001f;
    mSpriteOffsetX = 0.0f;
    mSpriteOffsetY = 0.0f;
    mDrawPrimitive = true;
    mLineWidth = 1.0f;
    mZOffsetScale = 1.0f;
    mDepthDiv = 4;
    mHDRLegacy = false;
    memset(unk28, 0, sizeof(unk28));
    for (u32 i = 0; i < PRIM_NUM; i++) {
        mpPrim[i] = 0;
    }
    vf38(vertexSize, indexSize, tagNum);
}

sLtPrimitive::~sLtPrimitive() {
    for (u32 i = 0; i < PRIM_NUM; i++) {
        if (mpPrim[i]) {
            delete mpPrim[i];
            mpPrim[i] = 0;
        }
    }
    if (mpTexHandleManager) {
        delete mpTexHandleManager;
        mpTexHandleManager = 0;
    }
    if (mpBufferManager) {
        delete mpBufferManager;
        mpBufferManager = 0;
    }
    if (mpTagManager) {
        delete mpTagManager;
        mpTagManager = 0;
    }
    unk14 = 2;
}
