#include "engine/MtPropertyList.h"
#include "engine/cAIFieldPathTrace.h"
#include "engine/cAINavMultiPathTrace.h"
#include "engine/cAINavPathTrace.h"
#include "engine/cAIPathTrace.h"
#include "engine/cAISvDynamicPathFinding.h"
#include "engine/cAISvNavPathFinding.h"
#include "engine/cAISvPathFinding.h"
#include "engine/cAIWayGraphTrace.h"
#include "engine/cAIWayPathTrace.h"
#include "engine/sAI.h"

cAIPathTrace::TracePoint::~TracePoint() {
}

cAINavMultiPathTrace::MultiTracePoint::~MultiTracePoint() {
}

cAIFieldPathTrace::FieldTracePoint::~FieldTracePoint() {
}

#ifdef NON_MATCHING
// These call the constructor of TracePoint in the original, and have it inlined here: the compiler calls it once
// the file has the many other callers that the original's has.
MT_NEW_INSTANCE(cAIPathTrace::TracePoint)
MT_NEW_INSTANCE(cAINavMultiPathTrace::MultiTracePoint)
MT_NEW_INSTANCE(cAIFieldPathTrace::FieldTracePoint)
#endif

cAIPathTrace::cAIPathTrace() : unk108(false), unk198(false) {
    unkA0.mFunction = static_cast<void (MtObject::*)()>(&cAIPathTrace::vf48);
    unkA0.mpObject = this;
    unk88.mFunction = static_cast<void (MtObject::*)(MtObject*, f32*)>(&cAIPathTrace::vf40);
    unk88.mpObject = this;
    unk94.mFunction = static_cast<bool (MtObject::*)(MtObject*, MtObject*)>(&cAIPathTrace::vf44);
    unk94.mpObject = this;
    unkC8.mFunction = static_cast<bool (MtObject::*)(const MtObject*, const MtObject*, bool*, bool*, const MtObject*)>(
        &cAIPathTrace::vf4C);
    unkC8.mpObject = this;
    unkD4.mFunction = static_cast<void (MtObject::*)(u16*, const Unk0066ee18*, u32)>(&cAIPathTrace::vf50);
    unkD4.mpObject = this;
    unkB8 = static_cast<void (MtObject::*)()>(&cAIPathTrace::vf54);
    unkC0 = this;
    mpStartNode = 0;
    unk120 = 1;
    mpEndNode = 0;
    unk160.mpObject = 0;
    unk16C.mpObject = 0;
    unk160.mFunction = 0;
    unk16C.mFunction = 0;
    unk104 = 0;
    mStartPos = DAT_008edab0;
    mEndPos = DAT_008edab0;
    unk150 = 0.0f;
    unk154 = 0.0f;
    unk158 = 0;
    unk15C = 0;
    unk18D = false;
    unk18F = false;
    unk191 = true;
    unk190 = false;
    unk1B4 = -1;
    unk194 = 0;
    unk1B0 = 0;
    unk1AC = 0;
    mSlope = 60.0f;
    mEnableCurve = false;
    mEnableAxisY = true;
    unk178 = false;
    unk179 = false;
    unk17C = 0.0f;
    unk180 = 0.0f;
    unk184 = 0.0f;
    unk18C = true;
    unk188 = 0;
    unk18A = 0;
    unk1CC = false;
    unk1D4 = FLT_MAX;
    unk1D0 = 0.0f;
    cAISvDynamicPathFinding* service =
        static_cast<cAISvDynamicPathFinding*>(sAI::getInstance()->FUN_00467908(&cAISvDynamicPathFinding::DTI, 0));
    if (service) {
        mDynamicPathEnable = true;
        service->FUN_00319ee8(this);
    } else {
        mDynamicPathEnable = false;
    }
}

cAINavPathTrace::~cAINavPathTrace() {
}

