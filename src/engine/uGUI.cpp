#include "engine/uGUI.h"
#include "engine/MtPropertyList.h"
#include "engine/cGUIInstance.h"
#include "engine/sLtRender.h"
#include "engine/sMain.h"

// Probably what turns the layout over for a screen that is drawn the other way up.
extern const MtMatrix DAT_00917548;

uGUI::MyDTI uGUI::DTI("uGUI", dtiOf<uCoord>(), sizeof(uGUI), 0, 0, 0, 0);
uGUIScheduler::MyDTI uGUIScheduler::DTI("uGUIScheduler", dtiOf<uGUI>(), sizeof(uGUIScheduler), 0, 0, 0, 0);
uGUISubtitles::Subtitles::MyDTI uGUISubtitles::Subtitles::DTI("uGUISubtitles::Subtitles", dtiOf<MtObject>(),
                                                              sizeof(uGUISubtitles::Subtitles), 0, 0, 0, 0);
uGUISubtitles::MyDTI uGUISubtitles::DTI("uGUISubtitles", dtiOf<uGUI>(), sizeof(uGUISubtitles), 0, 0, 0, 0);

MT_NEW_INSTANCE(uGUI)
MT_NEW_INSTANCE(uGUIScheduler)
MT_NEW_INSTANCE(uGUISubtitles::Subtitles)
MT_NEW_INSTANCE(uGUISubtitles)

void uGUI::vf9C(const Unk00474320* entry, bool first) {
    cGUIObject::Unk64* object = entry->unk4;
    for (u32 i = 0; i < entry->unk0; i++, object++) {
        object->FUN_00469b00(first, unk128, unk12C);
    }
}

bool uGUI::vf8C(Unk006f0994*) {
    if (unk134) {
        Unk00475634* call = static_cast<Unk00475634*>(unk138[unk134 - 1]->unkC);
        unk134--;
        vf80(call->unk4, true);
    } else {
        vf64(false);
    }
    return true;
}

void uGUI::FUN_004743bc(u32 priority) {
    unk15C = priority;
}

void uGUI::vf90(cGUIInstance* instance) {
    if (unkF4 != instance) {
        instance->mFlag &= ~0x8;
        instance->vf20();
    }
    for (cGUIInstance* child = instance->mpChild; child; child = child->mpNext) {
        vf90(child);
    }
    setFlag(0x1000, true);
}

bool uGUI::vf88(Unk006f0994* step) {
    vf80(static_cast<Unk006f0994*>(step->unkC), true);
    return true;
}

void uGUI::FUN_00474c04(bool dualScreen) {
    setFlag(0x10000, dualScreen);
}

