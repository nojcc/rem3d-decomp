#ifndef DEMO_C_KILL_COUNT_H
#define DEMO_C_KILL_COUNT_H

#include "engine/MtArray.h"
#include "engine/MtPropertyList.h"

namespace app {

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

        void clear() { // the name is ours
            mCount = 0;
        }
        // Whether type matches the class held in mKiller.
        bool FUN_004478b4(const MtDTI& type, u32 flags);
        const char* FUN_006ecf84() const;
        void FUN_004479e8(const char* name);
        const char* FUN_006ecf90() const;
        void FUN_004479f4(const char* name);
        // The same for mDead.
        bool FUN_00447b44(const MtDTI& type, u32 flags);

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

    cKillCount();
    virtual ~cKillCount();
    virtual void vf10(MtPropertyList* list);

    // Counts a death of dead by killer in every entry that matches.
    void FUN_0044777c(const MtDTI& dead, const MtDTI& killer);
    // Sets every count to 0.
    void FUN_00447844();
    // The count of the first entry that matches, or 0. Only classes whose ID starts with 8 are looked up by killer,
    // and only others without one.
    u32 FUN_006ed080(const MtDTI& dead, const MtDTI& killer, u32 flags) const;
    u32 FUN_006ed120(const MtDTI& dead, u32 flags) const;

    MtArray mDeath; // of cDeath
    MtArray mKill;  // of cKill
};

} // namespace app

#endif
