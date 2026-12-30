#ifndef ENGINE_C_GUI_OBJ_TEXTURE_H
#define ENGINE_C_GUI_OBJ_TEXTURE_H

#include "engine/MtFloat4.h"
#include "engine/cGUIObjPolygon.h"
#include "engine/rGUI.h"

// Probably a rectangle with a part of a texture on it. Where a property's label lacks the m, the member's name adds
// it; the names that no property gives are ours.
class cGUIObjTexture : public cGUIObjPolygon {
    MT_CLASS(cGUIObjTexture)

    cGUIObjTexture() : mTexture(0xffffffff), unkC8(0), mSamplerState(0), mTextureRect(0.0f, 0.0f, 32.0f, 32.0f) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf28(Draw* context);

    // Behind the properties, from SamplerState to mTextureRect.
    u32 FUN_006c4ab0() const; // SamplerState
    void FUN_002292b0(u32 state);
    u32 FUN_006c4a94() const; // Texture
    void FUN_00228fbc(u32 no);
    MtFloat4 FUN_006c4a9c() const; // mTextureRect
    void FUN_00229240(const MtFloat4& rect);

    u32 mTexture;       // the number of the layout's texture
    rGUI::UnkCC* unkC8; // the layout's entry of that number
    u32 mSamplerState : 4;
    u32 unkCC_4 : 28;
    MtFloat4 mTextureRect;
};

#endif
