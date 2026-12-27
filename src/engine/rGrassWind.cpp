#include "engine/rGrassWind.h"

MT_NEW_INSTANCE_ARGS(rGrassWind::cParamSet, (0))

rGrassWind::MyDTI rGrassWind::DTI("rGrassWind", dtiOf<cResource>(), sizeof(rGrassWind));
rGrassWind::cParamSet::MyDTI rGrassWind::cParamSet::DTI("rGrassWind::cParamSet", dtiOf<MtObject>(),
                                                        sizeof(rGrassWind::cParamSet));
