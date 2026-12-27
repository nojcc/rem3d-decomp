#include "game/cMercePopokarimuState.h"

namespace mercs {

MtObject* cMercePopokarimuState::MyDTI::newInstance() const {
    return 0;
}
MT_NEW_INSTANCE(cMercePopokarimuStateWait)
MT_NEW_INSTANCE(cMercePopokarimuStateWalkBgn)
MT_NEW_INSTANCE(cMercePopokarimuStateWalk)
MT_NEW_INSTANCE(cMercePopokarimuStateWalkEnd)
MT_NEW_INSTANCE(cMercePopokarimuStateWalkStop)
MT_NEW_INSTANCE(cMercePopokarimuStateRunBgn)
MT_NEW_INSTANCE(cMercePopokarimuStateRun)
MT_NEW_INSTANCE(cMercePopokarimuStateRunEnd)
MT_NEW_INSTANCE(cMercePopokarimuStateStamp)
MT_NEW_INSTANCE(cMercePopokarimuStateTurn)
MT_NEW_INSTANCE(cMercePopokarimuStateThreat)
MT_NEW_INSTANCE(cMercePopokarimuStateTakeOff)
MT_NEW_INSTANCE(cMercePopokarimuStateFly)
MT_NEW_INSTANCE(cMercePopokarimuStateLand)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckArm)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckJump)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckDash)
MT_NEW_INSTANCE(cMercePopokarimuStateAtckDive)
MT_NEW_INSTANCE(cMercePopokarimuStateDamage)
MT_NEW_INSTANCE(cMercePopokarimuStateToDown)
MT_NEW_INSTANCE(cMercePopokarimuStateDown)
MT_NEW_INSTANCE(cMercePopokarimuStateGetup)
MT_NEW_INSTANCE(cMercePopokarimuStateDmgFall)
MT_NEW_INSTANCE(cMercePopokarimuStateDie)
MT_NEW_INSTANCE(cMercePopokarimuStateWarpIn)
MT_NEW_INSTANCE(cMercePopokarimuStateWarpOut)

cMercePopokarimuStateWait::~cMercePopokarimuStateWait() {
}

void cMercePopokarimuStateWait::vf30(uCharaBase* chara) {
    static_cast<uMercePopokarimu*>(chara)->unk1388 = 0.0f;
}

cMercePopokarimuStateWalkBgn::~cMercePopokarimuStateWalkBgn() {
}

void cMercePopokarimuStateWalkBgn::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateWalk::~cMercePopokarimuStateWalk() {
}

void cMercePopokarimuStateWalk::vf30(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unkE88.FUN_005e3ecc();
    enemy->FUN_005ed948();
}

cMercePopokarimuStateWalkEnd::~cMercePopokarimuStateWalkEnd() {
}

void cMercePopokarimuStateWalkEnd::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateWalkStop::~cMercePopokarimuStateWalkStop() {
}

void cMercePopokarimuStateWalkStop::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateRunBgn::~cMercePopokarimuStateRunBgn() {
}

void cMercePopokarimuStateRunBgn::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateRun::~cMercePopokarimuStateRun() {
}

void cMercePopokarimuStateRun::vf30(uCharaBase* chara) {
    uMercePopokarimu* enemy = static_cast<uMercePopokarimu*>(chara);
    enemy->unkE88.FUN_005e3ecc();
    enemy->FUN_005ed948();
}

cMercePopokarimuStateRunEnd::~cMercePopokarimuStateRunEnd() {
}

void cMercePopokarimuStateRunEnd::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateStamp::~cMercePopokarimuStateStamp() {
}

cMercePopokarimuStateTurn::~cMercePopokarimuStateTurn() {
}

cMercePopokarimuStateThreat::~cMercePopokarimuStateThreat() {
}

void cMercePopokarimuStateThreat::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateTakeOff::~cMercePopokarimuStateTakeOff() {
}

cMercePopokarimuStateFly::~cMercePopokarimuStateFly() {
}

cMercePopokarimuStateLand::~cMercePopokarimuStateLand() {
}

void cMercePopokarimuStateLand::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateAtckArm::~cMercePopokarimuStateAtckArm() {
}

void cMercePopokarimuStateAtckArm::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
}

cMercePopokarimuStateAtckJump::~cMercePopokarimuStateAtckJump() {
}

#ifdef NON_MATCHING
// Only the registers of the stores differ.
void cMercePopokarimuStateAtckJump::vf30(uCharaBase* chara) {
    chara->unkCF8->unk07 = 1;
    chara->unkCF8->unk70 = true;
    chara->unkCF8->unk71 = 0;
    chara->FUN_005ed948();
}
#endif

cMercePopokarimuStateAtckDash::~cMercePopokarimuStateAtckDash() {
}

void cMercePopokarimuStateAtckDash::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
    static_cast<uMercePopokarimu*>(chara)->FUN_004faac8();
}

cMercePopokarimuStateAtckDive::~cMercePopokarimuStateAtckDive() {
}

void cMercePopokarimuStateAtckDive::vf30(uCharaBase* chara) {
    chara->FUN_005ed948();
    chara->unkCF8->setUnk71(false);
    static_cast<uMercePopokarimu*>(chara)->FUN_004faac8();
}

cMercePopokarimuStateDamage::~cMercePopokarimuStateDamage() {
}

cMercePopokarimuStateToDown::~cMercePopokarimuStateToDown() {
}

cMercePopokarimuStateDown::~cMercePopokarimuStateDown() {
}

cMercePopokarimuStateGetup::~cMercePopokarimuStateGetup() {
}

cMercePopokarimuStateDmgFall::~cMercePopokarimuStateDmgFall() {
}

cMercePopokarimuStateDie::~cMercePopokarimuStateDie() {
}

cMercePopokarimuStateWarpIn::~cMercePopokarimuStateWarpIn() {
}

void cMercePopokarimuStateWarpIn::vf30(uCharaBase* chara) {
    chara->unk04_10 |= 2;
    chara->unkCF8->setUnk04(true);
    MtVector3 scale = static_cast<uMercePopokarimu*>(chara)->unk13A8;
    chara->mScale = scale;
}

cMercePopokarimuStateWarpOut::~cMercePopokarimuStateWarpOut() {
}

void cMercePopokarimuStateWarpOut::vf30(uCharaBase* chara) {
    chara->unk04_10 |= 2;
    chara->unkCF8->setUnk04(true);
    MtVector3 scale = static_cast<uMercePopokarimu*>(chara)->unk13A8;
    chara->mScale = scale;
}

} // namespace mercs
