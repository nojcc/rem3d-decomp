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
    // Holds the resource, with a reference added.
    explicit cScopedResource(T* resource) : mp(resource) {
        if (mp) {
            mp->FUN_00697924();
        }
    }
    virtual ~cScopedResource() {
        releaseResource(mp);
    }
    // True while a resource is held.
    operator Bool() const {
        return mp ? &cScopedResource::FUN_007fd758 : 0;
    }

    // Exchanges what two holders hold. The name is ours.
    void swap(cScopedResource& other) {
        T* resource = mp;
        mp = other.mp;
        other.mp = resource;
    }

    T* mp;

  private:
    void FUN_007fd758() const {
    }
};

namespace mercs {
// Room for a holder of any resource, from the holders' allocator. What it is called is not known.
cScopedResource<cResource>* FUN_005e4a9c(u32 size, u32 align);
} // namespace mercs

// Makes one of an array of holders hold a resource, releasing the one it held. The name is ours.
template <class T> inline void setHeldResource(cScopedResource<T>* holders, u32 no, cResource* resource) {
    if (holders[no].mp != resource) {
        T* res = static_cast<T*>(resource);
        if (res) {
            res->FUN_00697924();
        }
        T* old = holders[no].mp;
        holders[no].mp = res;
        if (old) {
            old->FUN_00697960();
        }
    }
}

// The same for a single holder, by way of a second holder that takes the old resource with it.
template <class T> inline void setHeldResource(cScopedResource<T>& holder, cResource* resource) {
    if (holder.mp != resource) {
        cScopedResource<T>(static_cast<T*>(resource)).swap(holder);
    }
}

#endif
