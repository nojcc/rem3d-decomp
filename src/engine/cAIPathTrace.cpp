#include "engine/MtIntersect.h"
#include "engine/MtPropertyList.h"
#include "engine/MtRayY.h"
#include "engine/MtTriangle.h"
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

MtObject* cAIPathTrace::MyDTI::newInstance() const {
    return 0;
}

MtObject* cAIPathTrace::vf24(u32 no) {
    return 0;
}

void cAIPathTrace::vf30(u32 from, u32 to, u32 first, MtArray& curve) {
}

f32 cAIPathTrace::vf48(MtObject* from, MtObject* to) {
    if (!from || !to) {
        return 0.0f;
    }
    f32 distance = 0.0f;
    if (from->getDTI()->mID == cAISvPathFinding::Node::DTI.mID ||
        from->getDTI()->mpParent->mID == cAISvPathFinding::Node::DTI.mID) {
        distance = (static_cast<cAISvPathFinding::Node*>(from)->unk10 - static_cast<cAISvPathFinding::Node*>(to)->unk10)
                       .length() *
                   0.01f;
    }
    return distance;
}

bool cAIPathTrace::vf4C(const MtObject* from, const MtObject* to, bool* foundFrom, bool* foundTo,
                        const MtObject* range) {
    return true;
}

void cAIPathTrace::vf50(u16* marks, const Unk0066ee18* items, u32 num) {
}

#ifdef NON_MATCHING
// The original loads the two identifiers of the comparison into each other's registers.
bool cAIPathTrace::vf54(MtObject* data, u32 no) {
    if (unk179 && data->getDTI()->mID == cAISvPathFinding::Node::DTI.mID) {
        cAISvPathFinding::Node* node = static_cast<cAISvPathFinding::Node*>(data);
        f32 width = node->unk0C[no].unk14;
        f32 height = node->unk0C[no].unk18;
        if (width >= 0.001f && height >= 0.001f) {
            width += 0.001f;
            height += 0.001f;
            if (unk17C < width && unk180 < height) {
                return true;
            }
            return false;
        }
    }
    return true;
}
#endif

