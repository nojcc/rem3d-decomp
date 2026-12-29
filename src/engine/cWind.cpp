#include "engine/cWind.h"

MT_NEW_INSTANCE(cWind)

cWind::MyDTI cWind::DTI("cWind", dtiOf<MtObject>(), sizeof(cWind));

cWind::~cWind() {
}

void cWind::setWindDir(const MtVector3& dir) {
}

void cWind::setSpeedCycle(f32 value) {
    mSpeed.unk8 = value;
}

void cWind::setSpeedParam(const MtRange& param) {
    unk68.middle = param.middle();
    unk68.half = param.halfWidth();
}

void cWind::setDirYawCycle(f32 value) {
    mDirYaw.unk8 = value;
}

void cWind::setDirYawParam(const MtRange& param) {
    unk60.middle = param.middle();
    unk60.half = param.halfWidth();
}

void cWind::setSpeedAmpRate(f32 value) {
    if (value < 3.57f) {
        value = 3.57f;
    } else if (value > 4.0f) {
        value = 4.0f;
    }
    mSpeed.unk4 = value;
}

void cWind::setDirPitchCycle(f32 value) {
    mDirPitch.unk8 = value;
}

void cWind::setDirPitchParam(const MtRange& param) {
    unk58.middle = param.middle();
    unk58.half = param.halfWidth();
}

void cWind::setDirYawAmpRate(f32 value) {
    if (value < 3.57f) {
        value = 3.57f;
    } else if (value > 4.0f) {
        value = 4.0f;
    }
    mDirYaw.unk4 = value;
}

void cWind::setSpeedAmpValue(f32 value) {
    if (value < 0.01f) {
        value = 0.01f;
    } else if (value > 0.99f) {
        value = 0.99f;
    }
    mSpeed.unk0 = value;
}

void cWind::setSpeedCycleAdd(f32 value) {
    mSpeed.unkC = value;
}

void cWind::setDirYawAmpValue(f32 value) {
    if (value < 0.01f) {
        value = 0.01f;
    } else if (value > 0.99f) {
        value = 0.99f;
    }
    mDirYaw.unk0 = value;
}

void cWind::setDirYawCycleAdd(f32 value) {
    mDirYaw.unkC = value;
}

void cWind::setDirPitchAmpRate(f32 value) {
    if (value < 3.57f) {
        value = 3.57f;
    } else if (value > 4.0f) {
        value = 4.0f;
    }
    mDirPitch.unk4 = value;
}

void cWind::setDirPitchAmpValue(f32 value) {
    if (value < 0.01f) {
        value = 0.01f;
    } else if (value > 0.99f) {
        value = 0.99f;
    }
    mDirPitch.unk0 = value;
}

void cWind::setDirPitchCycleAdd(f32 value) {
    mDirPitch.unkC = value;
}

MtVector3 cWind::getWindDir() const {
    return unk8.getNormalized();
}

f32 cWind::getSpeedCycle() const {
    return mSpeed.unk8;
}

MtRange cWind::getSpeedParam() const {
    f32 middle = unk68.middle;
    f32 half = unk68.half;
    MtRange param;
    if (half < 0.0f) {
        param.low = middle + half;
        param.width = half * -2.0f;
    } else {
        param.low = middle - half;
        param.width = half * 2.0f;
    }
    return param;
}

f32 cWind::getDirYawCycle() const {
    return mDirYaw.unk8;
}

MtRange cWind::getDirYawParam() const {
    f32 middle = unk60.middle;
    f32 half = unk60.half;
    MtRange param;
    if (half < 0.0f) {
        param.low = middle + half;
        param.width = half * -2.0f;
    } else {
        param.low = middle - half;
        param.width = half * 2.0f;
    }
    return param;
}

f32 cWind::getSpeedAmpRate() const {
    return mSpeed.unk4;
}

f32 cWind::getDirPitchCycle() const {
    return mDirPitch.unk8;
}

MtRange cWind::getDirPitchParam() const {
    f32 middle = unk58.middle;
    f32 half = unk58.half;
    MtRange param;
    if (half < 0.0f) {
        param.low = middle + half;
        param.width = half * -2.0f;
    } else {
        param.low = middle - half;
        param.width = half * 2.0f;
    }
    return param;
}

