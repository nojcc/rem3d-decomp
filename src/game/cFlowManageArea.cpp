#include "game/aStageBase.h"

#include "engine/sMain.h"

namespace mercs {

cFlowManageArea::MyDTI cFlowManageArea::DTI("cFlowManageArea", dtiOf<cArea>(), sizeof(cFlowManageArea), 0, 1, 0, 1);

cFlowManageArea::cFlowManageArea() {
    mStateManager.unk04 = this;
}

cFlowManageArea::~cFlowManageArea() {
}

void cFlowManageArea::vf1C() {
    mStateManager.vf18();
}

void cFlowManageArea::vf20() {
    if (!mStateManager.mbEnd) {
        sMain* main = sMain::getInstance();
        if (main->unk50 || !main->mPause) {
            mStateManager.vf1C();
        }
    }
}

void cFlowManageArea::vf24() {
    cArea::vf24();
    mStateManager.vf20();
}

} // namespace mercs
