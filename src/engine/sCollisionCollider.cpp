// The collider and what the nodes it tests carry. One static initialiser registers these classes; it is not here
// yet.
#include "engine/sCollision.h"

// The original copies the three null functions with other registers.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(sCollision::ActiveNodeInfo)
#endif
MT_NEW_INSTANCE(sCollision::ColliderActiveNodeInfo)
MT_NEW_INSTANCE(sCollision::ColliderPassiveNodeInfo)
MT_NEW_INSTANCE(sCollision::NodeList)
MT_NEW_INSTANCE(sCollision::Collider::cNodeListArray)
MT_NEW_INSTANCE(sCollision::Collider)

sCollision::ActiveNodeInfo::~ActiveNodeInfo() {
}

sCollision::ColliderActiveNodeInfo::~ColliderActiveNodeInfo() {
}

sCollision::ColliderPassiveNodeInfo::~ColliderPassiveNodeInfo() {
}

#ifdef NON_MATCHING
// The original calls MtArray's destructor; ours has it in place.
sCollision::Collider::cNodeListArray::~cNodeListArray() {
}
#endif

void sCollision::Collider::cNodeListArray::FUN_0017bf0c(bool value) {
    for (u32 i = 0, num = mLength; i < num; i++) {
        NodeList* list = static_cast<NodeList*>(i >= mLength ? 0 : mpArray[i]);
        if (list) {
            list->unk04 = value;
        }
    }
}

void sCollision::NodeList::FUN_0017e98c(u32, nCollision::cCollisionNodeObject* other, PairWork* work) {
    ActiveNodeInfo* info = work->info;
    (info->unk08->*info->unk14)(info->unk04, other, info->unk24);
}

void sCollision::NodeList::FUN_0017f058(u32, nCollision::cCollisionNodeObject* other, u32 b, u32 c, PairWork* work) {
    ActiveNodeInfo* info = work->info;
    (info->unk08->*info->unk1C)(info->unk04, other, b, c, info->unk24);
}

bool sCollision::NodeList::FUN_0017f0ac(u32, nCollision::cCollisionNodeObject* node, ActiveNodeInfo* info) {
    return FUN_0017f0b8(info, node, 0);
}
