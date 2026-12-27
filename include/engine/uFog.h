#ifndef ENGINE_U_FOG_H
#define ENGINE_U_FOG_H

#include "engine/cUnit.h"

class uFog;

// Probably the list of the fogs that exist.
class Unk008be824 {
  public:
    static Unk008be824* mpInstance; // the only one; unlike most such pointers, not volatile
    static Unk008be824* getInstance() {
        return mpInstance;
    }

    void FUN_006212e8(uFog* fog); // probably adds
    void FUN_0062133c(uFog* fog); // probably removes
};

// Probably the state of a draw context. Only what a fog sets is known.
struct Unk006ab550 {
    u8 unk00[0x1a0];
    u32 unk1A0; // bit 0: unk1A4 changed
    const void* unk1A4;
    u8 unk1A8[0x5c];
    const void* unk204;

    void set(const void* p) {
        unk204 = p;
        if (unk1A4 != p) {
            unk1A4 = p;
            unk1A0 |= 1;
        }
    }
};

class uFog : public cUnit {
    MT_CLASS(uFog)

    uFog();
    virtual ~uFog();
    virtual void vf10(MtPropertyList* list);
    virtual void vf40(Unk006ab550* context) {
    } // gives the fog to what is drawn

    u32 unk30;
};

#endif
