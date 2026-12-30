#include "engine/rSoundAttributeSe.h"

#include "engine/MtPropertyList.h"
#include "engine/Unk001e6d3c.h"

rSoundAttributeSe::MyDTI rSoundAttributeSe::DTI("rSoundAttributeSe", dtiOf<cResource>(), sizeof(rSoundAttributeSe));
rSoundAttributeSe::cSoundAttributeSeData::MyDTI
    rSoundAttributeSe::cSoundAttributeSeData::DTI("rSoundAttributeSe::cSoundAttributeSeData", dtiOf<MtObject>(),
                                                  sizeof(rSoundAttributeSe::cSoundAttributeSeData));
rSoundAttributeSeXml::MyDTI rSoundAttributeSeXml::DTI("rSoundAttributeSeXml", dtiOf<rSoundAttributeSe>(),
                                                      sizeof(rSoundAttributeSeXml));

MT_NEW_INSTANCE(rSoundAttributeSe::cSoundAttributeSeData)
MT_NEW_INSTANCE(rSoundAttributeSe)
MT_NEW_INSTANCE(rSoundAttributeSeXml)

void rSoundAttributeSe::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mAttributeSeDataNum", &mAttributeSeDataNum));
    list->FUN_002234b8(MtProperty(this, "mpAttributeSeData", MtProperty::TYPE_CLASS_REF,
                                  &rSoundAttributeSe::FUN_0026aa90, &rSoundAttributeSe::FUN_0026b0d8,
                                  MtProperty::ATTR_200 | MtProperty::ATTR_400, &rSoundAttributeSe::FUN_0026b0d0,
                                  &rSoundAttributeSe::FUN_0026b010));
}

rSoundAttributeSe::cSoundAttributeSeData* rSoundAttributeSe::FUN_0026aa90(s32 index) {
    if (isOutOfRange(index)) {
        return 0;
    }
    return &mpAttributeSeData[index];
}

void rSoundAttributeSe::cSoundAttributeSeData::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpReqResource", "resource", &mpReqResource, 0, 0));
    list->FUN_002234b8(MtProperty(this, "SeReqID_00", &mSeReqID_00));
    list->FUN_002234b8(MtProperty(this, "SeReqID_01", &mSeReqID_01));
    list->FUN_002234b8(MtProperty(this, "SeReqID_02", &mSeReqID_02));
    list->FUN_002234b8(MtProperty(this, "SeReqID_03", &mSeReqID_03));
    list->FUN_002234b8(MtProperty(this, "SeReqID_04", &mSeReqID_04));
    list->FUN_002234b8(MtProperty(this, "SeReqID_05", &mSeReqID_05));
    list->FUN_002234b8(MtProperty(this, "SeReqID_06", &mSeReqID_06));
    list->FUN_002234b8(MtProperty(this, "SeReqID_07", &mSeReqID_07));
    list->FUN_002234b8(MtProperty(this, "SeReqID_08", &mSeReqID_08));
    list->FUN_002234b8(MtProperty(this, "SeReqID_09", &mSeReqID_09));
    list->FUN_002234b8(MtProperty(this, "SeReqID_10", &mSeReqID_10));
    list->FUN_002234b8(MtProperty(this, "SeReqID_11", &mSeReqID_11));
    list->FUN_002234b8(MtProperty(this, "SeReqID_12", &mSeReqID_12));
    list->FUN_002234b8(MtProperty(this, "SeReqID_13", &mSeReqID_13));
    list->FUN_002234b8(MtProperty(this, "SeReqID_14", &mSeReqID_14));
    list->FUN_002234b8(MtProperty(this, "SeReqID_15", &mSeReqID_15));
}

void rSoundAttributeSe::cSoundAttributeSeData::vf18(const cSoundAttributeSeData* source) {
    if (source) {
        mSeReqID_00 = source->mSeReqID_00;
        mSeReqID_01 = source->mSeReqID_01;
        mSeReqID_02 = source->mSeReqID_02;
        mSeReqID_03 = source->mSeReqID_03;
        mSeReqID_04 = source->mSeReqID_04;
        mSeReqID_05 = source->mSeReqID_05;
        mSeReqID_06 = source->mSeReqID_06;
        mSeReqID_07 = source->mSeReqID_07;
        mSeReqID_08 = source->mSeReqID_08;
        mSeReqID_09 = source->mSeReqID_09;
        mSeReqID_10 = source->mSeReqID_10;
        mSeReqID_11 = source->mSeReqID_11;
        mSeReqID_12 = source->mSeReqID_12;
        mSeReqID_13 = source->mSeReqID_13;
        mSeReqID_14 = source->mSeReqID_14;
        mSeReqID_15 = source->mSeReqID_15;
        mpReqResource = source->mpReqResource;
    }
}

rSoundAttributeSe::cSoundAttributeSeData::cSoundAttributeSeData() {
    mSeReqID_00 = 0;
    mSeReqID_01 = 0;
    mSeReqID_02 = 0;
    mSeReqID_03 = 0;
    mSeReqID_04 = 0;
    mSeReqID_05 = 0;
    mSeReqID_06 = 0;
    mSeReqID_07 = 0;
    mSeReqID_08 = 0;
    mSeReqID_09 = 0;
    mSeReqID_10 = 0;
    mSeReqID_11 = 0;
    mSeReqID_12 = 0;
    mSeReqID_13 = 0;
    mSeReqID_14 = 0;
    mSeReqID_15 = 0;
    mpReqResource = 0;
}

bool rSoundAttributeSe::FUN_0026b010(u32 num) {
    if (mpAttributeSeData) {
        releaseData();
        mAttributeSeDataNum = 0;
    }
    mpAttributeSeData = new cSoundAttributeSeData[num];
    if (mpAttributeSeData) {
        mAttributeSeDataNum = num;
        return true;
    }
    return false;
}

s32 rSoundAttributeSe::FUN_0026b0d0() {
    return mAttributeSeDataNum;
}

void rSoundAttributeSe::FUN_0026b0d8(cSoundAttributeSeData* value, s32 index) {
    if (value) {
        mpAttributeSeData[index].vf18(value);
    }
}

u32 rSoundAttributeSe::FUN_0026b0fc(s32 index, u32 no) {
    if (isOutOfRange(index)) {
        return 0;
    }
    cSoundAttributeSeData* data = &mpAttributeSeData[index];
    switch (no) {
        case 0:
        default:
            return data->mSeReqID_00;
        case 1:
            return data->mSeReqID_01;
        case 2:
            return data->mSeReqID_02;
        case 3:
            return data->mSeReqID_03;
        case 4:
            return data->mSeReqID_04;
        case 5:
            return data->mSeReqID_05;
        case 6:
            return data->mSeReqID_06;
        case 7:
            return data->mSeReqID_07;
        case 8:
            return data->mSeReqID_08;
        case 9:
            return data->mSeReqID_09;
        case 10:
            return data->mSeReqID_10;
        case 11:
            return data->mSeReqID_11;
        case 12:
            return data->mSeReqID_12;
        case 13:
            return data->mSeReqID_13;
        case 14:
            return data->mSeReqID_14;
        case 15:
            return data->mSeReqID_15;
    }
}

cResource* rSoundAttributeSe::FUN_0026b1f0(s32 index) {
    if (isOutOfRange(index)) {
        return 0;
    }
    return mpAttributeSeData[index].mpReqResource;
}

bool rSoundAttributeSe::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, VERSION, this, 0)) {
        return false;
    }
    return true;
}

bool rSoundAttributeSeXml::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e685c(stream, "rSoundAttributeSe", this, 0, 0)) {
        return false;
    }
    return true;
}
