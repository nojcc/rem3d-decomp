#include "engine/sGUI.h"
#include "engine/Language.h"
#include "engine/MtMath.h"
#include "engine/MtMatrix.h"
#include "engine/cGUIInstMessage.h"
#include "engine/MtPropertyList.h"
#include "engine/nDrawBuffer.h"
#include "engine/sLtRender.h"

#include <math.h>
#include <string.h>

MT_NEW_INSTANCE(sGUI)

sGUI::MyDTI sGUI::DTI("sGUI", dtiOf<cSystem>(), sizeof(sGUI));

sGUI* sGUI::mpInstance;

void sGUI::FUN_004716b4(cResource* font) {
    releaseResource(mpIconFont);
    mpIconFont = font;
    if (mpIconFont) {
        mpIconFont->FUN_00697924();
    }
}

// 004716f0. 6 words differ: info and the zero the pointers are cleared with use each other's register.
#ifdef NON_MATCHING
void sGUI::FUN_004716f0(rGUIIconInfo* info) {
    release(mpIcon);
    release(mpIconName);
    if (info) {
        info->FUN_001f4518(&mpIcon, &mpIconName, DTI.getAllocator());
    }
}
#endif

void sGUI::FUN_00471770(rGUIFont* font) {
    releaseResource(mpRubyFont);
    mpRubyFont = font;
    if (mpRubyFont) {
        mpRubyFont->FUN_00697924();
    }
}

u32 sGUI::FUN_004717ac() {
    u32 no = 0xffff;
    if (mFreePolygon > 0) {
        FUN_0064eee4();
        no = mpFreePolygon[mFreePolygon--];
        FUN_0064ef7c();
    }
    return no;
}

inline void sGUI::freeNode(cGUITextNode* node) {
    if (node->mType == cGUITextNode::TYPE_DATA) {
        vf3C(node->unk18);
    } else if (node->mType == cGUITextNode::TYPE_POLYGON_A || node->mType == cGUITextNode::TYPE_POLYGON_B) {
        u32 no = node->mPolygon;
        if (no < mPolygonCount * 4) {
            FUN_0064eee4();
            mpFreePolygon[++mFreePolygon] = no;
            FUN_0064ef7c();
        }
    }
    FUN_0064eee4();
    mpFreeNode[mFreeNodeNum++] = node;
    FUN_0064ef7c();
}

void sGUI::FUN_004717f8(cGUITextNode** text) {
    while (*text) {
        cGUITextNode* node = *text;
        cGUITextNode* next = node->mpNext;
        freeNode(node);
        *text = next;
    }
}

// 004718bc. 2 words differ: the original calls the last unlock and returns; here it is a tail call.
#ifdef NON_MATCHING
void sGUI::FUN_004718bc(cGUITextNode* node) {
    freeNode(node);
}
#endif

void sGUI::FUN_00471960(u32 num) {
}

void sGUI::FUN_00471964(u32 value) {
    mLowerView = value;
}

void sGUI::FUN_0047196c(f32 ratio) {
    mRubyRatio = ratio;
}

void sGUI::FUN_00471974(u32 value) {
    mUpperView = value;
}

cGUIFontFilter* sGUI::FUN_0047197c(u32 id) {
    if (unk44) {
        return unk44->FUN_006f03d0(id);
    }
    return 0;
}

void sGUI::FUN_00471990(s32 language) {
    if (language < Language::NUM) {
        mLanguage = language;
    }
}

s32 sGUI::vf44(const char* name) {
    return vf48(name, mpIcon);
}

s32 sGUI::vf48(const char* name, const rGUIIconInfo::Entry* list) {
    if (list) {
        for (; list->mpName; list++) {
            if (!strcmp(list->mpName, name)) {
                return list->mValue;
            }
        }
    }
    return -1;
}

