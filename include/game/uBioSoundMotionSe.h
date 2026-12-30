#ifndef GAME_U_BIO_SOUND_MOTION_SE_H
#define GAME_U_BIO_SOUND_MOTION_SE_H

#include "engine/MtVector.h"
#include "engine/uSoundMotionSe.h"

class rLtSoundRequest;
class rSoundAttributeSe;

namespace mercs {

class uCharaBase;

// What plays the sounds of a character. mIsFitFootstep and mSeState are property names; the other names of members
// are ours.
class uBioSoundMotionSe : public uSoundMotionSe {
    MT_CLASS(uBioSoundMotionSe)

    // How many of the bits can be muted. The name is ours.
    static const u32 SE_MUTE_NUM = 8;

    uBioSoundMotionSe();
    virtual ~uBioSoundMotionSe();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();

    // The accessors of the properties AttributeSe and SoundRequest.
    cResource* FUN_005ac7f0();
    void FUN_005ac8f4(rSoundAttributeSe* resource);
    cResource* FUN_005ac930();
    void FUN_005ad0e0(rLtSoundRequest* resource);

    void FUN_005ac7f8(u32 no);                            // probably plays the sound with the number at the listener
    void FUN_005ac85c(u32 no, const MtVector3& pos);      // and at a place
    void FUN_005ac938();                                  // probably plays the sounds called for
    void FUN_005acddc(u32 request);                       // probably plays it at the listener
    void FUN_005ace84(u32 request, const MtVector3& pos); // probably plays it at a place
    void FUN_005acfa0(u32 request, s32 joint);            // probably plays it at a joint of the model
    void FUN_005ad1fc();                                  // probably stops what it plays

    // The names of the four functions below are ours.
    cResource* findRequest(u32 request) const;
    void play(cResource* se, u32 request);
    void playAt(cResource* se, u32 request, const MtVector3& pos);
    void playAtJoint(cResource* se, u32 request, uModel* model, s32 joint);

    bool mIsFitFootstep;
    rSoundAttributeSe* mpAttributeSe;
    rLtSoundRequest* mpSoundRequest;
    uCharaBase* mpOwner; // probably the character it plays for
    bool mSeMute[SE_MUTE_NUM];
    u32 mSeState;
};

} // namespace mercs

#endif
