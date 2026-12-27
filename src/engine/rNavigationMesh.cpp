#include "engine/rNavigationMesh.h"
#include "engine/MtPropertyList.h"

#include <string.h>

// nodeData's functions come before the mesh's here, as their constants do in the file's table.

void rNavigationMesh::nodeData::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mIndex", &mIndex));
    list->FUN_002234b8(MtProperty(this, "mNumberOfAttribute", &mNumberOfAttribute));
    list->FUN_002234b8(MtProperty(this, "mpAttribute", MtProperty::TYPE_U32, &nodeData::FUN_00250a60,
                                  &nodeData::FUN_00250a6c, 0, &nodeData::FUN_00250a80, &nodeData::FUN_00250a88));
}

u32 rNavigationMesh::nodeData::FUN_00250a60(u32 index) {
    return mpAttribute[index];
}

void rNavigationMesh::nodeData::FUN_00250a6c(u32 attribute, u32 index) {
    if (index < mNumberOfAttribute) {
        mpAttribute[index] = attribute;
    }
}

u32 rNavigationMesh::nodeData::FUN_00250a80() {
    return mNumberOfAttribute;
}

// The names are ours.
static inline void newWords(u32*& words, u32 num) {
    words = static_cast<u32*>(rNavigationMesh::nodeData::DTI.getAllocator()->memAlloc(num * sizeof(u32), 16));
    memset(words, 0, num * sizeof(u32));
}

static inline u32* newWords(u32 num) {
    u32* words;
    newWords(words, num);
    return words;
}

void rNavigationMesh::nodeData::FUN_00250a88(u32 num) {
    if (mpAttribute) {
        u32* words = newWords(num);
        u32 kept;
        if (mNumberOfAttribute < num) {
            kept = mNumberOfAttribute;
        } else {
            kept = num;
        }
        for (u32 i = 0; i < kept; i++) {
            words[i] = mpAttribute[i];
        }
        DTI.getAllocator()->memFree(mpAttribute);
        newWords(mpAttribute, num);
        for (u32 i = 0; i < kept; i++) {
            mpAttribute[i] = words[i];
        }
        DTI.getAllocator()->memFree(words);
    } else {
        newWords(mpAttribute, num);
    }
    mNumberOfAttribute = num;
}

rNavigationMesh::nodeData::nodeData() {
    mIndex = -1;
    mpAttribute = 0;
    mNumberOfAttribute = 0;
    unk10 = 0;
    unk18 = DAT_008edab0;
    unk28 = 0.0f;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
}

rNavigationMesh::nodeData::~nodeData() {
    if (!unk44) {
        if (mpAttribute) {
            DTI.getAllocator()->memFree(mpAttribute);
        }
        if (unk2C) {
            DTI.getAllocator()->memFree(unk2C);
        }
        if (unk34) {
            DTI.getAllocator()->memFree(unk34);
        }
        if (unk3C) {
            DTI.getAllocator()->memFree(unk3C);
        }
    }
}

MT_NEW_INSTANCE(rNavigationMesh::nodeData)

void rNavigationMesh::vf10(MtPropertyList* list) {
    rAIPathBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCoreHeader.magic", &mCoreHeader.magic));
    list->FUN_002234b8(MtProperty(this, "mCoreHeader.version", &mCoreHeader.version));
    list->FUN_002234b8(MtProperty(this, "mCoreHeader.type", &mCoreHeader.type));
    list->FUN_002234b8(MtProperty(this, "mpNode", MtProperty::TYPE_CLASS_REF, &rNavigationMesh::FUN_00250838,
                                  &rNavigationMesh::FUN_00250848, 0, &rNavigationMesh::FUN_00250444,
                                  &rNavigationMesh::FUN_0025044c));
    list->FUN_002234b8(MtProperty(this, "mpNodeInfo", MtProperty::TYPE_CLASS_REF, &rNavigationMesh::FUN_0024f560,
                                  &rNavigationMesh::FUN_0024f570, 0, &rNavigationMesh::FUN_002504f8,
                                  &rNavigationMesh::FUN_00250500));
}
