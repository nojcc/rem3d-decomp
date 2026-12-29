#ifndef ENGINE_C_GUI_INST_ANIMATION_H
#define ENGINE_C_GUI_INST_ANIMATION_H

#include "engine/cGUIInstNull.h"
#include "engine/cGUIObject.h"

// A GUI instance that plays an animation of a layout resource. Where a property's label lacks the m, the member's name
// adds it; the names that no property gives are ours.
class cGUIInstAnimation : public cGUIInstNull {
    MT_CLASS(cGUIInstAnimation)

    // Inline: only newInstance constructs one.
    cGUIInstAnimation()
        : mFrame(0.0f), mStopFrame(-1.0f), mMask(0), mBillboard(0), mSpeed(1.0f), mResourceId(-1), mAnimationId(-1),
          mpObjectList(0), mpObject(0) {
    }
    virtual ~cGUIInstAnimation();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(MtPropertyList* list);
    virtual void vf20();
    virtual void vf28(f32 delta);
    virtual void vf2C(Draw* context);
    virtual void vf30(Draw* context);
    virtual void vf34(Draw* context);
    virtual void vf38(const MtMatrix& matrix, const MtRect& rect);
    virtual void FUN_00269060();       // moves to frame 0
    virtual bool FUN_006cb3cc() const; // probably whether the animation has ended

    void FUN_00268770(f32 frame, bool force); // moves to the frame and starts
    bool isDirty() const {                    // a helper; the name is ours
        return (mFlag & FLAG_DIRTY) != 0;
    }
    u32 FUN_006cb38c() const;                                     // mMask
    void FUN_002687fc(u32 mask);                                  // sets mMask
    u32 FUN_006cb398() const;                                     // mBillboard
    void FUN_00268814(u32 billboard);                             // sets mBillboard
    s32 FUN_006cb3bc() const;                                     // mResourceId
    void FUN_00268848(s32 id);                                    // sets mResourceId
    s32 FUN_006cb3c4() const;                                     // mAnimationId
    void FUN_00268b80(s32 id);                                    // sets mAnimationId
    cGUIObject* FUN_00268f64(u32 id);                             // the object with the id, or null
    void FUN_00268f80(cGUIObject* object, bool force, f32 frame); // moves the object and its descendants
    void FUN_00268fe4(f32 frame, bool force);                     // moves to the frame
    u32 FUN_006cb3a8() const;                                     // the last frame

    f32 mFrame;
    f32 mStopFrame; // ignored unless positive
    u32 mMask : 4;
    u32 mBillboard : 4;
    f32 mSpeed;
    s32 mResourceId;
    s32 mAnimationId;
    cGUIObject** mpObjectList;
    cGUIObject* mpObject; // the first of the list
};

#endif
