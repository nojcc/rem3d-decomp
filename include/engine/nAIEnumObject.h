#ifndef ENGINE_N_AI_ENUM_OBJECT_H
#define ENGINE_N_AI_ENUM_OBJECT_H

#include "engine/MtObject.h"

#include <string.h>

namespace nAI {

// What gives the names and values of an enumeration.
class EnumObject : public MtObject {
    MT_CLASS(EnumObject)

    // One name of the enumeration. The names are ours.
    struct Item {
        const char* mName;
        s32 mValue;
    };

    // The names and values to search, with their number in num. Empty here.
    virtual Item* vf18(s32* num) {
        *num = 0;
        return 0;
    }

    // The value of the item of that name, or 0. The name is ours.
    s32 find(const char* name) {
        s32 num = 0;
        Item* items = vf18(&num);
        if (items) {
            for (s32 i = 0; i < num; i++) {
                if (strcmp(items[i].mName, name) == 0) {
                    return items[i].mValue;
                }
            }
        }
        return 0;
    }
};

} // namespace nAI

#endif
