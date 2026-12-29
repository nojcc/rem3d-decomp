#include "game/cSwitchParts.h"
#include "engine/MtDTI.h"
#include "engine/MtPropertyList.h"

namespace mercs {

#ifdef NON_MATCHING
// The constructor, inlined here too, gives its zero and the two tables' addresses other registers.
MT_NEW_INSTANCE(cSwitchParts)

// The original's constant table starts with a zero word that nothing reads. Two addresses also take each other's
// registers.
void cSwitchParts::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "SwitchParts", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mPartsSelectCrc", mPartsSelectCrc, MtProperty::ATTR_ARRAY | MtProperty::ATTR_READ_ONLY, 4));
    list->FUN_002234b8(MtProperty(this, "mSequenceSetCrc", &mSequenceSetCrc, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mResource", "resource", &mResource.mp, 0, 0));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

// The original's constant table starts with a zero word that nothing reads.
void cSwitchParts::FUN_00501ef8(u32 crc) {
    if (mpModel && mResource) {
        bool changed = mSequenceSetCrc != crc;
        mSequenceSetCrc = crc;
        if (changed) {
            FUN_00501ffc();
        }
    }
}

// The original's constant table starts with a zero word that nothing reads. The bit is also tested differently.
bool cSwitchParts::FUN_00501f58(const char* setName, s32 index) {
    if (!mpModel || !mResource) {
        return false;
    }
    u32 crc = FUN_00478bfc(setName, 0xffffffff);
    bool on = false;
    u32* parts = mResource.mp->FUN_006fdae8(crc);
    if (parts) {
        on = (parts[index >> 5] & (1 << (index & 31))) != 0;
    }
    return on;
}

// The original stores the zeros through other registers, and the array's from a copy of the zero.
cSwitchParts::cSwitchParts() : mpModel(0), unk08(0), mSequenceSetCrc(0) {
    for (u32 i = 0; i < 4; i++) {
        mPartsSelectCrc[i] = 0;
    }
}
#endif

cSwitchParts::~cSwitchParts() {
}

} // namespace mercs