void uGUI::vf10(MtPropertyList* list) {
    uCoord::vf10(list);
    list->FUN_002234b8(MtProperty(this, "GUI", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpResource", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uGUI::FUN_006f0938),
                                  reinterpret_cast<MtProperty::SetResource>(&uGUI::vf5C)));
    list->FUN_002234b8(
        MtProperty(this, "VirtualScreen", MtProperty::TYPE_BOOL, &uGUI::FUN_006f099c, &uGUI::FUN_00475690));
    list->FUN_002234b8(
        MtProperty(this, "UseViewInstance", MtProperty::TYPE_BOOL, &uGUI::FUN_006f0ab0, &uGUI::FUN_00475874));
    list->FUN_002234b8(MtProperty(this, "DualScreen", MtProperty::TYPE_BOOL, &uGUI::FUN_006f0984, &uGUI::FUN_00474c04));
    list->FUN_002234b8(MtProperty(this, "Play", MtProperty::TYPE_BOOL, &uGUI::FUN_006f0b0c, &uGUI::vf64));
    list->FUN_002234b8(MtProperty(this, "Wait", MtProperty::TYPE_BOOL, &uGUI::FUN_006f0b18, &uGUI::FUN_0047635c));
    list->FUN_002234b8(MtProperty(this, "Variable", unkFC));
    list->FUN_002234b8(MtProperty(this, "Priority", MtProperty::TYPE_U32, &uGUI::FUN_006f0930, &uGUI::FUN_004743bc));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

bool uGUI::vfA0(const Unk00474320* entry) {
    const Unk004751c8* end = entry->unk8;
    switch (end->unk14) {
        case 0:
            if (unk128 >= end->unk4) {
                return true;
            }
            break;
        case 1: {
            u32 limit = end->unk18;
            u32 frame = static_cast<u32>(unk128);
            if (frame >= limit) {
                return true;
            }
            break;
        }
    }
    return false;
}

void uGUI::vf80(Unk006f0994* step, bool tell) {
    if (tell) {
        vf7C(step, vf84());
    }
    if ((mFlag & 0x2) && unk130 && unk130->unk4) {
        return;
    }
    unk130 = step;
    setFlag(0x100, true);
    unk128 = 0.0f;
    unk12C = 0.0f;
    setFlag(0x200, false);
}

bool uGUI::vf94(Unk006f0994* step) {
    Unk00474320* entry = &unk114[reinterpret_cast<u32>(step->unkC)];
    Unk004751c8* state = entry->unk8;
    if (!(mFlag & 0x200)) {
        const Unk00476374* action = state->unk20;
        for (u32 i = 0; i < state->unk10; i++) {
            vf98(action++);
        }
        cGUIObject::Unk64* object = unk118;
        for (u32 i = 0; i < mpResource->mpData->unk78; i++, object++) {
            object->FUN_00469b00(true, step->unk0, -1.0f);
        }
        vf9C(entry, true);
        setFlag(0x200, true);
    } else {
        vf9C(entry, false);
    }
    if (vfA0(entry)) {
        vf80(state->unk1C, true);
        return true;
    }
    return false;
}

bool uGUI::vfAC(Unk006f0994* step) {
    Unk00475634* call = static_cast<Unk00475634*>(step->unkC);
    if (unk134 >= 8) {
        vf80(call->unk4, true);
        return true;
    }
    unk138[unk134++] = step;
    vf80(call->unk0, true);
    return true;
}

void uGUI::FUN_00475690(bool on) {
    setFlag(0x4, on);
}

void uGUI::vf68() {
}

void uGUI::FUN_00475874(bool on) {
    setFlag(0x8, on);
}

void uGUI::vf6C() {
}

void uGUI::vf20() {
    FUN_0047591c(getDeltaTime() * getFrameRate() / sMain::mpInstance->getFps());
}

// NON_MATCHING: the original takes the difference of the times with its registers swapped, reads the two words of the
// screen's size through a pointer to them, and keeps the test of the other screen apart from the two before it
// (30 words).
#ifdef NON_MATCHING
void uGUI::FUN_0047591c(f32 delta) {
    if (!(mFlag & 0x1)) {
        return;
    }
    bool next = true;
    while (true) {
        if (mFlag & 0x100) {
            unk128 = 0.0f;
            unk12C = -1.0f;
            setFlag(0x100, false);
        }
        Unk006f0994* step = vf84();
        if (step == 0) {
            break;
        }
        switch (step->unk4) {
            case 0:
                next = vf88(step);
                break;
            case 1:
                next = vf8C(step);
                break;
            case 2:
                next = vf94(step);
                break;
            case 3:
                next = vfA4(step);
                break;
            case 4:
                next = vfA8(step);
                break;
            case 5:
                next = vfAC(step);
                break;
            default:
                vf64(false);
                break;
        }
        if (!next) {
            break;
        }
        if (step->unk4 != 0) {
            Unk006f0994* now = vf84();
            if (now == 0 || (now->unk4 != 4 && now->unk4 != 5)) {
                break;
            }
        }
    }
    if (unkF4) {
        unkF4->FUN_001efe7c(unk120 - unk124);
    }
    unk124 = unk120;
    unk120 += delta;
    unk12C = unk128;
    unk128 += delta;
    if (unkF4) {
        MtRect rect;
        if (mFlag & 0x400) {
            if (mFlag & 0x800) {
                vf44();
                vf48();
            }
            unkF4->FUN_001ef4a4(DAT_008edb80, rect);
        } else {
            if (mpResource && (mFlag & 0x4)) {
                const MtSize size = mpResource->unk70;
                rect.r = size.w;
                rect.b = size.h;
            } else {
                rect.r = sLtRender::mpInstance->unk6c28;
                rect.b = sLtRender::mpInstance->unk6c2c;
            }
            sLtRender* render = sLtRender::mpInstance;
            const MtMatrix* matrix = &DAT_008edb80;
            if (render->unk6c30 && render->isUpsideToTop() && !isFlag400()) {
                matrix = &DAT_00917548;
            }
            unkF4->FUN_001ef4a4(*matrix, rect);
        }
    }
}
#endif

void uGUISubtitles::vf70() {
    unk858[0] = '\0';
    if (unk16C) {
        unk16C->FUN_00697960();
        unk16C = 0;
    }
    uGUI::vf70();
}

void uGUI::vf70() {
    vf64(false);
    if (unkF4) {
        delete unkF4;
        unkF4 = 0;
    }
    if (unkF8) {
        vf78(unkF8);
        unkF8 = 0;
    }
    unkFC.deleteAll();
    if (mpResource) {
        u32 num = mpResource->mpData->unk44;
        for (u32 i = 0; i < num; i++) {
            if (unk114[i].unk4) {
                vf78(unk114[i].unk4);
                unk114[i].unk4 = 0;
            }
        }
        if (unk114) {
            vf78(unk114);
            unk114 = 0;
        }
        if (unk118) {
            vf78(unk118);
            unk118 = 0;
        }
        if (mpResource) {
            mpResource->FUN_00697960();
            mpResource = 0;
        }
    }
}

void uGUI::FUN_0047635c(bool wait) {
    setFlag(0x2, wait);
}

const char* uGUI::getName() {
    if (mpResource == 0 || mpResource->mPath == 0) {
        return cUnit::getName();
    }
    const char* path = mpResource->mPath;
    u32 i = 0;
    u32 pos = 0;
    for (; path[i]; i++) {
        if (path[i] == '\\') {
            pos = i + 1;
        }
    }
    return path + pos;
}

void uGUI::vf18() {
}

void uGUI::vf28() {
}

// NON_MATCHING: the original holds the zero and the start step in other registers (7 words).
#ifdef NON_MATCHING
void uGUI::vf64(bool play) {
    if (unkF4 == 0) {
        setFlag(0x1, false);
        return;
    }
    if (play) {
        if (!(mFlag & 0x1)) {
            unk120 = 0.0f;
            unk124 = 0.0f;
            unk134 = 0;
            if (mpResource) {
                unk130 = mpResource->mpData->unk90;
                if (!(mFlag & 0x1000)) {
                    vf90(unkF4);
                }
            }
        }
        setFlag(0x1, true);
    } else {
        setFlag(0x1, false);
        setFlag(0x1000, false);
    }
}
#endif

void* uGUI::vf74(u32 size) {
    return DTI.getAllocator()->memAlloc(size, 16);
}

void uGUI::vf78(void* p) {
    DTI.getAllocator()->memFree(p);
}

void uGUI::vf7C(Unk006f0994*, Unk006f0994*) {
}

bool uGUI::vfA4(Unk006f0994*) {
    return false;
}

// NON_MATCHING: the original zeroes unk138 with other registers, and calls the function at 0x4697e0 with 0 for unk11C
// (37 words). That function gives 60 for 0; its class is not established.
#ifdef NON_MATCHING
uGUI::uGUI()
    : mpResource(0), unkF4(0), unkF8(0), unk110(0), unk114(0), unk118(0), unk120(0.0f), unk130(0), unk134(0), mFlag(0),
      unk15C(0), unk160(1) {
    mDrawMode = 1;
    memset(unk138, 0, sizeof(unk138));
    unk11C = 60.0f;
}
#endif

uGUI::~uGUI() {
    vf70();
}

MT_ALIGNED_NEW(uGUI)

void uGUIScheduler::vf5C(cResource* resource) {
    uGUI::vf5C(resource);
    if (mpResource) {
        vf64(true);
        FUN_0047591c(0.0f);
    }
}

void uGUIScheduler::FUN_00216d64(u32 id) {
    if (mFlag & 0x1) {
        Unk006f0994* step = findStep(id);
        if (step) {
            setFlag(0x2, false);
            vf80(step, true);
            setFlag(0x2, true);
        }
    }
}

void uGUIScheduler::vf10(MtPropertyList* list) {
    uGUI::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "Scheduler", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "FlowId", MtProperty::TYPE_U32, &uGUIScheduler::FUN_006c281c, &uGUIScheduler::FUN_00216d64));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void uGUISubtitles::Subtitles::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Language", &unk04));
    list->FUN_002234b8(MtProperty(this, "IndexName", MtProperty::TYPE_STRING, &uGUISubtitles::Subtitles::FUN_006c2900,
                                  &uGUISubtitles::Subtitles::FUN_00217400));
    list->FUN_002234b8(MtProperty(this, "Visible", MtProperty::TYPE_BOOL, &uGUISubtitles::Subtitles::FUN_006c28f8,
                                  &uGUISubtitles::Subtitles::FUN_002172f4));
}

void uGUISubtitles::vf10(MtPropertyList* list) {
    uGUI::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "Subtitles Property", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "MessageResourcePath", MtProperty::TYPE_STRING, &uGUISubtitles::FUN_006c2844,
                                  &uGUISubtitles::FUN_00217178));
    list->FUN_002234b8(MtProperty(this, "MessageInstanceId", MtProperty::TYPE_U32, &uGUISubtitles::FUN_006c283c,
                                  &uGUISubtitles::FUN_00217170));
    list->FUN_002234b8(MtProperty(this, "Subtitles", unk174[0], MtProperty::ATTR_ARRAY, 21));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void uGUISubtitles::FUN_00217170(u32 id) {
    unk170 = id;
}
