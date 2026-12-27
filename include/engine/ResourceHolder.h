#ifndef ENGINE_RESOURCE_HOLDER_H
#define ENGINE_RESOURCE_HOLDER_H

#include "engine/cResource.h"

// A pointer that owns a reference to a resource. The names of the struct and of its members are ours. It is not the
// registered cScopedResource<cResource>, which has a vtable of its own. It has no constructor: its owners clear it
// in theirs.
struct ResourceHolder {
    void set(cResource* res) {
        if (mp != res) {
            release();
            mp = res;
            if (mp) {
                FUN_00697924(mp);
            }
        }
    }
    void release() {
        if (mp) {
            FUN_00697960(mp);
            mp = 0;
        }
    }

    cResource* mp;
};

#endif
