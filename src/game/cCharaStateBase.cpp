#include "game/cCharaStateBase.h"
#include "nex/Unk0039b810.h"

namespace mercs {

cCharaStateBase::MyDTI cCharaStateBase::DTI("cCharaStateBase", dtiOf<MtObject>(), sizeof(cCharaStateBase), 0, 1, 0, 1);

cCharaStateBase::cCharaStateBase(u8 unk0C, u32 unk08) : unk04(0), unk08(unk08), unk0C(unk0C) {
}

cCharaStateBase::~cCharaStateBase() {
}

void cCharaStateBase::vf1C(uCharaBase*) {
}

void cCharaStateBase::vf20(uCharaBase*) {
}

void cCharaStateBase::vf24(uCharaBase*) {
}

void cCharaStateBase::vf28(uCharaBase*) {
}

void cCharaStateBase::vf2C(uCharaBase*) {
}

void cCharaStateBase::vf30(uCharaBase*) {
}

void cCharaStateBase::vf18(uCharaBase*, u32, const void*) {
}

} // namespace mercs
