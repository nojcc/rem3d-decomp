#ifndef ENGINE_CGUI_INST_ROOT_H
#define ENGINE_CGUI_INST_ROOT_H

#include "engine/cGUIInstance.h"

class cGUIInstRoot : public cGUIInstance {
    MT_CLASS(cGUIInstRoot)

    cGUIInstRoot();
    virtual ~cGUIInstRoot() {
    }
    virtual void vf28(f32 delta);
    virtual void vf30(Unk0046b3d0* context);
    virtual void vf38(const MtMatrix& matrix, const s32* rect);
};

#endif
