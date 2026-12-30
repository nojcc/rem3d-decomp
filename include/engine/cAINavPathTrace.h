#ifndef ENGINE_C_AI_NAV_PATH_TRACE_H
#define ENGINE_C_AI_NAV_PATH_TRACE_H

#include "engine/MtLineSegment.h"
#include "engine/cAIPathTrace.h"

// A walk along a path over a navigation mesh. Members that are properties have the property names.
class cAINavPathTrace : public cAIPathTrace {
    MT_CLASS(cAINavPathTrace)

    cAINavPathTrace();
    virtual ~cAINavPathTrace();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(cAITaskJobPrimList* list);
    virtual void vf1C();
    virtual MtObject* vf24(u32 no);
    virtual void vf30(u32 from, u32 to, u32 first, MtArray& curve);
    virtual void vf40(MtObject* node, f32* cost);
    virtual bool vf44(MtObject* node, MtObject* from);
    virtual bool vf4C(const MtObject* from, const MtObject* to, bool* foundFrom, bool* foundTo, const MtObject* range);
    virtual void vf50(u16* marks, const Unk0066ee18* items, u32 num);

    // Takes the search further, and notes why it cannot go on. The name is ours.
    bool searchOn();

    // The jobs of the search.
    void FUN_002466bc();
    void FUN_00246024();
    void FUN_00246154();
    void FUN_0064e8d8();
    // Make the walk's points from the path found, starting at a position; the second also keeps off the mesh's edges
    // by the width set. Not written.
    void FUN_00247214(const MtVector3& start);
    void FUN_002488d0(const MtVector3& start);

    // Whether two segments, seen along an axis, fail to cross.
    bool FUN_0024a048(const MtLineSegment& a, const MtLineSegment& b, u32 axis);

    f32 mHeight;
    // The same for any other node. The signatures are stand-ins.
    Call<void (MtObject::*)(MtObject*, f32*)> unk1DC;
    Call<bool (MtObject::*)(MtObject*, MtObject*)> unk1E8;
    bool unk1F4;
    bool mPreStraightExamination;
    bool mEnableWidthRev;
    f32 mWidthRev;
};

#endif
