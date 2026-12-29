#ifndef ENGINE_C_SCOPED_RESOURCE_H
#define ENGINE_C_SCOPED_RESOURCE_H

#include "engine/MtDTI.h"
#include "engine/cResource.h"

// A registered holder of a reference to a resource of class T. The name is the registered one; the names of the
// member and of the functions are ours. It is registered once for each T, and declares no DTI here: a template has
// none that a registration can be checked against.
template <class T> class cScopedResource : public MtObject {
  public:
    virtual const MtDTI* getDTI() const;

    typedef void (cScopedResource::*Bool)() const;

    cScopedResource() : mp(0) {
    }
    virtual ~cScopedResource() {
        releaseResource(mp);
    }
    // True while a resource is held.
    operator Bool() const {
        return mp ? &cScopedResource::FUN_007fd758 : 0;
    }

    T* mp;

  private:
    void FUN_007fd758() const {
    }
};

#endif
