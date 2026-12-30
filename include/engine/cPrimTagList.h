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
                    u32 mKind : 5; // the primitive
                    u32 mBlendState : 11;
                    u32 mTexture : 10; // the number cPrimTexHandle gave it
                    u32 mIntensity : 4;
                    u32 unk0_30 : 1;
                    u32 unk0High : 1; // cleared on the way in
                } bits;
            };
            union {
                u32 unk4; // the second word as a whole
                struct {
                    u32 unk4_0 : 13;
                    u32 mFlipU : 1;
                    u32 mFlipV : 1;
                    u32 mFlipDiagonal : 1;
                    u32 unk4_16 : 6;
                    u32 unk4_22 : 1; // probably tells the form of the vertices
                    u32 unk4_23 : 9;
                } bits4;
            };

            // The names of these accessors are ours.
            bool isPointSampling() const {
                return (unk4 & 4) >> 2;
            }
            void setPointSampling(bool value) {
                if (value) {
                    unk4 |= 4;
                } else {
                    unk4 &= ~4;
                }
            }
            bool isDepthTest() const {
                return !(unk4 & 8);
            }
            void setDepthTest(bool value) {
                if (value) {
                    unk4 &= ~8;
                } else {
                    unk4 |= 8;
                }
            }
            bool isDepthWrite() const {
                return (unk4 & 16) >> 4;
            }
            void setDepthWrite(bool value) {
                if (value) {
                    unk4 |= 16;
                } else {
                    unk4 &= ~16;
                }
            }

            // The words with the bit that is cleared on the way in. The name is ours.
            void set(const Head& head) {
                *this = head;
                bits.unk0High = 0;
            }
        };

        // What the tags are sorted by.
        struct Key {
            u32 mPriority : 12;
            u32 mDepth : 15;
            u32 mType : 5;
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
        union {
            u32 unk08; // probably the sort key
            Key mKey;
        };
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

        SortEntry& operator=(const SortEntry& entry) {
            mpTag = entry.mpTag;
            mKey = entry.mKey;
            return *this;
        }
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

    Result FUN_001f0438();                 // back to the last saved position
    Result FUN_001f0480();                 // saves the position
    Result FUN_001f04cc(const Tag* tags) { // adds one tag
        if (unk80 + 1 <= mTagSize) {
            Mark& mark = unk04[unk64 - 1];
            add(tags, 1);
            unk80++;
            mark.unk8++;
            return RESULT_OK;
        }
        return RESULT_NO_SPACE;
    }
    void FUN_001f05a0(); // empties the list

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
