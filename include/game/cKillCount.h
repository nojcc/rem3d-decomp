#ifndef GAME_C_KILL_COUNT_H
#define GAME_C_KILL_COUNT_H

#include "engine/MtPropertyList.h"

namespace mercs {

class cKillCount : public MtObject {
    MT_CLASS(cKillCount)

    class cCount : public MtObject {
        MT_CLASS(cCount)

        cCount() : mDead(&MtObject::DTI), mKiller(&MtObject::DTI), mCount(0), mFlag(0) {
        }
        virtual ~cCount();
        virtual void vf10(MtPropertyList* list);
        virtual const MtDTI* vf18();
        virtual const MtDTI* vf1C();

        // Whether type matches the class held in mKiller.
        bool FUN_005c8c68(const MtDTI& type, u32 flags);
        const char* FUN_00712e10() const;
        void FUN_005c8d9c(const char* name);
        const char* FUN_00712e1c() const;
        void FUN_005c8da8(const char* name);
        // The same for mDead.
        bool FUN_005c8ef8(const MtDTI& type, u32 flags);

        const MtDTI* mDead;
        const MtDTI* mKiller;
        u32 mCount;
        u8 mFlag; // bit 0: match subclasses of mDead, bit 1: of mKiller
    };

    class cDeath : public cCount {
        MT_CLASS(cDeath)

        virtual ~cDeath();
        virtual void vf10(MtPropertyList* list);
    };

    class cKill : public cCount {
        MT_CLASS(cKill)

        virtual ~cKill();
        virtual void vf10(MtPropertyList* list);
    };

    virtual ~cKillCount();
    virtual void vf10(MtPropertyList* list);

    cDeath mDeath;
    cKill mKill;
};

} // namespace mercs

#endif
