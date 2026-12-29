#include "engine/Unk00692c00.h"

#include "engine/sNetwork.h"

void Unk00692c00::vf18() {
}

void Unk00692c00::vf20(u32 id, u32 arg1) {
}

void Unk00692c00::vf24(u32 id, u32 arg1) {
}

void Unk00692c00::vf40(bool succeeded, u32 arg1, const MtNetObject::Fatal* error) {
    mpTarget->FUN_00693470(error);
}

void Unk00692c00::vf34(bool succeeded, const MtNetObject::Fatal* error) {
    mpTarget->FUN_00693470(error);
}

void Unk00692c00::vf38(bool succeeded, const MtNetObject::Fatal* error) {
    mpTarget->FUN_00693470(error);
}

void Unk00692c00::vf1C(const MtNetObject::Fatal* error) {
    mpTarget->FUN_00693470(error);
}

void Unk00692c00::vf3C(bool succeeded, const MtNetObject::Fatal* error) {
    mpTarget->FUN_00693470(error);
}
