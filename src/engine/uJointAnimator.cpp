#include "engine/uJointAnimator.h"
#include "engine/MtPropertyList.h"

void uJointAnimator::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mBlendRatio", &mBlendRatio));
}
