#include "engine/cParticleManager.h"
#include "engine/Unk0023505c.h"
#include "engine/cDraw.h"
#include "engine/cParticleNode.h"
#include "engine/cPrim.h"
#include "engine/nPrim.h"

MT_NEW_INSTANCE_ARGS(cParticleNode, (2))

cParticleManager::MyDTI cParticleManager::DTI("cParticleManager", dtiOf<MtObject>(), sizeof(cParticleManager), 0, 1, 0,
                                              0);

cParticleManager::cParticleManager() {
    mpEffect = 0;
    mpNext = 0;
    unk10_0 = unk10_16 = 0xffff;
    unk14 = 0;
    unk18_0 = unk18_16 = 0xffff;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C_0 = 26;
    unk3C_8 = 0;
    unk3C_12 = 0;
    unk3C_16 = unk3C_20 = 0;
    unk3C_24 = 0;
    unk3C_28 = 0;
    unk3C_29 = 0;
    unk3C_30 = 0;
    unk3C_31 = 0;
    unk40_0 = 0;
    unk40_8 = 6;
    unk40_16 = 53;
    unk40_24 = 0;
    unk44 = unk48 = 0;
    unk4C_0 = 0;
    unk0C = 7;
    unk78 = 0.0f;
    unk7C = 0.0f;
    unk58 = DAT_00916648;
    unk84 = 0;
    unk88 = 0;
    unk4C_16 = 0;
    unk8C = 0;
    unk90 = 1.0f;
    unk94 = 256;
    unk98 = 0;
    unk9C = -1;
    unkA0 = 0;
    unkA2 = 0;
    unk4C_24 = 0;
}

cParticleManager::~cParticleManager() {
}

bool cParticleManager::vf18(uEffect* effect, u32 no, u32 joint) {
    mpEffect = effect;
    const rEffectList* list = effect->mpEffectList;
    const rEffectList::Unk64* entries = list->getEntries();
    unk10_0 = joint;
    unk10_16 = no;
    const rEffectList::Unk64& entry = entries[no];
    unk18_16 = entry.unk00_0;
    unk24 = &list->unk6C[no];
    if (!unk24->FUN_001ced28()) {
        return false;
    }
    unk2C = list->getUnk00(entry);
    unk3C_8 = entry.unk08_0;
    return true;
}

bool cParticleManager::vf1C(u8* buffer) {
    unk20 = buffer;
    return true;
}

void cParticleManager::vf24() {
    unk44 = unk48 = unk4C_0;
}

void cParticleManager::vf28() {
    unk0C = (unk0C & ~0x80000000) | 7;
    unk40_24 = 0;
    unk44 = unk48 = unk4C_0;
}

void cParticleManager::vf2C(u32 value) {
    if (value) {
        unk3C_28 = 0;
    }
}

void cParticleManager::vf30() {
    unk90 = mpEffect->mTimeInterpolationRate;
    unk94 = mpEffect->unk108;
}

void cParticleManager::emptyHook() {
}

bool cParticleManager::vf3C() {
    return true;
}

u32 cParticleManager::FUN_006c9750() const {
    switch (unk3C_12) {
        case 1:
        case 2:
        case 5:
        case 6:
            return 16;
        case 3:
        case 4:
            return 8;
        default:
            return 4;
    }
}

#ifdef NON_MATCHING
// Not matching: the original loads unk98 before the place of the joint and reads that place from the joint itself,
// it takes the place through registers when unk88 does not ask for the effect's, and some registers differ after.
s32 cParticleManager::FUN_0025ce5c(cDraw* context, cPrim* primitive) {
    if (unk98) {
        const MtVector3 origin(unk14->unk00.v[3]);
        cPrim::Unk74* record = static_cast<cPrim::Unk74*>(primitive->getContext()->allocFrame(sizeof(cPrim::Unk74)));
        if (record) {
            record->unk00.x = origin.x;
            record->unk00.y = origin.y;
            record->unk00.z = origin.z;
            record->unk0C = unk98;
            primitive->unk74.unk0 = record;
            primitive->unk94 = true;
        }
    }
    if (unk88 & 1) {
        return DAT_0083997c;
    }
    if (primitive->unk5C == 4) {
        return DAT_00839978;
    }
    if (unk88 & 2) {
        return unk30->unk14_0;
    }
    MtVector4 position;
    if (unk88 & 0x100) {
        const MtVector3& pos = mpEffect->getPos();
        position.x = pos.x;
        position.y = pos.y;
        position.z = pos.z;
    } else {
        const MtVector4& pos = unk14->unk00.v[3];
        position.x = pos.x;
        position.y = pos.y;
        position.z = pos.z;
    }
    position.w = 0.0f;
    if (unk3C_31) {
        const MtVector3 back = MtVector3(context->FUN_0048f538()->v[2]) * unk30->unk10;
        position.x -= back.x;
        position.y -= back.y;
        position.z -= back.z;
    }
    cDraw* draw = primitive->getContext();
    s32 key;
    if (primitive->unk5C == 6 || primitive->unk5C == 10) {
        const MtMatrix* view = draw->FUN_00489930();
        const f32 x = position.x + draw->unkE0.x;
        const f32 y = position.y + draw->unkE0.y;
        const f32 z = position.z + draw->unkE0.z;
        s32 depth = static_cast<s32>(-(view->v[0].z * x + view->v[1].z * y + view->v[2].z * z + view->v[3].z));
        depth = depth < 0x7fff ? depth : 0x7fff;
        depth = depth < 0 ? 0 : depth;
        // Probably kept as it is in the primitive's tag, counted from the far end.
        struct {
            u32 unk0 : 20;
            u32 unk20 : 12;
        } back;
        back.unk0 = 0x7fff - depth;
        key = 0x7fff - back.unk0;
    } else {
        key = nPrim::FUN_00602adc(MtVector3(position), primitive->unk40, 1.0f);
    }
    if (key >= DAT_00839974 || (unk88 & 0x40)) {
        key -= mpEffect->mDrawDepthBias >> 12;
        if (key < DAT_00839974) {
            return DAT_00839974;
        }
        return key > DAT_00839978 ? DAT_00839978 : key;
    }
    return key;
}
#endif