f32 cWind::getDirYawAmpRate() const {
    return mDirYaw.unk4;
}

f32 cWind::getSpeedAmpValue() const {
    return mSpeed.unk0;
}

f32 cWind::getSpeedCycleAdd() const {
    return mSpeed.unkC;
}

f32 cWind::getDirYawAmpValue() const {
    return mDirYaw.unk0;
}

f32 cWind::getDirYawCycleAdd() const {
    return mDirYaw.unkC;
}

f32 cWind::getDirPitchAmpRate() const {
    return mDirPitch.unk4;
}

f32 cWind::getDirPitchAmpValue() const {
    return mDirPitch.unk0;
}

f32 cWind::getDirPitchCycleAdd() const {
    return mDirPitch.unkC;
}

void cWind::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Wind", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mBaseDir", &mBaseDir));
    list->FUN_002234b8(MtProperty(this, "mWindDir", MtProperty::TYPE_VECTOR3, &cWind::getWindDir, &cWind::setWindDir,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "WindDirPitch", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mDirPitchCycle", MtProperty::TYPE_F32, &cWind::getDirPitchCycle, &cWind::setDirPitchCycle));
    list->FUN_002234b8(MtProperty(this, "mDirPitchCycleAdd", MtProperty::TYPE_F32, &cWind::getDirPitchCycleAdd,
                                  &cWind::setDirPitchCycleAdd));
    list->FUN_002234b8(MtProperty(this, "mDirPitchAmpValue", MtProperty::TYPE_F32, &cWind::getDirPitchAmpValue,
                                  &cWind::setDirPitchAmpValue));
    list->FUN_002234b8(MtProperty(this, "mDirPitchAmpRate", MtProperty::TYPE_F32, &cWind::getDirPitchAmpRate,
                                  &cWind::setDirPitchAmpRate));
    list->FUN_002234b8(MtProperty(this, "mDirPitchParam", MtProperty::TYPE_RANGEF, &cWind::getDirPitchParam,
                                  &cWind::setDirPitchParam));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "WindDirYaw", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mDirYawCycle", MtProperty::TYPE_F32, &cWind::getDirYawCycle, &cWind::setDirYawCycle));
    list->FUN_002234b8(MtProperty(this, "mDirYawCycleAdd", MtProperty::TYPE_F32, &cWind::getDirYawCycleAdd,
                                  &cWind::setDirYawCycleAdd));
    list->FUN_002234b8(MtProperty(this, "mDirYawAmpValue", MtProperty::TYPE_F32, &cWind::getDirYawAmpValue,
                                  &cWind::setDirYawAmpValue));
    list->FUN_002234b8(
        MtProperty(this, "mDirYawAmpRate", MtProperty::TYPE_F32, &cWind::getDirYawAmpRate, &cWind::setDirYawAmpRate));
    list->FUN_002234b8(
        MtProperty(this, "mDirYawParam", MtProperty::TYPE_RANGEF, &cWind::getDirYawParam, &cWind::setDirYawParam));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "WindSpeed", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mSpeedCycle", MtProperty::TYPE_F32, &cWind::getSpeedCycle, &cWind::setSpeedCycle));
    list->FUN_002234b8(
        MtProperty(this, "mSpeedCycleAdd", MtProperty::TYPE_F32, &cWind::getSpeedCycleAdd, &cWind::setSpeedCycleAdd));
    list->FUN_002234b8(
        MtProperty(this, "mSpeedAmpValue", MtProperty::TYPE_F32, &cWind::getSpeedAmpValue, &cWind::setSpeedAmpValue));
    list->FUN_002234b8(
        MtProperty(this, "mSpeedAmpRate", MtProperty::TYPE_F32, &cWind::getSpeedAmpRate, &cWind::setSpeedAmpRate));
    list->FUN_002234b8(
        MtProperty(this, "mSpeedParam", MtProperty::TYPE_RANGEF, &cWind::getSpeedParam, &cWind::setSpeedParam));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
