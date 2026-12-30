#include "engine/rGrass.h"
#include "engine/MtStream.h"
#include "engine/rTexture.h"
#include "engine/sResource.h"

#include <string.h>

rGrass::MyDTI rGrass::DTI("rGrass", dtiOf<cResource>(), sizeof(rGrass));
rGrass::cCluster::MyDTI rGrass::cCluster::DTI("rGrass::cCluster", dtiOf<MtObject>(), sizeof(rGrass::cCluster));
rGrass::cChainGrass::MyDTI rGrass::cChainGrass::DTI("rGrass::cChainGrass", dtiOf<MtObject>(),
                                                    sizeof(rGrass::cChainGrass));
rGrass::cSetting::MyDTI rGrass::cSetting::DTI("rGrass::cSetting", dtiOf<MtObject>(), sizeof(rGrass::cSetting));

MT_NEW_INSTANCE(rGrass)
MT_NEW_INSTANCE(rGrass::cCluster)
MT_NEW_INSTANCE(rGrass::cChainGrass)
MT_NEW_INSTANCE(rGrass::cSetting)

rGrass::cChainGrass::cChainGrass() {
    mDirection = MtVector3(0.32f, 0.95f, 0.08f);
    mPower = 24.0f;
    mTheta = 0.1f;
}

rGrass::cChainGrass::~cChainGrass() {
}

void rGrass::cChainGrass::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDirection", &mDirection));
    list->FUN_002234b8(MtProperty(this, "mPower", &mPower));
    list->FUN_002234b8(MtProperty(this, "mTheta", &mTheta));
}

void rGrass::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "mSettingList", mSettingList[0], MtProperty::ATTR_ARRAY | MtProperty::ATTR_READ_ONLY, 8));
    list->FUN_002234b8(MtProperty(this, "mClusters", mClusters, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mUseComp", &mUseComp, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMaxLength", &mMaxLength, MtProperty::ATTR_READ_ONLY));
}

// 0061550c. About 60 words differ: the original reads unkB4 and unkB8 with one instruction for the second product,
// makes the box of a leaf in another order and stores the last argument of the tree later.
#ifdef NON_MATCHING
bool rGrass::vf2C(MtStream& stream) {
    bool result = false;
    Header header;
    stream.vf34(&header, sizeof(header));
    if (header.mMagic == mHeader.mMagic && header.mVersion == mHeader.mVersion) {
        result = true;
        stream.vf34(&mUseComp, sizeof(mUseComp));
        stream.vf34(&unkBC, sizeof(unkBC));
        stream.vf34(&unkB4, sizeof(unkB4));
        stream.vf34(&unkB8, sizeof(unkB8));
        stream.vf34(&mMaxLength, sizeof(mMaxLength));
        mpVertexBuffer = new (16) nDraw::VertexBuffer(unkB4 * unkB8, 0, 1);
        stream.vf34(mpVertexBuffer->FUN_005f9690(3), unkB4 * unkB8);
        mpVertexBuffer->FUN_005f96fc(-1);
        u32 count = mClusters.mLength;
        stream.vf34(&count, sizeof(count));
        for (u32 i = 0; i < count; ++i) {
            cCluster* cluster = new cCluster;
            if (cluster->vf18(stream)) {
                mClusters.push(cluster);
                MtAABB box;
                box.min = MtVector3(cluster->mDequantizationCoordOffset);
                box.max = MtVector3(cluster->mDequantizationCoordOffset + cluster->mDequantizationCoordScale);
                box.min.x -= mMaxLength;
                box.min.z -= mMaxLength;
                box.max += MtVector3(mMaxLength, mMaxLength, mMaxLength);
                unk68.mLeaves.push(new Unk008587fc(box, cluster));
            } else {
                delete cluster;
            }
        }
        unk68.build();
        u32 settingCount = 0;
        stream.vf34(&settingCount, sizeof(settingCount));
        for (u32 i = 0; i < settingCount; ++i) {
            result &= mSettingList[i].vf18(stream);
        }
    }
    return result;
}
#endif

void rGrass::vf3C() {
    unk88.deleteAll();
    mClusters.deleteAll();
    unk68.clear();
    if (mpVertexBuffer) {
        mpVertexBuffer->FUN_006024dc();
        mpVertexBuffer = 0;
    }
}

void rGrass::cCluster::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mVertexCount", &mVertexCount, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mIndexCount", &mIndexCount, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mVertexBase", &mVertexBase, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "mDequantizationCoordScale", &mDequantizationCoordScale, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "mDequantizationCoordOffset", &mDequantizationCoordOffset, MtProperty::ATTR_READ_ONLY));
}

