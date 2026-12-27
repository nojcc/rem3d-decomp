#include "engine/rModel.h"

MT_NEW_INSTANCE(rModel)

rModel::Dti rModel::DTI("rModel", dtiOf<cResource>(), sizeof(rModel));

rModel::~rModel() {
    FUN_00618d64();
}
