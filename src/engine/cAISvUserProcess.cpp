#include "engine/cAISvUserProcess.h"
#include "engine/cAIUserProcess.h"
#include "engine/cAIUserProcessContainer.h"
#include "engine/cSystem.h"

MT_NEW_INSTANCE(cAISvUserProcess)

inline void cAISvUserProcess::append(cAIUserProcessContainer* container) {
    if (!unk20) {
        unk20 = container;
        container->unk10 = 0;
    } else {
        unk24->unk14 = container;
        container->unk10 = unk24;
    }
    container->unk14 = 0;
    unk24 = container;
}

inline void cAISvUserProcess::append(UserObjectInfo* info) {
    if (!unk28) {
        unk28 = info;
        info->unk14 = 0;
    } else {
        unk2C->unk18 = info;
        info->unk14 = unk2C;
    }
    info->unk18 = 0;
    unk2C = info;
}

// 0025afc8. The search for the name, copied in, holds its result in another register than the original's.
#ifdef NON_MATCHING
void cAISvUserProcess::FUN_0025afc8(cAIUserProcessContainer* container) {
    if (!container) {
        return;
    }
    if (FUN_0025b6d0(container->mName.c_str())) {
        delete container;
        return;
    }
    append(container);
    for (u32 i = 0; i < container->FUN_0031a18c(); i++) {
        FUN_0025b5dc(static_cast<cAIUserProcess*>(container->FUN_0031a160(i))->unk08);
    }
}
#endif

MtObject* cAISvUserProcess::FUN_0025b188(u32 index) {
    cAIUserProcessContainer* container = unk20;
    for (u32 i = 0; i < index; i++) {
        if (!container) {
            break;
        }
        container = container->unk14;
    }
    return container;
}

void cAISvUserProcess::FUN_0025b1b0(MtObject* container, u32 index) {
}

void cAISvUserProcess::vf10(MtPropertyList* list) {
    cAIService::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Process Container", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ContainerList", MtProperty::TYPE_CLASS_REF, &cAISvUserProcess::FUN_0025b188,
                                  &cAISvUserProcess::FUN_0025b1b0, MtProperty::ATTR_ARRAY,
                                  &cAISvUserProcess::FUN_0025b6ac, &cAISvUserProcess::FUN_0025b820));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void cAISvUserProcess::FUN_0025b3e4(cAIUserProcessContainer* container) {
    if (!container) {
        return;
    }
    cAIUserProcessContainer* prev = container->unk10;
    cAIUserProcessContainer* next = container->unk14;
    if (!prev) {
        unk20 = next;
    } else {
        prev->unk14 = next;
    }
    if (!next) {
        unk24 = prev;
    } else {
        next->unk10 = prev;
    }
    container->unk10 = 0;
    container->unk14 = 0;
    delete container;
}

void cAISvUserProcess::FUN_0025b42c(MtObject* object, bool ask) {
    UserObjectInfo* info = FUN_0025b8bc(object->getDTI());
    if (info) {
        return;
    }
    info = new UserObjectInfo;
    if (info) {
        append(info);
        info->unk04 = object->getDTI();
        info->unk0C.FUN_00223058();
        bool system = isA<cSystem>(object);
        if (system || ask) {
            info->unk08 = object;
            object->vf10(&info->unk0C);
        } else {
            info->unk08 = 0;
        }
    }
}

void cAISvUserProcess::FUN_0025b5dc(const MtDTI* type) {
    UserObjectInfo* info = FUN_0025b8bc(type);
    if (!info) {
        info = new UserObjectInfo;
        if (info) {
            append(info);
            info->unk04 = type;
            info->unk08 = 0;
        }
    }
}

u32 cAISvUserProcess::FUN_0025b6ac() {
    cAIUserProcessContainer* container = unk20;
    u32 num = 0;
    for (; container; container = container->unk14) {
        num++;
    }
    return num;
}

// 0025b6d0. The original takes the empty string from the file's constants and holds the answer of the comparison in
// another register.
#ifdef NON_MATCHING
cAIUserProcessContainer* cAISvUserProcess::FUN_0025b6d0(const char* name) {
    for (cAIUserProcessContainer* container = unk20; container; container = container->unk14) {
        if (container->mName.equals(name)) {
            return container;
        }
    }
    return 0;
}
#endif

// 0025b72c. In the loop over the parent classes the original holds the program and the one that registered the class
// the other way round.
#ifdef NON_MATCHING
cAIUserProcessContainer* cAISvUserProcess::FUN_0025b72c(const char* name, const MtDTI* type) {
    for (cAIUserProcessContainer* container = unk20; container; container = container->unk14) {
        bool kind = container->getDTI()->isKindOf(*type);
        if (kind) {
            bool same = container->mName.equals(name);
            if (same) {
                return container;
            }
        }
    }
    return 0;
}
#endif

void cAISvUserProcess::FUN_0025b820(u32 num) {
}

cAISvUserProcess::UserObjectInfo* cAISvUserProcess::FUN_0025b824(u32 index) {
    UserObjectInfo* info = unk28;
    for (u32 i = 0; i < index; i++) {
        if (!info) {
            break;
        }
        info = info->unk18;
    }
    return info;
}

void cAISvUserProcess::FUN_0025b84c(UserObjectInfo* info) {
    if (!info) {
        return;
    }
    UserObjectInfo* prev = info->unk14;
    UserObjectInfo* next = info->unk18;
    if (!prev) {
        unk28 = next;
    } else {
        prev->unk18 = next;
    }
    if (!next) {
        unk2C = prev;
    } else {
        next->unk14 = prev;
    }
    info->unk14 = 0;
    info->unk18 = 0;
    delete info;
}

u32 cAISvUserProcess::FUN_0025b894() {
    u32 num = 0;
    for (UserObjectInfo* info = unk28; info; info = info->unk18) {
        num++;
    }
    return num;
}

cAISvUserProcess::UserObjectInfo* cAISvUserProcess::FUN_0025b8bc(const MtDTI* type) {
    UserObjectInfo* info = unk28;
    while (info) {
        if (info->unk04 == type) {
            return info;
        }
        info = info->unk18;
    }
    return 0;
}

cAISvUserProcess::UserObjectInfo* cAISvUserProcess::FUN_0025b8e8(const char* name) {
    for (UserObjectInfo* info = unk28; info; info = info->unk18) {
        if (strcmp(info->unk04->getName(), name) == 0) {
            return info;
        }
    }
    return 0;
}

void cAISvUserProcess::vf1C() {
}

void cAISvUserProcess::vf18() {
}

cAISvUserProcess::~cAISvUserProcess() {
    cAIUserProcessContainer* container = unk20;
    while (container) {
        cAIUserProcessContainer* current = container;
        container = container->unk14;
        delete current;
    }
    unk20 = 0;
    unk24 = 0;
    UserObjectInfo* info = unk28;
    while (info) {
        UserObjectInfo* current = info;
        info = info->unk18;
        delete current;
    }
    unk28 = 0;
    unk2C = 0;
}
