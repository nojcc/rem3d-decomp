#include "engine/cOwnerSystem.h"
#include "engine/MtPropertyList.h"

namespace nCollisionUtil {

void cOwnerSystem::FUN_0022f68c(MtObject* owner) {
    if (owner) {
        mpOwner = owner;
        mbRegistOwner = true;
        mbUnit = MtObject::DTI.isKindOf(cUnit::DTI);
    }
}

void cOwnerSystem::FUN_0022f728() {
    mpOwner = 0;
}

#ifdef NON_MATCHING
// 0022f734. The original calls FUN_002234b8; here the compiler puts its body in place, as it is used once.
void cOwnerSystem::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "RegistOwner", &mbRegistOwner, MtProperty::ATTR_READ_ONLY));
}
#endif

MtObject* cOwnerSystem::getOwner() const {
    return mpOwner;
}

cOwnerSystem::cOwnerSystem() : mpOwner(0), mbRegistOwner(false), mbUnit(false) {
}

cOwnerSystem::~cOwnerSystem() {
}

bool cOwnerSystem::FUN_006c5124() const {
    if (mbRegistOwner) {
        if (!mpOwner || !mpOwner->vf0C() ||
            (mbUnit && static_cast<cUnit*>(mpOwner)->getMoveLine() != 0x7f &&
             static_cast<cUnit*>(mpOwner)->getBeFlag() >= 3)) {
            return false;
        }
    }
    return true;
}

} // namespace nCollisionUtil

MT_NEW_INSTANCE(nCollisionUtil::cOwnerSystem)
