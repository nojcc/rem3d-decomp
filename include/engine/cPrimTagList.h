#ifndef ENGINE_C_PRIM_TAG_LIST_H
#define ENGINE_C_PRIM_TAG_LIST_H

#include "engine/cPrimObj.h"

// Probably a list of primitive drawing tags and their sort keys, with a stack of saved positions. The names of the
// nested types, of the inline helpers and of the unknown members are ours.
class cPrimTagList : public cPrimObj {
    MT_CLASS(cPrimTagList)

    enum Result {
        RESULT_OK = 0,
        RESULT_FULL = 9,      // probably: the stack is full
        RESULT_EMPTY = 10,    // probably: the stack is empty
        RESULT_NO_SPACE = 12, // probably: no room for more tags
    };

    // One tag, 32 bytes; only 28 are copied in.
    struct Tag {
        struct Head {
            union {
                u32 unk0; // the first word as a whole
                struct {
                    u32 unk0_0 : 26;
                    u32 unk0_26 : 4;
                    u32 unk0_30 : 1;
                    u32 unk0High : 1; // cleared on the way in
                } bits;
            };
            u32 unk4;

            // The words with the bit that is cleared on the way in. The name is ours.
            void set(const Head& head) {
                *this = head;
                bits.unk0High = 0;
            }
        };

        void set(const Tag& tag) {
            unk00 = tag.unk00;
            unk00.bits.unk0High = 0;
            unk08 = tag.unk08;
            unk0C = tag.unk0C;
            unk10 = tag.unk10;
            unk14 = tag.unk14;
            unk18 = tag.unk18;
        }

        Head unk00;
        u32 unk08; // probably the sort key
        u32 unk0C;
        u32 unk10;
        u32 unk14;
        u32 unk18;
        u32 unk1C;
    };

    // What the sort goes through.
    struct SortEntry {
        Tag* mpTag;
        u32 mKey;
    };

    // A saved position.
    struct Mark {
        Tag* unk0;
        SortEntry* unk4;
        u32 unk8; // the tags added since
        bool unkC;
    };

    void add(const Tag* tags, u32 count) {
        for (u32 i = 0; i < count; i++) {
            unk74->set(tags[i]);
            unk78->mpTag = unk74;
            unk78->mKey = unk74->unk08;
            unk74++;
            unk78++;
        }
    }

    void setMemory(Tag* tags, SortEntry* entries, u32 num) {
        unk68 = tags;
        unk6C = entries;
        mTagSize = num;
        FUN_001f05a0();
    }

    // The tags added since the last saved position, and their sort entries.
    u32 getMarkNum() const {
        return unk04[unk64 - 1].unk8;
    }
    SortEntry* getMarkEntry(u32 i) const {
        return i < unk04[unk64 - 1].unk8 ? &unk04[unk64 - 1].unk4[i] : 0;
    }

    cPrimTagList();
    virtual ~cPrimTagList() {
    }
    virtual void vf10(MtPropertyList* list);

    Result FUN_001f0438();                // back to the last saved position
    Result FUN_001f0480();                // saves the position
    Result FUN_001f04cc(const Tag* tags); // adds one tag
    void FUN_001f05a0();                  // empties the list

    Mark unk04[6];
    u32 unk64; // the number of saved positions
    Tag* unk68;
    SortEntry* unk6C;
    u32 unk70;
    Tag* unk74;
    SortEntry* unk78;
    u32 mTagSize;
    u32 unk80; // the number of tags
};

#endif
