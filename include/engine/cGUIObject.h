#ifndef ENGINE_CGUI_OBJECT_H
#define ENGINE_CGUI_OBJECT_H

#include "engine/MtMatrix.h"
#include "engine/MtObject.h"

class Draw;
class rGUI;
class uGUI;

// An element of a GUI layout, with children and animations. Where a property's label lacks the m, the member's name
// adds it; the names that no property gives are ours.
class cGUIObject : public MtObject {
    MT_CLASS(cGUIObject)

    // An entry at mpUnk60: a value given to a property when the animation starts. The name is ours.
    struct Unk60 {
        void FUN_004697f8(MtPropertyList* list) const;

        char unk00[0xc];
    };

    // The keys of a track. The names are ours.
    struct Key {
        u32 frame : 24;
        u32 unk00_24 : 8;
        u32 unk04;
    };
    // The names of the members are ours.
    struct TrackData {
        u32 type : 8;
        u32 keyNum : 16;
        u32 unk00_24 : 8;
        u32 unk04;
        u32 unk08;
        const Key* mpKey;
    };

    // An entry at mpUnk64: probably the animation of one property. The name is ours.
    struct Unk64 {
        void FUN_00469b00(bool force, f32 frame, f32 prevFrame);

        const TrackData* mpData;
        char unk04[0x3c];
    };

    // What the layout holds for an object; a set of textures takes it. The names are ours.
    struct ExtendData {
        u32 num;
        u32 unk04;
        u32 entries[1]; // num of them
    };

    // The FLAG_ names are ours.
    enum {
        FLAG_VISIBLE = 0x1,
        FLAG_LOOP = 0x4,
        FLAG_FIX_FRAME = 0x8,
        FLAG_FRAME_CHANGED = 0x10000, // the tracks have to be applied again
        FLAG_MATRIX_CHANGED = 0x20000,
        FLAG_SORT = 0x40000,   // the children have to be sorted by priority again
        FLAG_VISIT = 0x100000, // on the objects a traversal is inside
        FLAG_Y_UP = 0x200000,  // probably the y axis points up
        FLAG_400000 = 0x400000,
        FLAG_ANIMATION = 0x800000
    };

    cGUIObject();
    virtual ~cGUIObject();
    virtual void vf10(MtPropertyList* list);
    virtual cGUIObject* vf18(u32 id); // the object with the id, among this one and its descendants
    virtual void vf1C();              // starts again from frame 0
    virtual void vf20(f32 delta);     // advances the animation
    virtual void vf24(Draw* context);
    virtual void vf28(Draw* context);
    virtual void vf2C(Draw* context);
    virtual void vf30(const MtMatrix& matrix); // sets the matrix
    virtual bool vf34(s32 x, s32 y) const;     // probably whether the point is on the object
    virtual void* vf38(u32 size);              // allocates for the object
    // The original has zero in the slot of vf3C: nothing is known of its body.
    virtual void vf3C();
    virtual void vf40(const ExtendData* data); // probably takes what the layout holds for the object

    void setVisible(bool visible);
    bool isVisible() const;
    void setFixFrame(bool fix);
    bool isFixFrame() const;
    // Inline in the original, with no address: the name is ours.
    bool isFrameChanged() const {
        return (mFlag & FLAG_FRAME_CHANGED) != 0;
    }
    // Inline in the original, with no address: the name is ours.
    bool isYUp() const {
        return (mFlag & FLAG_Y_UP) != 0;
    }
    void setLoop(bool loop);
    bool isLoop() const;
    void setPriority(u32 priority);
    u32 getPriority() const;
    void setLoopStartFrame(u16 frame);
    u32 getLoopStartFrame() const;

    s32 FUN_0012f774(s32 x, s32 y); // the id of the object at the point, or -1
    void FUN_0012f968(const MtMatrix& matrix, bool force);
    void FUN_0012fdf4(u32 num);               // allocates the tracks
    void FUN_0012fe74(bool force, f32 frame); // moves to a frame
    void FUN_001302f4();                      // sorts the children
    void FUN_001303dc(Draw* context);         // draws
    void FUN_001305f0();                      // vf1C on this object and its descendants
    void FUN_0013062c(f32 delta);             // vf20 likewise
    void FUN_00130748(cGUIObject* next);
    void FUN_00130788(cGUIObject* child);

    // Probably three settings of three bits each; the name is ours.
    void setUnk5E(u32 shift, u32 value) {
        mUnk5E |= value << shift;
    }

    MtMatrix mMatrix;
    u32 mId;
    u32 mFlag;
    u32 mPriority;
    u32 mFrameNum : 16; // the last frame
    u32 mLoopStartFrame : 16;
    f32 mFrame; // negative before the animation starts
    u32 mUnk60Num : 8;
    u32 mUnk64Num : 8;
    u32 mUnk5E : 16;
    Unk60* mpUnk60;
    Unk64* mpUnk64;
    cGUIObject* mpChild;
    cGUIObject* mpNext;
    cGUIObject* mpParent;
    uGUI* unk74; // probably the unit that shows the layout
    rGUI* unk78; // probably the layout the object is from
};

#endif
