#ifndef GAME_A_CAPCOM_H
#define GAME_A_CAPCOM_H

#include "game/aStageBase.h"

// The path of the archive of each of aCap000 to aCap015.
extern const char* DAT_008ab5c8;
extern const char* DAT_008ab5d8;
extern const char* DAT_008ab5e8;
extern const char* DAT_008ab5f8;
extern const char* DAT_008ab608;
extern const char* DAT_008ab618;
extern const char* DAT_008ab628;
extern const char* DAT_008ab638;
extern const char* DAT_008ab648;
extern const char* DAT_008ab658;
extern const char* DAT_008ab668;
extern const char* DAT_008ab678;
extern const char* DAT_008ab688;
extern const char* DAT_008ab698;
extern const char* DAT_008ab6a8;
extern const char* DAT_008ab6b8;

namespace mercs {

// The base of the stages aCap000 to aCap015.
class aCapcom : public aStageBase {
    MT_CLASS(aCapcom)

    aCapcom();
    virtual ~aCapcom();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
};

class aCap000 : public aCapcom {
    MT_CLASS(aCap000)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap001 : public aCapcom {
    MT_CLASS(aCap001)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap002 : public aCapcom {
    MT_CLASS(aCap002)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap003 : public aCapcom {
    MT_CLASS(aCap003)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap004 : public aCapcom {
    MT_CLASS(aCap004)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap005 : public aCapcom {
    MT_CLASS(aCap005)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap006 : public aCapcom {
    MT_CLASS(aCap006)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap007 : public aCapcom {
    MT_CLASS(aCap007)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap008 : public aCapcom {
    MT_CLASS(aCap008)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap009 : public aCapcom {
    MT_CLASS(aCap009)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap010 : public aCapcom {
    MT_CLASS(aCap010)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap011 : public aCapcom {
    MT_CLASS(aCap011)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap012 : public aCapcom {
    MT_CLASS(aCap012)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap013 : public aCapcom {
    MT_CLASS(aCap013)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap014 : public aCapcom {
    MT_CLASS(aCap014)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

class aCap015 : public aCapcom {
    MT_CLASS(aCap015)

    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

} // namespace mercs

#endif
