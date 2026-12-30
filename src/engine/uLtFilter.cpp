#include "engine/uFilter.h"
#include "engine/MtPropertyList.h"

// The file's name is a guess: it fits the order of the static initialisers, which sets only limits on it.
uFilter::MyDTI uFilter::DTI("uFilter", dtiOf<cUnit>(), sizeof(uFilter), 0, 1, 0, 0);

void uFilter::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "DisplayLevel", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPass", &mPass));
    list->FUN_002234b8(MtProperty(this, "mPriority", &mPriority));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