bool rGrass::cCluster::vf18(MtStream& stream) {
    stream.vf34(&mVertexBase, sizeof(mVertexBase));
    stream.vf34(&mVertexCount, sizeof(mVertexCount));
    stream.vf34(&mIndexCount, sizeof(mIndexCount));
    stream.vf34(&mDequantizationCoordScale, sizeof(mDequantizationCoordScale));
    stream.vf34(&mDequantizationCoordOffset, sizeof(mDequantizationCoordOffset));
    return true;
}

rGrass::cCluster::cCluster() {
    mVertexBase = 0;
    mIndexCount = 0;
    mVertexCount = 0;
    unk38 = false;
    for (u32 i = 0; i < 2; ++i) {
        for (u32 j = 0; j < 4; ++j) {
            unk40[i][j] = DAT_008eda10;
        }
    }
}

void rGrass::cSetting::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Material", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpAlbedoMap", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cSetting::getAlbedoMap),
                                  static_cast<MtProperty::SetResource>(&cSetting::setAlbedoMap)));
    list->FUN_002234b8(MtProperty(this, "mpMaskMap", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cSetting::getMaskMap),
                                  static_cast<MtProperty::SetResource>(&cSetting::setMaskMap)));
    list->FUN_002234b8(MtProperty(this, "mpNormalMap", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cSetting::getNormalMap),
                                  static_cast<MtProperty::SetResource>(&cSetting::setNormalMap)));
    list->FUN_002234b8(MtProperty(this, "mColorOne", &mColorOne));
    list->FUN_002234b8(MtProperty(this, "mColorTwo", &mColorTwo));
    list->FUN_002234b8(MtProperty(this, "mSpecularPower", &mSpecularPower));
    list->FUN_002234b8(MtProperty(this, "mTranslucent", &mTranslucent));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Geometry", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mBegin", &mBegin, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mWidth", &mWidth, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mRatio", &mRatio));
    list->FUN_002234b8(MtProperty(this, "mWeightCurve", &mWeightCurve));
    list->FUN_002234b8(MtProperty(this, "mScale", MtProperty::TYPE_F32, &cSetting::getScale, &cSetting::setScale));
    list->FUN_002234b8(MtProperty(this, "mAspect", MtProperty::TYPE_F32, &cSetting::getAspect, &cSetting::setAspect));
    list->FUN_002234b8(MtProperty(this, "mChainGrassParams[0]", mChainGrassParams[0]));
    list->FUN_002234b8(MtProperty(this, "mChainGrassParams[1]", mChainGrassParams[1]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Action", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mAmplification", &unk4D0.x));
    list->FUN_002234b8(MtProperty(this, "mFrequency", &unk4D0.y));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

// Makes a map of a setting hold a texture: the one with the path of the resource given if bit 3 of that one's mAttr is
// set, otherwise that one itself. The name is ours.
static inline void setMap(rTexture*& map, cResource* texture) {
    releaseResource(map);
    if (texture && (texture->mAttr & 8)) {
        map = static_cast<rTexture*>(sResource::getInstance()->vf30(rTexture::DTI, texture->FUN_0071f9dc(), 1));
    } else {
        map = static_cast<rTexture*>(texture);
        if (map) {
            map->FUN_00697924();
        }
    }
}

void rGrass::cSetting::setAlbedoMap(cResource* texture) {
    setMap(mpAlbedoMap, texture);
}

void rGrass::cSetting::setMaskMap(cResource* texture) {
    setMap(mpMaskMap, texture);
}

void rGrass::cSetting::setNormalMap(cResource* texture) {
    setMap(mpNormalMap, texture);
}

