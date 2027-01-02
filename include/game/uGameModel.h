#ifndef GAME_U_GAME_MODEL_H
#define GAME_U_GAME_MODEL_H

#include "engine/uModel.h"

class cResource;

namespace mercs {

// A resource a model loads: its class and its path. The names are ours.
struct Unk004e8b24Entry {
    const char* path;
    const MtDTI* dti;
};

// The resources a model loads. The names are ours.
struct Unk004e8b24List {
    Unk004e8b24List() : begin(0), end(0) {
    }
    template <u32 N> void set(const Unk004e8b24Entry (&entries)[N]) {
        begin = entries;
        end = entries + N;
    }
    // A table with a row for each playable character, and the class of one of them, whose ID holds the row's number.
    template <u32 M, u32 N> void setForCharacter(const Unk004e8b24Entry (&rows)[M][N], const MtDTI* dti) {
        set(rows[(dti->getID() & 0xf0) >> 4]);
    }
    const Unk004e8b24Entry* begin;
    const Unk004e8b24Entry* end;
};

class uGameModel : public uModel {
    MT_CLASS(uGameModel)

    virtual ~uGameModel();
    virtual void vf18();
    virtual Unk004e8b24List vf70() const; // none here
    // Gives the model resource no of the list; false if it has no use for it.
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf7C();
};

} // namespace mercs

#endif
