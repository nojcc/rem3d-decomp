#include "engine/uGUI.h"
#include "engine/MtPropertyList.h"

uGUI::Dti uGUI::DTI("uGUI", dtiOf<uCoord>(), sizeof(uGUI), 0, 0, 0, 0);
uGUIScheduler::Dti uGUIScheduler::DTI("uGUIScheduler", dtiOf<uGUI>(), sizeof(uGUIScheduler), 0, 0, 0, 0);
uGUISubtitles::Subtitles::Dti uGUISubtitles::Subtitles::DTI("uGUISubtitles::Subtitles", dtiOf<MtObject>(),
                                                            sizeof(uGUISubtitles::Subtitles), 0, 0, 0, 0);
uGUISubtitles::Dti uGUISubtitles::DTI("uGUISubtitles", dtiOf<uGUI>(), sizeof(uGUISubtitles), 0, 0, 0, 0);

MT_NEW_INSTANCE(uGUI)

void uGUI::FUN_004743bc(u32 priority) {
    unk15C = priority;
}

void uGUI::FUN_00474c04(bool dualScreen) {
    if (dualScreen) {
        mFlag |= 0x10000;
    } else {
        mFlag &= ~0x10000;
    }
}

void uGUI::vf10(MtPropertyList* list) {
    uCoord::vf10(list);
    list->FUN_002234b8(MtProperty(this, "GUI", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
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

void uGUI::FUN_00475690(bool on) {
    if (on) {
        mFlag |= 0x4;
    } else {
        mFlag &= ~0x4;
    }
}

void uGUI::vf68() {
}

void uGUI::FUN_00475874(bool on) {
    if (on) {
        mFlag |= 0x8;
    } else {
        mFlag &= ~0x8;
    }
}

void uGUI::vf6C() {
}

void uGUI::FUN_0047635c(bool wait) {
    if (wait) {
        mFlag |= 0x2;
    } else {
        mFlag &= ~0x2;
    }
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

void* uGUI::vf74(u32 size) {
    return DTI.getAllocator()->alloc(size, 16);
}

void uGUI::vf78(void* p) {
    DTI.getAllocator()->free(p);
}

void uGUI::vf7C(Unk006f0994*, Unk006f0994*) {
}

bool uGUI::vfA4(Unk006f0994*) {
    return false;
}

void uGUIScheduler::vf10(MtPropertyList* list) {
    uGUI::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Scheduler", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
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
    list->FUN_002234b8(MtProperty(this, "Subtitles Property", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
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
