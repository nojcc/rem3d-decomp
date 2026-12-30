#include "engine/cRemoteCall.h"
#include "engine/MtPropertyList.h"

cRemoteCall::MyDTI cRemoteCall::DTI("cRemoteCall", dtiOf<MtObject>(), sizeof(cRemoteCall));

cRemoteCall::cRemoteCall() : mAttribute(0) {
}

void cRemoteCall::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mAttribute", &mAttribute, MtProperty::ATTR_READ_ONLY));
}
