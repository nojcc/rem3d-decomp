#ifndef GAME_C_CHARA_EFFECT_H
#define GAME_C_CHARA_EFFECT_H

#include "engine/MtMatrix.h"
#include "game/uGameEffect.h"

namespace mercs {

class rEffectListTable;
class rEffectParamList;

// The effects of a character. Its members are unknown.
class cCharaEffect : public MtObject {
    MT_CLASS(cCharaEffect)

    // What is handed to an effect to keep hold of it.
    class Handle : public uGameEffect::Handle {
        MT_CLASS(Handle)

        Handle();
        virtual ~Handle();

        void FUN_005c6668(); // probably ends its effects
        void FUN_005c6694(const MtMatrix& matrix);
    };

    void FUN_005c64e8(rEffectListTable* resource);         // probably sets the resource
    void FUN_005c6588(u32 no, rEffectParamList* resource); // probably sets resource no
    void FUN_005c4e58(u32 arg1, s32 arg2, Handle* handle);
    void FUN_005c643c(u32 arg1, s32 arg2, Handle* handle);
    void FUN_005c6928(); // once a frame

    char unk04[0x70];
};

} // namespace mercs

#endif
