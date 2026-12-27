#include "engine/MtObject.h"

MtObject::MyDTI MtObject::DTI("MtObject", 0, sizeof(MtObject), 0, 1);

MtObject* MtObject::MyDTI::newInstance() const {
    return new MtObject;
}

void MtObject::vf10(MtPropertyList* list) {
}

bool MtObject::FUN_0071b9a0(const MtDTI& type) const {
    return getDTI()->isKindOf(type);
}

MtObject* MtObject::FUN_0066dba0(const MtDTI& type) {
    if (!FUN_0071b9a0(type)) {
        return 0;
    }
    return this;
}
