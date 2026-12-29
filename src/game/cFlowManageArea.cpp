#include "game/aStageBase.h"

#include "engine/sMain.h"

namespace mercs {

cFlowManageArea::MyDTI cFlowManageArea::DTI("cFlowManageArea", dtiOf<cArea>(), sizeof(cFlowManageArea), 0, 1, 0, 1);

cFlowManageArea::cFlowManageArea() {
    mFlowStateManager.unk04 = this;
}

cFlowManageArea::~cFlowManageArea() {
}

void cFlowManageArea::vf1C() {
    mFlowStateManager.vf18();
}

void cFlowManageArea::vf20() {
    if (!mFlowStateManager.mbEnd) {
        sMain* main = sMain::getInstance();
        if (main->unk50 || !main->mPause) {
            mFlowStateManager.vf1C();
        }
    }
}

void cFlowManageArea::vf24() {
    cArea::vf24();
    mFlowStateManager.vf20();
}

} // namespace mercs
