#include "engine/rGrassWind.h"

MT_NEW_INSTANCE_ARGS(rGrassWind::cParamSet, (0))

Unk0014b490::~Unk0014b490() {
}

rGrassWind::MyDTI rGrassWind::DTI("rGrassWind", dtiOf<cResource>(), sizeof(rGrassWind));
rGrassWind::cParamSet::MyDTI rGrassWind::cParamSet::DTI("rGrassWind::cParamSet", dtiOf<MtObject>(),
                                                        sizeof(rGrassWind::cParamSet));
