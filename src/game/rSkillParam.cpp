#include "game/rSkillParam.h"

#include "engine/MtStream.h"
#include "engine/Unk001de250.h"

namespace mercs {

// object as a T, or 0 when it is none. The name is ours.
template <class T> inline T* cast(MtObject* object) {
    T* result = 0;
    if (object) {
        bool kind = object->getDTI()->isKindOf(T::DTI);
        if (kind) {
            result = static_cast<T*>(object);
            return result;
        }
    }
    return 0;
}

cSkillEffect::MyDTI cSkillEffect::DTI("cSkillEffect", dtiOf<MtObject>(), sizeof(cSkillEffect), 0, 0, 0, 1);
rSkillParam::MyDTI rSkillParam::DTI("rSkillParam", dtiOf<cResource>(), sizeof(rSkillParam), 0, 0, 0, 1);
rSkillParam::SkillParam::MyDTI rSkillParam::SkillParam::DTI("rSkillParam::SkillParam", dtiOf<MtObject>(),
                                                            sizeof(rSkillParam::SkillParam), 0, 0, 0, 1);

MT_NEW_INSTANCE(cSkillEffect)
MT_NEW_INSTANCE(rSkillParam)
MT_NEW_INSTANCE(rSkillParam::SkillParam)

rSkillParam::SkillParam::SkillParam() : mEffect(false) {
    for (s32 i = 0; i < 3; i++) {
        mEffect.push(new cSkillEffect);
    }
    mNo = 0xffffffff;
}

rSkillParam::SkillParam::SkillParam(u32 no) : mEffect(false) {
    for (s32 i = 0; i < 3; i++) {
        mEffect.push(new cSkillEffect);
    }
    mNo = no;
}

void rSkillParam::SkillParam::vf10(MtPropertyList* list) {
}

rSkillParam::SkillParam::~SkillParam() {
    mEffect.deleteAll();
}

void rSkillParam::vf10(MtPropertyList* list) {
    cResource::vf10(list);
}

const char* rSkillParam::getExt() const {
    return "skp";
}

// Not exact: the registers around the list's push.
#ifdef NON_MATCHING
bool rSkillParam::vf2C(MtStream& stream) {
    vf3C();
    Unk001de250 reader(&stream, 0x1000);
    u32 magic = reader.vf0C();
    u32 version = reader.vf0C();
    u32 num = reader.vf0C();
    if (magic != 0x00504b53 || version != 0) { // "SKP"
        return false;
    }
    for (u32 i = 0; i < num; i++) {
        SkillParam* param = new SkillParam(i);
        MtArray& effect = param->mEffect;
        for (u32 j = 0; j < effect.mLength; j++) {
            cSkillEffect::Value& value = static_cast<cSkillEffect*>(effect.mpArray[j])->mValue;
            value.unk00 = reader.FUN_001de0f8();
            value.unk02 = reader.FUN_001de0f8();
            reader.FUN_001ddd30(value.unk04, sizeof(value.unk04));
        }
        mParam.push(param);
    }
    return true;
}

bool rSkillParam::vf24() {
    vf3C();
    for (u32 i = 0; i < 30; i++) {
        mParam.push(new SkillParam(i));
    }
    return true;
}
#endif

void rSkillParam::vf3C() {
    mParam.deleteAll();
}

rSkillParam::SkillParam* rSkillParam::FUN_005a93b4(u32 no) {
    if (no >= mParam.mLength) {
        return 0;
    }
    SkillParam* result = cast<SkillParam>(mParam.mpArray[no]);
    return result;
}

rSkillParam::~rSkillParam() {
    mParam.deleteAll();
}

cSkillEffect::~cSkillEffect() {
}

} // namespace mercs
