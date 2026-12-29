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
