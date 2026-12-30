#ifndef ENGINE_C_GUI_OBJ_TEXTURE_SET_H
#define ENGINE_C_GUI_OBJ_TEXTURE_SET_H

#include "engine/cGUIObjTexture.h"

// Probably a textured polygon drawn once for each of several parts. The names are ours.
class cGUIObjTextureSet : public cGUIObjTexture {
    MT_CLASS(cGUIObjTextureSet)

    cGUIObjTextureSet() : unkE0(0), mpEntry(0), unkE8(0), unkEC(0) {
    }
    virtual void vf40(const ExtendData* data); // declared first: the table of virtual functions goes with it
    virtual void vf10(MtPropertyList* list);
    virtual void vf28(Draw* context);
    virtual bool vf34(s32 x, s32 y) const;

    u32 unkE0;          // the number of entries
    const u32* mpEntry; // the entries, null when there are none
    u32 unkE8;
    u32 unkEC; // of the layout
};

#endif