void sGUI::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Language", MtProperty::TYPE_U32, &sGUI::FUN_006f06f8, &sGUI::FUN_00471990));
    list->FUN_002234b8(MtProperty(this, "IconFont", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&sGUI::FUN_006f06bc),
                                  reinterpret_cast<MtProperty::SetResource>(&sGUI::FUN_004716b4)));
    list->FUN_002234b8(MtProperty(this, "Font", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "FontSlot", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&sGUI::FUN_00472344),
                                  reinterpret_cast<MtProperty::SetResource>(&sGUI::FUN_00472380),
                                  MtProperty::ATTR_ARRAY, reinterpret_cast<MtProperty::Func>(&sGUI::FUN_006f06cc),
                                  reinterpret_cast<MtProperty::Func>(&sGUI::FUN_00471960)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Ruby", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "RubyFont", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&sGUI::FUN_006f06c4),
                                  reinterpret_cast<MtProperty::SetResource>(&sGUI::FUN_00471770)));
    list->FUN_002234b8(
        MtProperty(this, "RubyLineSpace", MtProperty::TYPE_S32, &sGUI::FUN_006f0708, &sGUI::FUN_004720ec));
    list->FUN_002234b8(MtProperty(this, "RubyRatio", MtProperty::TYPE_F32, &sGUI::FUN_006f06e4, &sGUI::FUN_0047196c));
    list->FUN_002234b8(MtProperty(this, "EnableRubySpace", &mEnableRubySpace));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "UpperView", MtProperty::TYPE_U32, &sGUI::FUN_006f06ec, &sGUI::FUN_00471974));
    list->FUN_002234b8(MtProperty(this, "LowerView", MtProperty::TYPE_U32, &sGUI::FUN_006f06d4, &sGUI::FUN_00471964));
    list->FUN_002234b8(
        MtProperty(this, "LowerViewOffset", MtProperty::TYPE_POINT, &sGUI::FUN_006f0710, &sGUI::FUN_004721bc));
    list->FUN_002234b8(MtProperty(this, "Vertex", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "PolygonCount", MtProperty::TYPE_U32, &sGUI::FUN_006f0700, &sGUI::FUN_004720e4,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "UsePolygonCount", MtProperty::TYPE_U32, &sGUI::FUN_006f0720,
                                  &sGUI::FUN_004721cc, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void sGUI::FUN_004720e4(u32 num) {
}

void sGUI::vf40() {
}

void sGUI::FUN_004720ec(s32 space) {
    mRubyLineSpace = space;
}

cGUITextNode* sGUI::FUN_004720f4(u32 num) {
    if (mFreeNodeNum < num) {
        return 0;
    }
    FUN_0064eee4();
    cGUITextNode* head = 0;
    cGUITextNode* last = 0;
    for (u32 i = 0; i < num; i++) {
        if (i == 0) {
            head = last = mpFreeNode[--mFreeNodeNum];
        } else {
            last->mpNext = mpFreeNode[--mFreeNodeNum];
            last = last->mpNext;
        }
        memset(last, 0, sizeof(cGUITextNode));
    }
    FUN_0064ef7c();
    return head;
}

void sGUI::vf3C(cGUITextData* data) {
    vf50(data);
}

void sGUI::FUN_004721bc(const MtPoint& offset) {
    mLowerViewOffset = offset;
}

void sGUI::FUN_004721cc(u32 num) {
}

void sGUI::FUN_004721d0(char* dst, const char* src) {
    char path[264];
    strcpy(path, src);
    FUN_00125cd0(path);
    strcpy(dst, src);
    char delimiters[] = "\\_-.0123456789";
    for (char* token = strtok(path, delimiters); token; token = strtok(0, delimiters)) {
        for (u32 i = 0; i < Language::NUM; i++) {
            if (!strcmp(token, Language::FUN_0046bed0(static_cast<s8>(i)))) {
                u32 offset = token - path;
                const char* name = Language::FUN_0046bed0(mLanguage);
                if (name) {
                    for (u32 j = 0; j < 3; j++) {
                        dst[offset + j] = name[j];
                    }
                }
                return;
            }
        }
    }
}

void sGUI::vf1C() {
}

// 1 word differs: the original has mov r0, r0 where ours branches to unlock: probably a tail call whose branch the
// linker left out.
#ifdef NON_MATCHING
void sGUI::vf34() {
    mpVertexBuffer[mBufferNo]->FUN_005f96fc(-1);
}
#endif

// 004722d4. 9 words differ: the original reads mBufferNo and loads the 1 of the new number before the renderer; ours
// does after.
#ifdef NON_MATCHING
void sGUI::vf2C() {
    sLtRender* render = sLtRender::getInstance();
    if (!render->FUN_0071ff18() || render->mFrameCount % (render->mRenderSkipFrame + 1) == 0) {
        mBufferNo = ~mBufferNo & 1;
    }
    mpVertex = mpVertexBuffer[mBufferNo]->FUN_005f9690(1);
}
#endif

void sGUI::vf18() {
}

rGUIFont* sGUI::FUN_00472344(u32 no) {
    return no < FONT_NUM ? mpFonts[no] : 0;
}

void sGUI::vf50(void* p) {
    operator delete(p);
}

// The release is written out: releaseResource makes it a word longer.
void sGUI::FUN_00472380(rGUIFont* font, u32 no) {
    if (no < FONT_NUM) {
        if (mpFonts[no]) {
            mpFonts[no]->FUN_00697960();
            mpFonts[no] = 0;
        }
        mpFonts[no] = font;
        if (mpFonts[no]) {
            mpFonts[no]->FUN_00697924();
        }
    }
}

// 004723c4. 37 words differ. The original has 13 words of mov r0, r0 and nop after the loop over the fonts, probably
// removed calls, and builds the offset of the lower view in another register; ours loads the angle earlier.
#ifdef NON_MATCHING
sGUI::sGUI(u32 textNodeNum, u32 polygonNum)
    : mLanguage(0), mRubyLineSpace(0), mRubyRatio(0.5f), mpRubyFont(0), unk44(0), mpIconFont(0), mpIcon(0),
      mpIconName(0) {
    mUpperView = 0;
    mLowerView = 1;
    mLowerViewOffset.x = -40;
    mLowerViewOffset.y = -360;
    mBufferNo = 0;
    unk10 = true;
    mpInstance = this;
    mNodeNum = textNodeNum;
    mFreeNodeNum = textNodeNum;
    mpNode = allocArray<cGUITextNode>(DTI, textNodeNum);
    mpFreeNode = allocArray<cGUITextNode*>(DTI, textNodeNum);
    for (u32 i = 0; i < mNodeNum; i++) {
        mpFreeNode[i] = &mpNode[i];
    }
    for (u32 i = 0; i < FONT_NUM; i++) {
        mpFonts[i] = 0;
    }
    mEnableRubySpace = 1;

    f32 angle = 90.0f * MT_DEG_TO_RAD;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    DAT_00917548.v[0].x = c;
    DAT_00917548.v[0].y = s;
    DAT_00917548.v[0].z = 0.0f;
    DAT_00917548.v[0].w = 0.0f;
    DAT_00917548.v[1].x = -s;
    DAT_00917548.v[1].y = c;
    DAT_00917548.v[1].z = 0.0f;
    DAT_00917548.v[1].w = 0.0f;
    DAT_00917548.v[2].x = 0.0f;
    DAT_00917548.v[2].y = 0.0f;
    DAT_00917548.v[2].z = 1.0f;
    DAT_00917548.v[2].w = 0.0f;
    DAT_00917548.v[3].x = 0.0f;
    DAT_00917548.v[3].y = 0.0f;
    DAT_00917548.v[3].z = 0.0f;
    DAT_00917548.v[3].w = 1.0f;

    if (polygonNum >= 0x10000) {
        polygonNum = 0xffff;
    }
    unk78 = polygonNum * 52;
    mFreePolygon = polygonNum - 1;
    mpFreePolygon = allocArray<u16>(DTI, polygonNum);
    for (u32 i = 0; i < 2; i++) {
        mpVertexBuffer[i] = new (16) nDraw::VertexBuffer(unk78, 1, 1);
    }
    mPolygonCount = 0;
    for (s32 i = polygonNum - 1; i >= 0; i--) {
        mpFreePolygon[mPolygonCount++] = i;
    }
}
#endif

// The releases are written out: releaseResource makes the loop a word longer, and release() makes each of the last
// four two words shorter.
sGUI::~sGUI() {
    for (u32 i = 0; i < FONT_NUM; i++) {
        if (mpFonts[i]) {
            mpFonts[i]->FUN_00697960();
            mpFonts[i] = 0;
        }
    }
    releaseResource(mpRubyFont);
    releaseResource(mpIconFont);
    releaseResource(unk44);
    for (u32 i = 0; i < 2; i++) {
        if (mpVertexBuffer[i]) {
            mpVertexBuffer[i]->FUN_006024dc();
            mpVertexBuffer[i] = 0;
        }
    }
    operator delete(mpFreePolygon);
    if (mpNode) {
        operator delete(mpNode);
        mpNode = 0;
    }
    if (mpFreeNode) {
        operator delete(mpFreeNode);
        mpFreeNode = 0;
    }
    if (mpIcon) {
        operator delete(mpIcon);
        mpIcon = 0;
    }
    if (mpIconName) {
        operator delete(mpIconName);
        mpIconName = 0;
    }
    mpInstance = 0;
}
