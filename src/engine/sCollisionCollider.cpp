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
