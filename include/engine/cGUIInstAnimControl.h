#ifndef ENGINE_C_GUI_INST_ANIM_CONTROL_H
#define ENGINE_C_GUI_INST_ANIM_CONTROL_H

#include "engine/cGUIInstAnimVariable.h"

// A GUI instance that plays the part of its animation which the value of its variable chooses. The names of the members
// are ours.
class cGUIInstAnimControl : public cGUIInstAnimVariable {
    MT_CLASS(cGUIInstAnimControl)

    // The name and its members' are ours: the frames to play for one value.
    struct Sequence {
        u32 unk00;
        u32 mFlag; // bit 0: probably repeat
        s32 mValue;
        f32 mStartFrame;
        f32 mEndFrame;
    };

    // Inline: only newInstance constructs one.
    cGUIInstAnimControl() : mSequenceCount(0), mValue(-1), mpSequences(0), mpCurrent(0) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf28(f32 delta);
    virtual void FUN_00269060();       // starts the part again
    virtual bool FUN_006cb3cc() const; // whether no part is playing
    virtual void vf48(const void* data);
    virtual void vf4C(cGUIInstance* other);
    virtual void vf5C(); // moves to the start of the part

    // A helper; the name is ours.
    Sequence* findSequence(s32 value) const {
        Sequence* sequence = mpSequences;
        if (mSequenceCount && sequence) {
            for (u32 i = 0; i < mSequenceCount; ++i, ++sequence) {
                if (sequence->mValue == value) {
                    return sequence;
                }
            }
        }
        return 0;
    }

    u32 mSequenceCount;
    s32 mValue; // the variable's, when the part was chosen
    Sequence* mpSequences;
    Sequence* mpCurrent;
};

#endif
