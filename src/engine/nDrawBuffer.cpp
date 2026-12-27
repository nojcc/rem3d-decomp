#include "engine/nDrawBuffer.h"
#include "engine/MtPropertyList.h"

namespace nDraw {

Buffer::Dti Buffer::DTI("nDraw::Buffer", dtiOf<Resource>(), sizeof(Buffer));
DMABuffer::Dti DMABuffer::DTI("nDraw::DMABuffer", dtiOf<Buffer>(), sizeof(DMABuffer));

MT_NEW_INSTANCE(Buffer)
MT_NEW_INSTANCE(DMABuffer)

void Buffer::vf10(MtPropertyList* list) {
    Resource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "UsageType", MtProperty::TYPE_U32, &Buffer::getUsageType, &Buffer::FUN_00602554,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "AllocTarget", MtProperty::TYPE_U32, &Buffer::getAllocTarget,
                                  &Buffer::FUN_00602554, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
}

Buffer::Buffer(u32 usageType, u32 allocTarget) {
    mUsageType = usageType;
    unk14 = 0;
    unk18 = 0;
    mAllocTarget = allocTarget;
}

Buffer::~Buffer() {
}

DMABuffer::~DMABuffer() {
    if (unk18) {
        DTI.getAllocator()->memFree(unk18);
    }
}

} // namespace nDraw
