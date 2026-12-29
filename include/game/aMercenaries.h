#ifndef GAME_A_MERCENARIES_H
#define GAME_A_MERCENARIES_H

#include "game/aStageBase.h"

class cResource;

// The states that a stage of The Mercenaries runs.
extern const MtDTI* DAT_008ab7f0[];
// For each of aS0000 to aS00c0, what vf4C returns (its number, as text) and the path of its archive.
extern const char* DAT_008ab6f8[];
extern const char* DAT_008ab708[];
extern const char* DAT_008ab718[];
extern const char* DAT_008ab728[];
extern const char* DAT_008ab738[];
extern const char* DAT_008ab748[];
extern const char* DAT_008ab758[];
extern const char* DAT_008ab768[];
extern const char* DAT_008ab778[];
extern const char* DAT_008ab788[];
extern const char* DAT_008ab798[];
extern const char* DAT_008ab7a8[];
extern const char* DAT_008ab7b8[];

namespace mercs {

// The base of the stages of The Mercenaries.
class aMercenaries : public aStageBase {
    MT_CLASS(aMercenaries)

    aMercenaries();
    virtual ~aMercenaries();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf4C() const {
        return 0;
    }
    virtual s32 vf50() const { // probably the stage's number
        return 0;
    }

    cResource* unk1A4;
    u8 unk1A8;
    s32 unk1AC;
    s32 unk1B0;
};

class aS0000 : public aMercenaries {
    MT_CLASS(aS0000)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0010 : public aMercenaries {
    MT_CLASS(aS0010)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0020 : public aMercenaries {
    MT_CLASS(aS0020)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0030 : public aMercenaries {
    MT_CLASS(aS0030)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0040 : public aMercenaries {
    MT_CLASS(aS0040)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0050 : public aMercenaries {
    MT_CLASS(aS0050)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0060 : public aMercenaries {
    MT_CLASS(aS0060)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0070 : public aMercenaries {
    MT_CLASS(aS0070)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0080 : public aMercenaries {
    MT_CLASS(aS0080)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS0090 : public aMercenaries {
    MT_CLASS(aS0090)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS00a0 : public aMercenaries {
    MT_CLASS(aS00a0)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS00b0 : public aMercenaries {
    MT_CLASS(aS00b0)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

class aS00c0 : public aMercenaries {
    MT_CLASS(aS00c0)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
    virtual const char* vf4C() const;
    virtual s32 vf50() const;
};

} // namespace mercs

#endif