inline cAINavPathTrace::cAINavPathTrace() : mHeight(FLT_MAX) {
    unk1B8 = 70.0f;
    mWeight = 0.125f;
    mNumberOfCurvePoint = 6;
    unk1DC.mpObject = 0;
    unk1E8.mpObject = 0;
    unk1DC.mFunction = 0;
    unk1E8.mFunction = 0;
    mPreStraightExamination = false;
    mEnableWidthRev = false;
    mWidthRev = 0.5f;
}

MT_NEW_INSTANCE(cAINavPathTrace)

cAINavMultiPathTrace::~cAINavMultiPathTrace() {
    unk200[0].FUN_00258634();
    unk200[1].FUN_00258634();
}

inline cAINavMultiPathTrace::cAINavMultiPathTrace() {
    unk1FC = 0;
}

MT_NEW_INSTANCE(cAINavMultiPathTrace)

void cAINavPathTrace::vf18(cAITaskJobPrimList* list) {
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAINavPathTrace::FUN_002466bc), 0));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAINavPathTrace::FUN_00246024), 1));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAINavPathTrace::FUN_00246154), 2));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAINavPathTrace::FUN_0064e8d8), 3));
}

inline bool cAINavPathTrace::searchOn() {
    if (FUN_0066f304(mpStartNode, mpEndNode, unk120, false)) {
        return true;
    }
    unk120 = mpStartNode && mpEndNode ? 0x110 : 0x90;
    return false;
}

void cAINavPathTrace::FUN_00246024() {
    if (unk120 == 1) {
        bool set = false;
        cAISvPathFinding* service = unk158;
        if (!service) {
            service = static_cast<cAISvPathFinding*>(sAI::getInstance()->FUN_00467908(&cAISvNavPathFinding::DTI, 0));
        }
        if (service) {
            const u32 areas = service->unk30 ? service->unk30->unk60 : 0;
            unk60 = areas;
            if (unk60 < 2) {
                FUN_0064e8bc();
                return;
            }
            set = FUN_0066f004(mpStartNode, mpEndNode, service->unk30->getArea(0));
            if (!set) {
                unk120 = mpStartNode && mpEndNode ? 0x110 : 0x90;
            }
        }
        if (!set) {
            FUN_0064e938();
        }
    } else if (unk120 == 2) {
        if (unk18D == true) {
            FUN_0064e938();
        } else {
            FUN_0064e8bc();
        }
        return;
    }
    unk120 = FUN_0066f6bc();
    if (unk120 == 2) {
        unk120 = 4;
        FUN_0064e8bc();
    }
    if (unk120 & 0x10) {
        unk120 = 0x210;
        FUN_0064e938();
    }
}

void cAINavPathTrace::FUN_00246154() {
    if (unk120 == 1 || unk120 == 4) {
        cAISvPathFinding* service = unk158;
        if (!service) {
            service = static_cast<cAISvPathFinding*>(sAI::getInstance()->FUN_00467908(&cAISvNavPathFinding::DTI, 0));
        }
        if (!service) {
            FUN_0064e938();
            return;
        }
        unk58 = service->unk30 ? service->unk30->unk58 : 0;
        if (!searchOn()) {
            FUN_0064e938();
            return;
        }
    } else if (unk120 == 2) {
        if (unk18D != true) {
            FUN_0064e8bc();
        } else {
            FUN_0064e938();
        }
        return;
    }
    unk120 = FUN_0066f6bc();
    if (unk120 == 2) {
        if (unk18D == true) {
            FUN_0064e938();
        } else {
            FUN_0064e8bc();
        }
    }
    if (unk120 & 0x10) {
        if (mpStartNode == mpEndNode) {
            unk120 = 0x50;
        }
        FUN_0064e938();
    }
}

void cAINavPathTrace::FUN_0064e8d8() {
    if (unk120 == 2) {
        if (mEnableWidthRev) {
            FUN_002488d0(mStartPos);
        } else {
            FUN_00247214(mStartPos);
        }
        if (mEnableCurve == true) {
            FUN_001e88d4();
        }
        unk104 = 1;
    }
    FUN_0064e938();
}

