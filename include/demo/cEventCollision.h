#ifndef DEMO_C_EVENT_COLLISION_H
#define DEMO_C_EVENT_COLLISION_H

#include "demo/rEventCollision.h"
#include "engine/MtSimpleArray.h"

namespace app {

// Named after its destructor.
struct Unk007d8014 {
    u32* unk00; // at least four words
    u32 unk04;

    ~Unk007d8014();
};

// Probably runs the hit volumes of an rEventCollision. The names of the members that no property gives are ours.
class cEventCollision : public MtObject {
    MT_CLASS(cEventCollision)

    cEventCollision();
    virtual ~cEventCollision();
    virtual void vf10(MtPropertyList* list);
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf18();

    void FUN_0045b744();                   // probably gives mpResource its parent
    void FUN_0045b75c();                   // clears the hit results
    void FUN_0045b788(s32 num);            // the setter of both arrays' lengths
    void FUN_0045b8f4(bool value, s32 no); // the setter of "HitResult"
    u32 FUN_006eeaa8() const;              // the number of collisions
    bool FUN_006eeab8(s32 no) const;       // "CollisionActive"
    bool FUN_006eeb1c(s32 no) const;       // "HitResult"

    MtObject* unk04; // probably the parent
    rEventCollision* mpResource;
    bool mIsActive;
    MtSimpleArray<bool> mHit;
    MtSimpleArray<Unk007d8014> unk18;
    MtSimpleArray<bool> mActive;
};

} // namespace app

#endif
