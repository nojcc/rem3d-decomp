#include "engine/cParticleManager.h"
#include "engine/cParticleNode.h"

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
