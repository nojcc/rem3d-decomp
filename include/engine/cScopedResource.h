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
        if (mp) {
            mp->FUN_00697960();
            mp = 0;
        }
    }
    // True while a resource is held.
    operator Bool() const {
        return mp ? &cScopedResource::valid : 0;
    }

    T* mp;

  private:
    void valid() const {
    }
};

#endif