void cAINavMultiPathTrace::vf18(cAITaskJobPrimList* list) {
    list->FUN_00273e18(
        new (16) cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAINavMultiPathTrace::FUN_002fe41c), 0));
    list->FUN_00273e18(
        new (16) cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAINavMultiPathTrace::FUN_002fe238), 1));
}

void cAIWayPathTrace::vf18(cAITaskJobPrimList* list) {
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIWayPathTrace::FUN_0024a78c), 0));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIWayPathTrace::FUN_0024a1f8), 1));
}

void cAIWayGraphTrace::vf18(cAITaskJobPrimList* list) {
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIWayGraphTrace::FUN_0025c2cc), 0));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIWayGraphTrace::FUN_0025cb78), 1));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIWayGraphTrace::FUN_0025c574), 2));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIWayGraphTrace::FUN_0025c900), 3));
    list->FUN_00273e18(new (16)
                           cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIWayGraphTrace::FUN_0025b9e4), 4));
}

void cAIFieldPathTrace::vf18(cAITaskJobPrimList* list) {
    list->FUN_00273e18(
        new (16) cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIFieldPathTrace::FUN_00268544), 0));
    list->FUN_00273e18(
        new (16) cAITaskJobPrim(this, static_cast<void (MtObject::*)()>(&cAIFieldPathTrace::FUN_00268074), 1));
}

void cAINavMultiPathTrace::FUN_002fe41c() {
    if (unk120 == 1 || unk120 == 4) {
        cAISvPathManager* manager =
            unk158 ? unk1FC
                   : static_cast<cAISvPathManager*>(sAI::getInstance()->FUN_00467908(&cAISvPathManager::DTI, 0));
        if (!manager) {
            FUN_0064e938();
            return;
        }
        unk58 = manager->unk20;
        if (!searchOn()) {
            FUN_0064e938();
            return;
        }
    } else if (unk120 == 2) {
        if (unk18D != true) {
            FUN_0064e8bc();
        } else {
            FUN_0064e938();
        }
        return;
    }
    unk120 = FUN_0030014c();
    if (unk120 == 2) {
        if (unk18D == true) {
            FUN_0064e938();
        } else {
            FUN_0064e8bc();
        }
    }
    if (unk120 & 0x10) {
        if (mpStartNode == mpEndNode) {
            unk120 = 0x50;
        }
        FUN_0064e938();
    }
}

void cAINavMultiPathTrace::FUN_002fe238() {
    if (unk120 == 2) {
        FUN_002fe6e4(mStartPos);
        unk104 = 1;
    }
    FUN_0064e938();
}

void cAINavMultiPathTrace::vf40(MtObject* node, f32* cost) {
    const Unk002fe26c* place = static_cast<const Unk002fe26c*>(node);
    if (place->isNode()) {
        const cAISvPathFinding::Node* found = place->unk08;
        const cAISvPathManager::Entry* entry = unk1FC->getPart(place->unk04->unk68)->getEntry(found->unk06);
        if (entry) {
            FUN_003007b8(found, entry, &unk200[0]);
            if (unk160.mpObject && unk160.mFunction) {
                (unk160.mpObject->*unk160.mFunction)(&unk200[0], cost);
            }
        }
    }
}