bool rGrass::cSetting::vf18(MtStream& stream) {
    stream.vf34(&unk454, sizeof(unk454));
    stream.vf34(&unk458, sizeof(unk458));
    stream.vf34(&mRatio, sizeof(mRatio));
    stream.vf34(unk8, sizeof(unk8));
    stream.vf34(unk108, sizeof(unk108));
    stream.vf34(unk208, sizeof(unk208));
    stream.vf34(&mScale, sizeof(mScale));
    stream.vf34(&mAspect, sizeof(mAspect));
    stream.vf34(&mBegin, sizeof(mBegin));
    stream.vf34(&mWidth, sizeof(mWidth));
    stream.vf34(&unk4D0, sizeof(unk4D0));
    stream.vf34(&unk4E0, sizeof(unk4E0));
    stream.vf34(&unk4F0, sizeof(unk4F0));
    stream.vf34(&mSpecularPower, sizeof(mSpecularPower));
    u32 length;
    char path[264];
    stream.vf34(&length, sizeof(length));
    if (length) {
        stream.vf34(path, length);
        rTexture* texture = static_cast<rTexture*>(sResource::getInstance()->vf30(rTexture::DTI, path, 1));
        setAlbedoMap(texture);
        if (texture) {
            texture->FUN_00697960();
        }
    }
    stream.vf34(&length, sizeof(length));
    if (length) {
        stream.vf34(path, length);
        rTexture* texture = static_cast<rTexture*>(sResource::getInstance()->vf30(rTexture::DTI, path, 1));
        setMaskMap(texture);
        if (texture) {
            texture->FUN_00697960();
        }
    }
    stream.vf34(&length, sizeof(length));
    if (length) {
        stream.vf34(path, length);
        rTexture* texture = static_cast<rTexture*>(sResource::getInstance()->vf30(rTexture::DTI, path, 1));
        setNormalMap(texture);
        if (texture) {
            texture->FUN_00697960();
        }
    }
    return true;
}

void rGrass::cSetting::setScale(f32 scale) {
    mScale = scale;
    FUN_00616d58();
}

f32 rGrass::cSetting::getScale() {
    return mScale;
}

f32 rGrass::cSetting::getAspect() {
    return mAspect;
}

void rGrass::cSetting::setAspect(f32 aspect) {
    mAspect = aspect;
    FUN_00616d58();
}

// 00617930. About 150 words differ: the original loads and stores the constants in another order and in other
// registers, and fills the table on the stack to match.
#ifdef NON_MATCHING
rGrass::cSetting::cSetting() : mpAlbedoMap(0), mpMaskMap(0), mpNormalMap(0) {
    mSpecularPower = 5.0f;
    mTranslucent = 1.0f;
    mRatio = 0.0f;
    mScale = 100.0f;
    mAspect = 1.0f;
    mColorOne = DAT_008b6490;
    mColorTwo = DAT_008b6490;
    unk4D0 = MtVector4(100.0f, 1.0f, 0.0f, 0.0f);
    unk454 = 0.0f;
    unk458 = 1.0f;
    unk4E0 = DAT_008eda10;
    unk4F0 = DAT_008eda00;
    mWeightCurve = DAT_008e5740;
    unk408 = unk8;
    unk40C = unk108;
    unk410 = unk208;
    const MtVector4 coords[16] = {
        MtVector4(1.0f, 1.0f, 0.0f, 0.0f),     MtVector4(0.0f, 1.0f, 0.0f, 0.0f),
        MtVector4(1.0f, 0.66667f, 0.0f, 0.0f), MtVector4(0.0f, 0.66667f, 0.0f, 0.0f),
        MtVector4(1.0f, 0.33333f, 0.0f, 0.0f), MtVector4(0.0f, 0.33333f, 0.0f, 0.0f),
        MtVector4(1.0f, 0.0f, 0.0f, 0.0f),     MtVector4(0.0f, 0.0f, 0.0f, 0.0f),
        MtVector4(1.0f, 1.0f, 0.0f, 0.0f),     MtVector4(0.0f, 1.0f, 0.0f, 0.0f),
        MtVector4(1.0f, 0.66667f, 0.0f, 0.0f), MtVector4(0.0f, 0.66667f, 0.0f, 0.0f),
        MtVector4(1.0f, 0.33333f, 0.0f, 0.0f), MtVector4(0.0f, 0.33333f, 0.0f, 0.0f),
        MtVector4(1.0f, 0.0f, 0.0f, 0.0f),     MtVector4(0.0f, 0.0f, 0.0f, 0.0f),
    };
    memcpy(unk308, coords, sizeof(coords));
}
#endif

rGrass::cSetting::~cSetting() {
    releaseResource(mpAlbedoMap);
    releaseResource(mpMaskMap);
    releaseResource(mpNormalMap);
}

rGrass::~rGrass() {
    vf3C();
}

// 00617d6c. 10 words differ: the original loads the 1 of mUseComp into a register before the settings are made and
// stores it later; ours loads it where it stores it.
#ifdef NON_MATCHING
rGrass::rGrass() : unk88(false), mClusters(false) {
    mAttr = 18;
    mHeader.mMagic = 0x535247; // "GRS"
    mHeader.mVersion = 3400;
    unkB8 = 12;
    mpVertexBuffer = 0;
    unkB4 = 0;
    mUseComp = true;
    vf3C();
    unkBC = 0;
    mSettingList[0].mRatio = 1.0f;
    mMaxLength = 100.0f;
}
#endif