cAIPathTrace::cAIPathTrace() : unk108(false), unk198(false) {
    unkA0.mFunction = static_cast<f32 (MtObject::*)(MtObject*, MtObject*)>(&cAIPathTrace::vf48);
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
    unkB8 = static_cast<bool (MtObject::*)(MtObject*, u32)>(&cAIPathTrace::vf54);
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

#ifdef NON_MATCHING
// The address of the zero vector is kept in a register over the loops, where the original loads it at each use: the
// first walk point then does not get a register, and the corners are read by predicated loads and not by branches.
void cAINavPathTrace::vf30(u32 from, u32 to, u32 first, MtArray& curve) {
    const cAISvNavPathFinding* service = static_cast<const cAISvNavPathFinding*>(unk158);
    if (!service) {
        service =
            static_cast<const cAISvNavPathFinding*>(sAI::getInstance()->FUN_00467908(&cAISvNavPathFinding::DTI, 0));
    }
    if (!service) {
        return;
    }
    const TracePoint* start = static_cast<const TracePoint*>(unk108.mpArray[from]);
    const TracePoint* end = static_cast<const TracePoint*>(unk108.mpArray[to]);
    const u32 last = first + mNumberOfCurvePoint;
    for (u32 i = first; i < last; i++) {
        TracePoint* point = static_cast<TracePoint*>(curve.mpArray[i]);
        const MtVector3 pos = point->unk10;
        u32 no = start->unk08;
        const u32 stop = end->unk08;
        for (; no <= stop; no++) {
            const cAISvPathFinding::Node* node = static_cast<const cAISvPathFinding::Node*>(FUN_0066fe08(no, true));
            const cAISvNavPathFinding::Polygon* polygon = service->getPolygon(node->unk06);
            const u16* corners = polygon->unk08;
            const MtTriangle triangle(service->getVertex(corners[0]), service->getVertex(corners[1]),
                                      service->getVertex(corners[2]));
            const MtPlane& plane = triangle.getPlane();
            MtRayHit hit;
            Unk001a0bcc::FUN_001b4e14(plane, pos, &hit);
            if (MtTriangle::FUN_001bfdc0(triangle, hit.pos, true, 0.001f)) {
                point->unk08 = no;
                break;
            }
        }
    }
}
#endif

bool cAINavPathTrace::FUN_0024a048(const MtLineSegment& a, const MtLineSegment& b, u32 axis) {
    MtVector3 along, fromStart, fromEnd, other, toStart, toEnd;
    along = a.p1 - a.p0;
    fromStart = a.p1 - b.p0;
    fromEnd = a.p1 - b.p1;
    other = b.p1 - b.p0;
    toStart = b.p1 - a.p0;
    toEnd = b.p1 - a.p1;
    f32 sideStart, sideEnd, otherStart, otherEnd;
    if (axis == 0) {
        sideStart = along.y * fromStart.z - along.z * fromStart.y;
        sideEnd = along.y * fromEnd.z - along.z * fromEnd.y;
        otherStart = other.y * toStart.z - other.z * toStart.y;
        otherEnd = other.y * toEnd.z - other.z * toEnd.y;
    } else if (axis == 1) {
        sideStart = along.x * fromStart.z - along.z * fromStart.x;
        sideEnd = along.x * fromEnd.z - along.z * fromEnd.x;
        otherStart = other.x * toStart.z - other.z * toStart.x;
        otherEnd = other.x * toEnd.z - other.z * toEnd.x;
    } else {
        sideStart = along.x * fromStart.y - along.y * fromStart.x;
        sideEnd = along.x * fromEnd.y - along.y * fromEnd.x;
        otherStart = other.x * toStart.y - other.y * toStart.x;
        otherEnd = other.x * toEnd.y - other.y * toEnd.x;
    }
    return !(sideStart * sideEnd <= 0.0f && otherStart * otherEnd <= 0.0f);
}

void cAINavMultiPathTrace::FUN_003007b8(const cAISvPathFinding::Node* node, const cAISvPathManager::Entry* entry,
                                        cAISvPathFinding::Node* out) {
    out->unk06 = node->unk06;
    out->unk10 = node->unk10;
    out->reshapeFirst(node);
    out->reshapeLinks(node);
    out->unk04 = node->unk04;
    for (u32 i = 0; i < node->unk04; i++) {
        out->unk08[i] = entry->unk04[i];
    }
    out->unk05 = node->unk05;
    for (u32 i = 0; i < node->unk05; i++) {
        out->unk0C[i].unk04 = node->unk0C[i].unk04;
        out->unk0C[i].unk08 = node->unk0C[i].unk08;
        out->unk0C[i].unk00 = node->unk0C[i].unk00;
        out->unk0C[i].unk10 = entry->unk0C[i].unk02;
        for (u32 j = 0; j < out->unk0C[i].unk10; j++) {
            out->unk0C[i].unk0C[j] = entry->unk0C[i].unk04[j];
        }
    }
}

#ifdef NON_MATCHING
// 3 words short. The registers differ: the original keeps the record taken from the open list where this keeps the
// state 2. It also loads the offset of a place in the open list before the loop over the links, not inside it, and
// reads the next link in each arm of the loop, not only at its end.
u32 cAINavMultiPathTrace::FUN_0030014c() {
    if (unkF4.unk0C == 0) {
        unkF4.clear();
        if (unkE4) {
            DTI.FUN_008048e0()->memFree(unkE4);
            unkE4 = 0;
        }
        if (unkE8) {
            DTI.FUN_008048e0()->memFree(unkE8);
        }
        unk04 = 0x10;
        unkE8 = 0;
        return 0x10;
    }
    unk104 = unkF4.unk0C - 1;
    Unk0066fd64::Record* record = unkF4.unk04[unk104];
    if (record->unk08 == unkE0) {
        if (unk80) {
            delete[] unk80;
        }
        unk84 = 0;
        for (Unk0066fd64::Record* step = record; step; step = step->unk00) {
            unk84++;
        }
        unk80 = new Unk0066ee18[unk84];
        Unk0066fd64::Record* step = record;
        for (u32 i = 0; i < unk84; i++) {
            unk80[i].unk08 = step->unk08;
            unk80[i].unk0C = step->unk04;
            step = step->unk00;
        }
        unk154 = record->unk0C;
        return endSearch(DTI, 2);
    }
    if (record->unk10 > mSecurityCost) {
        return endSearch(DTI, 0x30);
    }
    unkF4.unk0C--;
    unkE8[record->unk08->unk04->unk66 + record->unk08->mID] = 2;
    cAIGraph::Node::Link* link = record->unk08->unk0C;
    for (u32 i = 0; i < record->unk08->mNumberOfLink; i++, link = link->unk08) {
        cAIGraph::Node* next = link->unk00;
        f32 estimate = 0.0f;
        u32 no = next->unk04->unk66 + next->mID;
        u16 mark = unkE8[no];
        if ((mark & 2) || !link->unk10) {
            continue;
        }
        if (unk94.mpObject && unk94.mFunction && !(unk94.mpObject->*unk94.mFunction)(next, record->unk08)) {
            continue;
        }
        if (unkC0 && unkB8 && !(unkC0->*unkB8)(record->unk08->unk08, i)) {
            continue;
        }
        if (unkA0.mpObject) {
            estimate = (unkA0.mpObject->*unkA0.mFunction)(unkE0->unk08, next->unk08);
        }
        f32 cost = link->unk04 + record->unk0C;
        if (unk88.mFunction && unk88.mpObject) {
            (unk88.mpObject->*unk88.mFunction)(next, &cost);
        }
        if (mark & 1) {
            Unk0066fd64::Record& found = unkE4[no];
            if (found.unk0C + found.unk10 > cost + estimate) {
                found.unk00 = record;
                found.unk0C = cost;
                found.unk10 = estimate;
                found.unk14 = static_cast<u32>((cost + estimate) * 100.0f);
            }
        } else {
            Unk0066fd64::Record& found = unkE4[no];
            found.unk00 = record;
            found.unk04 = &link->unk0C;
            found.unk08 = next;
            found.unk0C = cost;
            found.unk10 = estimate;
            found.unk14 = static_cast<u32>((cost + estimate) * 100.0f);
            unkE8[no] = 1;
            unkF4.insert(&found);
        }
    }
    unk04 = 8;
    return 8;
}
#endif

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
