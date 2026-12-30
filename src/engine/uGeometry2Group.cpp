#include "engine/uGeometry2Group.h"
#include "engine/MtPropertyList.h"

uGeometry2Group::MyDTI uGeometry2Group::DTI("uGeometry2Group", dtiOf<uGeometry2Base>(), sizeof(uGeometry2Group));

void uGeometry2Group::FUN_002541dc(cResource* resource) {
    FUN_002541e0(static_cast<rGeometry2Group*>(resource));
}

bool uGeometry2Group::FUN_002541e0(rGeometry2Group* resource) {
    releaseResource(mpResource);
    mpResource = resource;
    vf40();
    if (!mpResource) {
        mGeometryGroupArray.deleteAll();
    } else {
        releaseJobParam(mpJobParam);
        u32 size = mGeometryGroupArray.mLength * sizeof(JobParam);
        mpJobParam = static_cast<JobParam*>(DTI.FUN_008048e0()->memAlloc(size, 16));
        mpResource->FUN_00697924();
    }
    return true;
}

void uGeometry2Group::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "OwnerInfo", mOwnerSystem, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(
        this, "Resource", "resource", reinterpret_cast<MtProperty::GetResource>(&uGeometry2Group::FUN_00254940),
        static_cast<MtProperty::SetResource>(&uGeometry2Group::FUN_002541dc), MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "\x95`\x89\xe6ON", // 描画ON
                                  static_cast<MtProperty::Func>(&uGeometry2Group::FUN_00254948),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "\x95`\x89\xe6OFF", // 描画OFF
                                  static_cast<MtProperty::Func>(&uGeometry2Group::FUN_00254990),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "\x83\x8a\x83\x8d\x81[\x83h", // リロード
                                  static_cast<MtProperty::Func>(&uGeometry2Group::FUN_002549dc),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83}\x83\x8b\x83`\x83X\x83\x8c\x83"
                                  "b\x83h\x83O\x83\x8b\x81[\x83v", // マルチスレッドグループ
                                  MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83}\x83\x8b\x83`\x83X\x83\x8c\x83"
                                  "b\x83hON/OFF", // マルチスレッドON/OFF
                                  &mFlgMultithread));
    list->FUN_002234b8(MtProperty(this, "\x8d\xc5\x8f\xac\x83O\x83\x8b\x81[\x83v\x90\x94", // 最小グループ数
                                  &mMinGroupNum));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "GeometryGroup[List]", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "GeometryGroup", mGeometryGroupArray, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Serialize Property", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mGeometryGroupArray", mGeometryGroupArray));
    list->FUN_002234b8(MtProperty(this, "mOwnerSystem", mOwnerSystem));
    list->FUN_002234b8(MtProperty(this, "Resource", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uGeometry2Group::FUN_00254940),
                                  static_cast<MtProperty::SetResource>(&uGeometry2Group::FUN_002541dc)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

uGeometry2* uGeometry2Group::FUN_00254928(u32 index) {
    if (index >= mGeometryGroupArray.mLength) {
        return 0;
    }
    return static_cast<uGeometry2*>(mGeometryGroupArray.mpArray[index]);
}

void uGeometry2Group::FUN_002548fc(u32 index) {
    uGeometry2* unit = FUN_00254928(index);
    if (unit) {
        unit->vf20();
    }
}

void uGeometry2Group::FUN_00254188(MtObject* owner) {
    mOwnerSystem.FUN_0022f68c(owner);
    u32 num = mGeometryGroupArray.mLength;
    for (u32 i = 0; i < num; i++) {
        uGeometry2* unit = FUN_00254928(i);
        if (unit) {
            unit->FUN_00145034(owner);
        }
    }
}

cResource* uGeometry2Group::FUN_00254940() {
    return mpResource;
}

void uGeometry2Group::FUN_00254948() {
    u32 num = mGeometryGroupArray.mLength;
    for (u32 i = 0; i < num; i++) {
        uGeometry2* unit = FUN_00254928(i);
        if (unit) {
            unit->FUN_0013140c(true);
        }
    }
}

void uGeometry2Group::FUN_00254990() {
    u32 num = mGeometryGroupArray.mLength;
    for (u32 i = 0; i < num; i++) {
        uGeometry2* unit = FUN_00254928(i);
        if (unit) {
            unit->FUN_0013140c(false);
        }
    }
}

void uGeometry2Group::vf40() {
    FUN_002549dc();
}

#ifdef NON_MATCHING
// 002549dc. The loops that grow and shrink the array are not laid out as in the original.
void uGeometry2Group::FUN_002549dc() {
    if (!mpResource) {
        return;
    }
    u32 oldNum = mGeometryGroupArray.mLength;
    u32 num = mpResource->mGeometryResourceArray.mLength;
    if (num == 0) {
        if (mGeometryGroupArray.mAutoDelete) {
            u32 length = mGeometryGroupArray.mLength;
            for (u32 i = 0; i < length; i++) {
                u32 no = length - i - 1;
                if (mGeometryGroupArray.mpArray[no]) {
                    delete mGeometryGroupArray.mpArray[no];
                    mGeometryGroupArray.mpArray[no] = 0;
                }
            }
        }
        mGeometryGroupArray.resize(0);
        return;
    }
    if (oldNum != num) {
        if (mGeometryGroupArray.mAutoDelete && num < mGeometryGroupArray.mLength) {
            u32 length = mGeometryGroupArray.mLength;
            for (u32 i = 0; i < length - num; i++) {
                u32 no = length - i - 1;
                if (mGeometryGroupArray.mpArray[no]) {
                    delete mGeometryGroupArray.mpArray[no];
                    mGeometryGroupArray.mpArray[no] = 0;
                }
            }
        } else if (num > mGeometryGroupArray.mLength && mGeometryGroupArray.unk18 && mGeometryGroupArray.unk14 &&
                   mGeometryGroupArray.unk14->unk04) {
            u32 more = num - mGeometryGroupArray.mLength;
            for (u32 i = 0; i < more; i++) {
                mGeometryGroupArray.push(mGeometryGroupArray.unk14->unk04->newInstance());
            }
        }
        mGeometryGroupArray.resize(num);
        if (oldNum < num) {
            u32 more = num - oldNum;
            for (u32 i = 0; i < more; i++) {
                uGeometry2* unit = FUN_00254928(oldNum + i);
                if (unit) {
                    unit->mpGeometryGroupUnit = this;
                    unit->FUN_00145034(mOwnerSystem.getOwner());
                }
            }
        }
    }
    for (u32 i = 0; i < num; i++) {
        uGeometry2* unit = FUN_00254928(i);
        rGeometry2* resource = mpResource->FUN_006c88b4(i);
        if (unit && resource) {
            unit->FUN_001883b8(resource);
        }
    }
}
#endif

void uGeometry2Group::vf2C(cDraw* context) {
    u32 num = mGeometryGroupArray.mLength;
    for (u32 i = 0; i < num; i++) {
        uGeometry2* unit = FUN_00254928(i);
        if (unit) {
            unit->vf2C(context);
        }
    }
}

#ifdef NON_MATCHING
// 00254e68. The original hands each unit to a job through a pointer to FUN_002548fc and then has an empty loop; how
// the job system's calls were written is not known.
void uGeometry2Group::vf20() {
    if (!mOwnerSystem.FUN_006c5124()) {
        vf3C();
        return;
    }
    u32 num = mGeometryGroupArray.mLength;
    if (mFlgMultithread && mMinGroupNum < num) {
        void (uGeometry2Group::*job)(u32) = &uGeometry2Group::FUN_002548fc;
        for (u32 i = 0; i < num; i++) {
            (this->*job)(i);
            mpJobParam[i][0] = 0;
            mpJobParam[i][1] = 0;
        }
    } else {
        for (u32 i = 0; i < num; i++) {
            uGeometry2* unit = FUN_00254928(i);
            if (unit) {
                unit->vf20();
            }
        }
    }
}
#endif

void uGeometry2Group::vf28() {
    u32 num = mGeometryGroupArray.mLength;
    for (u32 i = 0; i < num; i++) {
        uGeometry2* unit = FUN_00254928(i);
        if (unit) {
            unit->vf28();
        }
    }
}

const char* uGeometry2Group::getName() {
    return DTI.mName;
}

void uGeometry2Group::vf24() {
    u32 num = mGeometryGroupArray.mLength;
    for (u32 i = 0; i < num; i++) {
        uGeometry2* unit = FUN_00254928(i);
        if (unit) {
            unit->vf24();
        }
    }
}

uGeometry2Group::~uGeometry2Group() {
    releaseResource(mpResource);
    mGeometryGroupArray.deleteAll();
    releaseJobParam(mpJobParam);
}

// The factory calls the constructor (00255010), which is only declared: a body in this file would be put in place here.
MT_NEW_INSTANCE(uGeometry2Group)