#ifdef NON_MATCHING
// The first kind test loads the two numbers it compares into each other's registers.
bool cAINavMultiPathTrace::vf44(MtObject* node, MtObject* from) {
    const Unk002fe26c* place = static_cast<const Unk002fe26c*>(node);
    const Unk002fe26c* last = static_cast<const Unk002fe26c*>(from);
    if (place->unk08 && last->unk08) {
        if (!place->isNode()) {
            return true;
        }
        const cAISvPathManager* set = unk1FC;
        const cAISvPathFinding::Node* found = place->unk08;
        const cAISvPathFinding::Node* foundLast = last->unk08;
        const cAISvPathManager::PartsInfo* part = set->getPart(place->unk04->unk68);
        const cAISvPathManager::PartsInfo* partLast = set->getPart(last->unk04->unk68);
        const cAISvPathManager::Entry* entry = part->getEntry(found->unk06);
        const cAISvPathManager::Entry* entryLast = partLast->getEntry(foundLast->unk06);
        if (!entry || !entryLast) {
            return false;
        }
        FUN_003007b8(found, entry, &unk200[0]);
        FUN_003007b8(foundLast, entryLast, &unk200[1]);
        if (unk16C.mpObject && unk16C.mFunction) {
            return (unk16C.mpObject->*unk16C.mFunction)(&unk200[0], &unk200[1]);
        }
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// The same instructions as the original's, but where they read the file's table of constants depends on the property
// kinds that cAIPathTrace::vf10, which is not written here, adds to it.
void cAINavPathTrace::vf10(MtPropertyList* list) {
    cAIPathTrace::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Navigation Setting", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPreStraightExamination", &mPreStraightExamination));
    list->FUN_002234b8(MtProperty(this, "mEnableWidthRev", &mEnableWidthRev));
    list->FUN_002234b8(MtProperty(this, "mWidthRev", &mWidthRev));
    list->FUN_002234b8(MtProperty(this, "mHeight", &mHeight));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

MtObject* cAINavPathTrace::vf24(u32 no) {
    if (mEnableCurve == true) {
        if (no >= unk108.mLength) {
            return 0;
        }
        no = static_cast<const TracePoint*>(unk108.mpArray[no])->unk08;
    } else if (no >= unk84 && unk84) {
        no = unk84 - 1;
    }
    if (no < unk84) {
        return FUN_0066fe08(no, true);
    }
    return 0;
}

bool cAINavPathTrace::vf4C(const MtObject* a, const MtObject* b, bool* foundFrom, bool* foundTo, const MtObject* c) {
    const cAISvPathFinding::Node* from = static_cast<const cAISvPathFinding::Node*>(a);
    const cAISvPathFinding::Node* to = static_cast<const cAISvPathFinding::Node*>(b);
    const Range* range = static_cast<const Range*>(c);
    if (range->unk0C <= from->unk06 && range->unk10 > from->unk06) {
        *foundFrom = true;
    }
    if (range->unk0C <= to->unk06 && range->unk10 > to->unk06) {
        *foundTo = true;
    }
    return *foundFrom == true && *foundTo == true;
}

void cAINavPathTrace::vf50(u16* marks, const Unk0066ee18* items, u32 num) {
    for (u32 i = 0; i < num; ++i) {
        const Range* range = static_cast<const Range*>(items[i].unk08->unk08);
        for (u32 j = range->unk0C; j < range->unk10; ++j) {
            marks[j] = 0;
        }
        if (i == 0) {
            const Range* next = range->unk1C;
            if (next) {
                for (u32 j = next->unk0E; j < next->unk10; ++j) {
                    marks[j] = 0;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
// The original puts the arguments in r1 and r2 before it resolves the member function, not after, and loads the two
// numbers that are compared in the other order.
void cAINavPathTrace::vf40(MtObject* node, f32* cost) {
    if (node->getDTI()->mID == cAISvPathFinding::Node::DTI.mID) {
        if (unk160.mpObject && unk160.mFunction) {
            (unk160.mpObject->*unk160.mFunction)(static_cast<cAISvPathFinding::Node*>(node), cost);
        }
    } else {
        // The function of the other kind of node is tested here, as in the original.
        if (unk1DC.mpObject && unk16C.mFunction) {
            (unk1DC.mpObject->*unk1DC.mFunction)(node, cost);
        }
    }
}

bool cAINavPathTrace::vf44(MtObject* node, MtObject* from) {
    if (node->getDTI()->mID == cAISvPathFinding::Node::DTI.mID) {
        if (unk16C.mpObject && unk16C.mFunction) {
            return (unk16C.mpObject->*unk16C.mFunction)(static_cast<cAISvPathFinding::Node*>(node),
                                                        static_cast<cAISvPathFinding::Node*>(from));
        }
    } else if (unk1E8.mpObject && unk1E8.mFunction) {
        return (unk1E8.mpObject->*unk1E8.mFunction)(node, from);
    }
    return true;
}
#endif
