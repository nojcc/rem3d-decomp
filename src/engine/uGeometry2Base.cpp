#include "engine/uGeometry2Base.h"

uGeometry2Base::MyDTI uGeometry2Base::DTI("uGeometry2Base", dtiOf<cUnit>(), sizeof(uGeometry2Base), 0, 1, 0, 0);

uGeometry2Base::uGeometry2Base() {
}

uGeometry2Base::~uGeometry2Base() {
}

MtObject* uGeometry2Base::MyDTI::newInstance() const {
    return 0;
}
