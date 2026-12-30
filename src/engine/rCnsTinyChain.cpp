#include "engine/rCnsTinyChain.h"
#include "engine/MtAllocator.h"
#include "engine/Unk001de250.h"

rCnsTinyChain::MyDTI rCnsTinyChain::DTI("rCnsTinyChain", dtiOf<rConstraint>(), sizeof(rCnsTinyChain), 0, 0);

MtObject* rCnsTinyChain::MyDTI::newInstance() const {
    return new rCnsTinyChain;
}

bool rCnsTinyChain::vf2C(MtStream& stream) {
    vf3C();
    Unk001de250 in(&stream, 0x1000);
    in.FUN_001ddd30(&unk68, sizeof(unk68));
    if (unk68.magic != 0x435443 || unk68.version != 20) {
        return false;
    }
    in.FUN_001ddd30(&mID, sizeof(mID));
    in.FUN_001ddd30(&mPri, sizeof(mPri));
    in.FUN_001ddd30(&unk70, sizeof(unk70));
    if (unk70.mGroupNum) {
        u32 size = unk70.mGroupNum * sizeof(Unk98);
        unk98 = static_cast<Unk98*>(DTI.FUN_008048e0()->memAlloc(size, 16));
        if (!unk98) {
            vf3C();
            return false;
        }
        in.FUN_001ddd30(unk98, size);
    }
    if (unk70.mNodeNum) {
        u32 size = unk70.mNodeNum * sizeof(Unk9C);
        unk9C = static_cast<Unk9C*>(DTI.FUN_008048e0()->memAlloc(size, 16));
        if (!unk9C) {
            vf3C();
            return false;
        }
        in.FUN_001ddd30(unk9C, size);
    }
    return true;
}

void rCnsTinyChain::vf3C() {
    memset(&unk70, 0, sizeof(unk70));
    if (unk98) {
        DTI.FUN_008048e0()->memFree(unk98);
        unk98 = 0;
    }
    if (unk9C) {
        DTI.FUN_008048e0()->memFree(unk9C);
        unk9C = 0;
    }
}

rCnsTinyChain::~rCnsTinyChain() {
    if (unk98) {
        DTI.FUN_008048e0()->memFree(unk98);
    }
    if (unk9C) {
        DTI.FUN_008048e0()->memFree(unk9C);
    }
}
