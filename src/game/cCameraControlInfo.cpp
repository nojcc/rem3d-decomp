#include "game/cCameraControlInfo.h"
#include "engine/MtPropertyList.h"

namespace mercs {

// MtProperty's s32 constructor, at 0x12df64, is called here, not inlined. The linker kept another file's copy of it,
// but the constants of this file's copy stayed, at the start of its table.
void cCameraControlInfo::vf10(MtPropertyList* list) {
    // フラグ: flags
    list->FUN_002234b8(MtProperty(this, "\x83t\x83\x89\x83O", &unk04));
    // Tps待機カメラの番号: number of the Tps camera while waiting
    list->FUN_002234b8(MtProperty(this, "Tps\x91\xd2\x8b@\x83J\x83\x81\x83\x89\x82\xcc\x94\xd4\x8d\x86", &unk08));
    // [Tps]構えカメラ番号: [Tps] aiming camera number
    list->FUN_002234b8(MtProperty(this, "[Tps]\x8d\x5c\x82\xa6\x83J\x83\x81\x83\x89\x94\xd4\x8d\x86", &unk0C));
    // [Fps]構えカメラ番号: [Fps] aiming camera number
    list->FUN_002234b8(MtProperty(this, "[Fps]\x8d\x5c\x82\xa6\x83J\x83\x81\x83\x89\x94\xd4\x8d\x86", &unk10));
    // Scope構えカメラ番号: scope aiming camera number
    list->FUN_002234b8(MtProperty(this, "Scope\x8d\x5c\x82\xa6\x83J\x83\x81\x83\x89\x94\xd4\x8d\x86", &unk14));
    // [Tps]発射後のアクション中のカメラ番号: [Tps] camera number during the action after firing
    list->FUN_002234b8(MtProperty(this,
                                  "[Tps]"
                                  "\x94\xad\x8e\xcb\x8c\xe3\x82\xcc\x83\x41\x83N\x83V\x83\x87\x83\x93\x92\x86\x82\xcc"
                                  "\x83J\x83\x81\x83\x89\x94\xd4\x8d\x86",
                                  &unk18));
    // [Fps]発射後のアクション中のカメラ番号: [Fps] camera number during the action after firing
    list->FUN_002234b8(MtProperty(this,
                                  "[Fps]"
                                  "\x94\xad\x8e\xcb\x8c\xe3\x82\xcc\x83\x41\x83N\x83V\x83\x87\x83\x93\x92\x86\x82\xcc"
                                  "\x83J\x83\x81\x83\x89\x94\xd4\x8d\x86",
                                  &unk1C));
    // [Tps]リロード中のカメラ番号: [Tps] camera number while reloading
    list->FUN_002234b8(MtProperty(
        this, "[Tps]\x83\x8a\x83\x8d\x81[\x83h\x92\x86\x82\xcc\x83J\x83\x81\x83\x89\x94\xd4\x8d\x86", &unk20));
    // [Fps]リロード中のカメラ番号: [Fps] camera number while reloading
    list->FUN_002234b8(MtProperty(
        this, "[Fps]\x83\x8a\x83\x8d\x81[\x83h\x92\x86\x82\xcc\x83J\x83\x81\x83\x89\x94\xd4\x8d\x86", &unk24));
    // 発射後構え開始フレーム: frame at which aiming starts after firing
    list->FUN_002234b8(
        MtProperty(this, "\x94\xad\x8e\xcb\x8c\xe3\x8d\x5c\x82\xa6\x8aJ\x8en\x83t\x83\x8c\x81[\x83\x80", &unk28));
}

cCameraControlInfo::cCameraControlInfo(const cCameraControlInfo& other)
    : unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10), unk14(other.unk14),
      unk18(other.unk18), unk1C(other.unk1C), unk20(other.unk20), unk24(other.unk24), unk28(other.unk28) {
}

cCameraControlInfo::cCameraControlInfo(s32 flag, s32 tpsIdle, s32 tpsAim, s32 fpsAim, s32 scopeAim, s32 tpsFired,
                                       s32 fpsFired, s32 tpsReload, s32 fpsReload, f32 aimStart)
    : unk04(flag), unk08(tpsIdle), unk0C(tpsAim), unk10(fpsAim), unk14(scopeAim), unk18(tpsFired), unk1C(fpsFired),
      unk20(tpsReload), unk24(fpsReload), unk28(aimStart) {
}

cCameraControlInfo::cCameraControlInfo()
    : unk04(0), unk08(0), unk0C(0), unk10(0), unk14(0), unk18(0), unk1C(0), unk20(0), unk24(0), unk28(0.0f) {
}

MT_NEW_INSTANCE(cCameraControlInfo)

cCameraControlInfo::MyDTI cCameraControlInfo::DTI("cCameraControlInfo", dtiOf<MtObject>(), sizeof(cCameraControlInfo),
                                                  0, 0, 0, 1);

cCameraControlInfo::~cCameraControlInfo() {
}

} // namespace mercs
