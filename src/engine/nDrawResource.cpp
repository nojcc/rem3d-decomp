#include "engine/nDrawResource.h"
#include "engine/MtCRC.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk00804524.h"

namespace nDraw {

Resource::MyDTI Resource::DTI("nDraw::Resource", dtiOf<MtObject>(), sizeof(Resource), 0, 1);

MtObject* Resource::MyDTI::newInstance() const {
    return 0;
}

void Resource::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "Resource", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "RefCount", &mRefCount, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mRefFrame", &mRefFrame, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mCRC", &mCRC, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
}

void Resource::FUN_00602178(bool value) {
}

void Resource::FUN_006023ec() {
    FUN_00804524(&mRefCount);
}

void Resource::FUN_006023f4(const void* data, u32 size) {
    u32 crc = 0xffffffff;
    if (size & 3) {
        const u8* p = static_cast<const u8*>(data);
        for (u32 i = 0; i < size; i++) {
            crc = DAT_0081829c[(crc & 0xff) ^ p[i]] ^ (crc >> 8);
        }
    } else {
        const u32* p = static_cast<const u32*>(data);
        u32 count = size >> 2;
        for (u32 i = 0; i < count; i++) {
            u32 word = p[i];
            crc = DAT_0081829c[(crc ^ (word >> 24)) & 0xff] ^ (crc >> 8);
            crc = DAT_0081829c[(crc ^ (word >> 16)) & 0xff] ^ (crc >> 8);
            crc = DAT_0081829c[(crc ^ (word >> 8)) & 0xff] ^ (crc >> 8);
            crc = DAT_0081829c[(crc ^ word) & 0xff] ^ (crc >> 8);
        }
    }
    mCRC = crc;
}

void Resource::FUN_006024dc() {
    s32 count = mRefCount;
    s32 previous;
    while ((previous = FUN_0080457c(&mRefCount, count, count - 1)) != count) {
        count = previous;
    }
    if (count == 1) {
        if (mRefFrame >= DAT_008bfd2c) {
            sLtRender::getInstance()->FUN_0069e9fc(this);
        } else {
            delete this;
        }
    }
}

void Resource::FUN_00602554(u32 value) {
}

Resource::Resource() {
    mRefCount = 1;
    mRefFrame = -1;
    mCRC = 0;
}

} // namespace nDraw
