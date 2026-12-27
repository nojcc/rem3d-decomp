#include "engine/cPrimTexHandle.h"

cPrimTexHandle::MyDTI cPrimTexHandle::DTI("cPrimTexHandle", dtiOf<cPrimObj>(), sizeof(cPrimTexHandle));

MT_NEW_INSTANCE(cPrimTexHandle)

cPrimTexHandle::cPrimTexHandle() : unk04(0), unk08(0), unk0C(0), unk10(0), unk14(0), unk18(0), unk1C(0) {
}

cPrimTexHandle::~cPrimTexHandle() {
}
