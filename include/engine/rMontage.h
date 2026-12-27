#ifndef ENGINE_R_MONTAGE_H
#define ENGINE_R_MONTAGE_H

#include "engine/cResource.h"

class uModel;

// The resource a uActorModel applies to itself after its move. The name is ours, from the property mpMontage:
// the class registers nothing that is known.
class rMontage : public cResource {
  public:
    // A slot the vtable has: applies montage no to the model.
    virtual void vf40(uModel* model, s32 no);
};

#endif
