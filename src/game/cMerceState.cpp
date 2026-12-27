#include "game/cMerceState.h"
#include "game/cMerceStateArrangeMove.h"
#include "game/uMerceEnemy.h"
#include "nex/Unk0039b810.h"

namespace mercs {

cMerceState::MyDTI cMerceState::DTI("cMerceState", dtiOf<cCharaStateBase>(), sizeof(cMerceState), 0, 1, 0, 1);
cMerceStateArrangeMove::MyDTI cMerceStateArrangeMove::DTI("cMerceStateArrangeMove", dtiOf<cCharaStateBase>(),
                                                          sizeof(cMerceStateArrangeMove), 0, 0, 0, 1);
cMerceStateArrangeMove_PatternA::MyDTI cMerceStateArrangeMove_PatternA::DTI("cMerceStateArrangeMove_PatternA",
                                                                            dtiOf<cMerceStateArrangeMove>(),
                                                                            sizeof(cMerceStateArrangeMove_PatternA), 0,
                                                                            0, 0, 1);
cMerceStateArrangeMove_PatternB::MyDTI cMerceStateArrangeMove_PatternB::DTI("cMerceStateArrangeMove_PatternB",
                                                                            dtiOf<cMerceStateArrangeMove>(),
                                                                            sizeof(cMerceStateArrangeMove_PatternB), 0,
                                                                            0, 0, 1);
cMerceStateArrangeMove_PatternC::MyDTI cMerceStateArrangeMove_PatternC::DTI("cMerceStateArrangeMove_PatternC",
                                                                            dtiOf<cMerceStateArrangeMove>(),
                                                                            sizeof(cMerceStateArrangeMove_PatternC), 0,
                                                                            0, 0, 1);
cMerceStateArrangeMove_PatternD::MyDTI cMerceStateArrangeMove_PatternD::DTI("cMerceStateArrangeMove_PatternD",
                                                                            dtiOf<cMerceStateArrangeMove>(),
                                                                            sizeof(cMerceStateArrangeMove_PatternD), 0,
                                                                            0, 0, 1);

MtObject* cMerceState::MyDTI::newInstance() const {
    return 0;
}

#ifdef NON_MATCHING
// The original calls the constructor and returns, where this jumps to it.
MT_NEW_INSTANCE(cMerceStateArrangeMove)
#endif
MT_NEW_INSTANCE(cMerceStateArrangeMove_PatternA)
MT_NEW_INSTANCE(cMerceStateArrangeMove_PatternB)
MT_NEW_INSTANCE(cMerceStateArrangeMove_PatternC)
MT_NEW_INSTANCE(cMerceStateArrangeMove_PatternD)

cMerceStateArrangeMove_PatternA::~cMerceStateArrangeMove_PatternA() {
}

cMerceStateArrangeMove_PatternB::~cMerceStateArrangeMove_PatternB() {
}

cMerceStateArrangeMove_PatternC::~cMerceStateArrangeMove_PatternC() {
}

cMerceStateArrangeMove_PatternD::~cMerceStateArrangeMove_PatternD() {
}

void cMerceState::vf1C(uCharaBase*) {
}

void cMerceState::vf20(uCharaBase*) {
}

void cMerceState::vf24(uCharaBase*) {
}

void cMerceState::vf28(uCharaBase*) {
}

void cMerceState::vf2C(uCharaBase* chara) {
    if (chara) {
        static_cast<uMerceEnemy*>(chara)->FUN_004fb004();
    }
}

void cMerceState::vf30(uCharaBase*) {
}

cMerceStateArrangeMove::cMerceStateArrangeMove()
    : cCharaStateBase(8, 0), unk1C(0.0f), unk2C(0.0f), unk54(0.0f), unk58(0), unk6C(0.0f), unk7C(0.0f), unk8C(0.0f),
      unkB4(0.0f) {
}

void cMerceStateArrangeMove::vf18(uCharaBase* chara, u32 arg, const void*) {
    uMerceEnemy* enemy = static_cast<uMerceEnemy*>(chara);
    enemy->FUN_004f9dac();
    enemy->mArmor = 2;
    switch (arg) {
        case 1:
            enemy->FUN_004faeac();
            break;
        case 2:
            enemy->FUN_004fabac();
            break;
        case 3:
            enemy->FUN_004fb998();
            enemy->FUN_004f9dc0(0);
            break;
    }
}

void cMerceStateArrangeMove::vf2C(uCharaBase*) {
}

void cMerceStateArrangeMove::vf30(uCharaBase* chara) {
    static_cast<uMerceEnemy*>(chara)->FUN_004f9dc0(1);
    chara->mArmor = 0;
}

} // namespace mercs
