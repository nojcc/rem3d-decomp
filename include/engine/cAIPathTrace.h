#ifndef ENGINE_C_AI_PATH_TRACE_H
#define ENGINE_C_AI_PATH_TRACE_H

#include "engine/MtArray.h"
#include "engine/MtVector.h"
#include "engine/cAIAStar.h"
#include "engine/cAISvPathFinding.h"

// A path search and the walk along the path found. Members that are properties have the property names.
class cAIPathTrace : public cAIAStar {
    MT_CLASS(cAIPathTrace)

    // A point of the walk.
    class TracePoint : public MtObject {
        MT_CLASS(TracePoint)

        TracePoint() {
            unk10 = DAT_008edab0;
            unk08 = 0;
            unk04 = 0;
        }
        virtual ~TracePoint();

        u32 unk04;
        u32 unk08;       // probably the place in the path found
        MtVector3 unk10; // probably where it is
    };

    // A run of numbers that a node's data holds. The name and what the run counts are not known.
    class Range : public MtObject {
      public:
        u32 unk04;
        u32 unk08;
        u16 unk0C; // where it starts
        u16 unk0E; // probably where a second one starts
        u16 unk10; // where it ends
        u16 unk12;
        char unk14[8];
        Range* unk1C;
    };

    cAIPathTrace();
    virtual ~cAIPathTrace();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C();
    virtual void vf20();
    virtual MtObject* vf24(u32 no);
    virtual void vf28();
    virtual void vf2C();
    // Gives some of the curve's points, from the first one named, the node under them; the node is looked for between
    // two points of the walk.
    virtual void vf30(u32 from, u32 to, u32 first, MtArray& curve);
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40(MtObject* node, f32* cost);
    virtual bool vf44(MtObject* node, MtObject* from);
    virtual f32 vf48(MtObject* from, MtObject* to);
    virtual bool vf4C(const MtObject* from, const MtObject* to, bool* foundFrom, bool* foundTo, const MtObject* range);
    virtual void vf50(u16* marks, const Unk0066ee18* items, u32 num);
    virtual bool vf54(MtObject* data, u32 no);

    void FUN_001e88d4(); // makes the curve through the walk's points; not written

    u32 unk104;
    MtArray unk108; // the points of the walk
    u32 unk11C;
    u32 unk120; // the state of the search
    cAIGraph::Node* mpStartNode;
    cAIGraph::Node* mpEndNode;
    MtVector3 mStartPos;
    MtVector3 mEndPos;
    f32 unk150;
    f32 unk154;
    cAISvPathFinding* unk158; // the service asked, if set; otherwise one is looked up
    u32 unk15C;
    // What is told of and asked about a node of a path finding service. The signatures are stand-ins.
    Call<void (MtObject::*)(cAISvPathFinding::Node*, f32*)> unk160;
    Call<bool (MtObject::*)(cAISvPathFinding::Node*, cAISvPathFinding::Node*)> unk16C;
    bool unk178;
    bool unk179;
    f32 unk17C;
    f32 unk180;
    f32 unk184;
    u16 unk188;
    u16 unk18A;
    bool unk18C;
    bool unk18D;
    bool mDynamicPathEnable;
    bool unk18F;
    bool unk190;
    bool unk191;
    u32 unk194;
    MtArray unk198;
    u32 unk1AC;
    u32 unk1B0;
    s32 unk1B4;
    f32 unk1B8;
    bool mEnableCurve;
    bool mEnableAxisY;
    f32 mWeight;
    u32 mNumberOfCurvePoint;
    f32 mSlope;
    bool unk1CC;
    f32 unk1D0;
    f32 unk1D4;
};

#endif
