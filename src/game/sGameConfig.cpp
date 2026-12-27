#include "game/sGameConfig.h"

namespace mercs {

sGameConfig::cControl::MyDTI sGameConfig::cControl::DTI("sGameConfig::cControl", dtiOf<MtObject>(), sizeof(cControl), 0,
                                                        0, 0, 1);
sGameConfig::MyDTI sGameConfig::DTI("sGameConfig", dtiOf<cSystem>(), sizeof(sGameConfig), 0, 0, 0, 1);

sGameConfig::cControl::cControl() : unk08(1) {
}

sGameConfig::cControl::~cControl() {
}

sGameConfig::sGameConfig() {
    unk24 = 1;
    unk25 = 0;
    unk28 = 20;
    unk2C = 20;
    mControls[0].unk04 = 0;
}

sGameConfig::~sGameConfig() {
}

void sGameConfig::vf18() {
}

void sGameConfig::vf1C() {
}

} // namespace mercs
