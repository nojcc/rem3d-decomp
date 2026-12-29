#ifndef ENGINE_C_GUI_INST_ANIM_VARIABLE_H
#define ENGINE_C_GUI_INST_ANIM_VARIABLE_H

#include "engine/cGUIInstAnimation.h"

class cGUIVariable;

// A GUI instance whose animation follows a variable of the GUI. Where a property's label lacks the m, the member's name
// adds it; the names that no property gives are ours.
class cGUIInstAnimVariable : public cGUIInstAnimation {
    MT_CLASS(cGUIInstAnimVariable)

    // Inline: only the newInstance functions construct one.
    cGUIInstAnimVariable() : mVariableId(-1), mpVariable(0) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf28(f32 delta);
    virtual bool FUN_006cb3cc() const;
    virtual void vf58(u32 id); // sets the variable

    u32 FUN_006d3afc() const; // mVariableId

    u32 mVariableId;
    cGUIVariable* mpVariable;
};

#endif
