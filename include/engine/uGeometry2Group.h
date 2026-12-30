#ifndef ENGINE_U_GEOMETRY2_GROUP_H
#define ENGINE_U_GEOMETRY2_GROUP_H

#include "engine/MtArrayCustom.h"
#include "engine/MtDtiSelecter.h"
#include "engine/cOwnerSystem.h"
#include "engine/rGeometry2Group.h"
#include "engine/uGeometry2.h"
#include "engine/uGeometry2Base.h"

// A unit with a uGeometry2 for each resource of an rGeometry2Group. Where a property's label lacks the m, the member's
// name adds it; the names that no property gives are ours.
class uGeometry2Group : public uGeometry2Base {
    MT_CLASS(uGeometry2Group)

    // Two words kept for each unit while the work is shared among threads.
    typedef u32 JobParam[2];

    // Frees the block and forgets it; the name is ours.
    static void releaseJobParam(JobParam*& param) {
        JobParam* p = param;
        if (p) {
            DTI.FUN_008048e0()->memFree(p);
            param = 0;
        }
    }

    uGeometry2Group();
    virtual ~uGeometry2Group();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18() {
        cUnit::vf18();
    }
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual const char* getName();
    virtual void vf40(); // runs after the resource changes

    bool FUN_002541e0(rGeometry2Group* resource); // takes the resource
    void FUN_002548fc(u32 index);                 // updates one unit
    void FUN_00254188(MtObject* owner);           // registers the owner for itself and its units
    uGeometry2* FUN_00254928(u32 index);          // the unit at index, or null past the end
    void FUN_002549dc();                          // makes the units those of the resource

    // The functions of the properties.
    cResource* FUN_00254940();
    void FUN_002541dc(cResource* resource);
    void FUN_00254948(); // "描画ON"
    void FUN_00254990(); // "描画OFF"

    nCollisionUtil::cOwnerSystem mOwnerSystem;
    MtCollisionUtil::MtArrayCustom mGeometryGroupArray;
    rGeometry2Group* mpResource;
    MtCollisionUtil::MtDtiSelecter mJobDtiSelecter;
    JobParam* mpJobParam;
    bool mFlgMultithread; // registered as "マルチスレッドON/OFF"
    u32 mMinGroupNum;     // registered as "最小グループ数"
};

#endif
