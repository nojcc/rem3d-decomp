// The skinned meshes among the sbcs. The static initialiser that registers the class is not here yet.
#include "engine/MtPropertyList.h"
#include "engine/sCollision.h"
#include "engine/uDynamicSbc.h"

MT_NEW_INSTANCE(sCollision::cSbcSkinMesh)

sCollision::cSbcSkinMesh::~cSbcSkinMesh() {
    unk58.release();
}

// In Japanese, the group is the list of the registered skinned mesh collisions and the tree is the dynamic BVH.
void sCollision::cSbcSkinMesh::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(
        this,
        "\x93o\x98^\x83X\x83L\x83\x93\x83\x81\x83\x62\x83V\x83\x85\x83R\x83\x8a\x83W\x83\x87\x83\x93\x88\xea\x97\x97",
        MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDynamicSbcArray", unk58));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\x93\xae\x93IBVH", unk08));
}

#ifdef NON_MATCHING
// 0014f0c8. After the list grows, the original's length is in another register.
void sCollision::cSbcSkinMesh::FUN_0014f0c8(MtObject* object) {
    if (!object) {
        return;
    }
    if (object->getDTI()->mID == uDynamicSbc::DTI.mID) {
        unk58.push(object);
        unk6C = false;
    }
}
#endif

void sCollision::cSbcSkinMesh::FUN_0014f1c0(MtObject* object) {
    if (!object) {
        return;
    }
    if (object->getDTI()->mID == uDynamicSbc::DTI.mID) {
        uDynamicSbc* sbc = static_cast<uDynamicSbc*>(object);
        if (sbc->unk94) {
            unk08.FUN_00300e80(sbc->unk94);
            if (unk6C) {
                unk08.FUN_003013e4();
            }
        }
        unk58.eraseElement(object);
    }
}
