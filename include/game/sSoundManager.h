#ifndef GAME_S_SOUND_MANAGER_H
#define GAME_S_SOUND_MANAGER_H

#include "engine/MtSingleton.h"
#include "engine/MtVector.h"
#include "types.h"

class cResource;
class uCoord;
class uModel;

namespace mercs {

class sSoundManager : public MtSingleton<sSoundManager> {
    MT_CLASS(sSoundManager)

    void FUN_005ab960(f32 value, f32 time);
    void FUN_005ab7fc(s32 no);
    s32 FUN_00711744() const;  // probably the music that plays
    void FUN_005abd30(s32 no); // probably asks for a music
    // Probably starts a music for an object, and stops the object's music.
    void FUN_005abd94(u8 no, MtObject* owner, s32 value);
    void FUN_005abe28(MtObject* owner);
    void FUN_005ab2fc(s32 no, s32 arg2, s32 arg3);
    void FUN_005ab784(s32 no, uCoord* unit, const MtVector3& pos); // probably plays a sound at a point
    void FUN_005ab734(s32 no, uCoord* unit);                       // probably plays a sound at the unit
    // Probably whether a request's sound may be played at a joint of a model, or at a place.
    bool FUN_005ab52c(cResource* se, u32 request, uModel* model, s32 joint);
    bool FUN_005ab5e8(cResource* se, u32 request, const MtVector3& pos);

    char unk18[0x8c];
};

} // namespace mercs

#endif
