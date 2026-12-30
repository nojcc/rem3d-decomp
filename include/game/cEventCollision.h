#ifndef GAME_C_EVENT_COLLISION_H
#define GAME_C_EVENT_COLLISION_H

#include "game/rEventCollision.h"
#include "engine/MtSimpleArray.h"

namespace mercs {

// Named after its destructor.
struct Unk007f838c {
    u32* unk00; // at least four words
    u32 unk04;

    ~Unk007f838c();
};

// Probably runs the hit volumes of an rEventCollision. The names of the members that no property gives are ours.
class cEventCollision : public MtObject {
    MT_CLASS(cEventCollision)

    cEventCollision();
    virtual ~cEventCollision();
    virtual void vf10(MtPropertyList* list);
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf18();

    void putActive(bool value) { // the name is ours
        mIsActive = value;
    }
    void FUN_005e9fd8(rEventCollision* resource, MtObject* parent); // probably takes the resource
    void FUN_005eb6b0();                                            // probably gives mpResource its parent
    void FUN_005eb6c4(s32 no, bool active);                         // sets one of mActive
    void FUN_005eb6e4();                                            // clears the hit results
    void FUN_005eb710(s32 num);                                     // the setter of both arrays' lengths
    bool FUN_005eb714(s32 no);                                      // probably whether anything was hit
    MtObject* FUN_005e9fa8(s32 no, s32 index);                      // probably the index'th thing hit
    void FUN_005eb87c(bool value, s32 no);                          // the setter of "HitResult" and "CollisionActive"
    u32 FUN_00715770() const;                                       // the number of collisions
    bool FUN_00715780(s32 no) const;                                // "CollisionActive"
    bool FUN_007157e4(s32 no) const;                                // "HitResult"

    MtObject* unk04; // probably the parent
    rEventCollision* mpResource;
    bool mIsActive;
    MtSimpleArray<bool> mHit;
    MtSimpleArray<Unk007f838c> unk18;
    MtSimpleArray<bool> mActive;
};

} // namespace mercs

#endif
