#include "engine/MtPropertyList.h"
#include "engine/cAIService.h"

cAIService::~cAIService() {
}

void cAIService::vf10(MtPropertyList* list) {
    cAIObject::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mName", &mName));
}

void cAIService::vf18() {
}

void cAIService::vf1C() {
}
