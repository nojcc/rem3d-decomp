#ifndef ENGINE_C_PRIM_TEX_HANDLE_H
#define ENGINE_C_PRIM_TEX_HANDLE_H

#include "engine/cPrimObj.h"

class rTexture;

// Probably one texture in use by the primitives.
class cPrimTexHandle : public cPrimObj {
    MT_CLASS(cPrimTexHandle)

    // What a number is looked up by. The names are ours.
    struct Key {
        Key() : unk0(0), unk4(0) {
        }
        u32 unk0; // probably what kind of thing it is: 1 for a texture
        const rTexture* unk4;
    };

    cPrimTexHandle();
    virtual ~cPrimTexHandle();

    // The name is ours.
    void clear() {
        unk04 = 0;
        unk08 = 0;
        unk0C = 0;
        unk10 = 0;
    }

    // The number kept for the key, taking a new one for a key that has none. The name is ours.
    u32 find(const Key& key) {
        u32 no = 0;
        if (unk08 && unk14.unk0 == key.unk0 && unk14.unk4 == key.unk4) {
            return unk1C;
        }
        for (u32 i = 0; i < unk08; i++) {
            if (unk04[i].unk0 == key.unk0 && unk04[i].unk4 == key.unk4) {
                no = unk10 + i;
                break;
            }
        }
        if (!no) {
            if (unk08 < unk0C) {
                no = unk10 + unk08;
                unk04[unk08++] = key;
            } else {
                FUN_0022f544();
                if (unk0C) {
                    unk04[unk08] = key;
                    unk08++;
                    no = unk10;
                }
            }
        }
        unk1C = no;
        unk14 = key;
        return no;
    }

    void FUN_0022f544(); // probably gets room for more keys

    Key* unk04;
    u32 unk08; // the keys it holds
    u32 unk0C; // the most it can hold
    u32 unk10; // the number of the first
    Key unk14; // the one last looked up
    u32 unk1C; // and its number
};

#endif
