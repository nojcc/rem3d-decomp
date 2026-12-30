#ifndef ENGINE_R_SOUND_ATTRIBUTE_SE_H
#define ENGINE_R_SOUND_ATTRIBUTE_SE_H

#include "engine/cResource.h"

// The sound requests that go with attributes, probably of surfaces and objects.
class rSoundAttributeSe : public cResource {
    MT_CLASS(rSoundAttributeSe)

    // The requests of one attribute.
    class cSoundAttributeSeData : public MtObject {
        MT_CLASS(cSoundAttributeSeData)
        MT_ARRAY_NEW
        MT_ARRAY_DELETE

        cSoundAttributeSeData();
        virtual ~cSoundAttributeSeData() {
            releaseResource(mpReqResource);
        }
        virtual void vf10(MtPropertyList* list);
        // Copies the other's numbers and resource.
        virtual void vf18(const cSoundAttributeSeData* source);

        char unk04[0xc];
        // The names are the property names.
        u32 mSeReqID_00;
        u32 mSeReqID_01;
        u32 mSeReqID_02;
        u32 mSeReqID_03;
        u32 mSeReqID_04;
        u32 mSeReqID_05;
        u32 mSeReqID_06;
        u32 mSeReqID_07;
        u32 mSeReqID_08;
        u32 mSeReqID_09;
        u32 mSeReqID_10;
        u32 mSeReqID_11;
        u32 mSeReqID_12;
        u32 mSeReqID_13;
        u32 mSeReqID_14;
        u32 mSeReqID_15;
        cResource* mpReqResource;
        u32 unk54;
    };

    // The version of the file. The name is ours.
    static const u32 VERSION = 1;

    rSoundAttributeSe() {
        mAttributeSeDataNum = 0;
        mpAttributeSeData = 0;
        mAttr = 16;
    }
    virtual ~rSoundAttributeSe() {
        releaseData();
    }
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "ase";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    // Three more slots the class adds, removed too.
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();

    // The accessors of the property mpAttributeSeData.
    cSoundAttributeSeData* FUN_0026aa90(s32 index);
    void FUN_0026b0d8(cSoundAttributeSeData* value, s32 index);
    s32 FUN_0026b0d0();
    bool FUN_0026b010(u32 num);

    u32 FUN_0026b0fc(s32 index, u32 no); // one of the numbers of an attribute, or 0
    cResource* FUN_0026b1f0(s32 index);  // the resource of an attribute, or 0

    // Whether there is no attribute at index. The name is ours.
    bool isOutOfRange(s32 index) const {
        return !mpAttributeSeData || mAttributeSeDataNum <= index;
    }

    // Frees the attributes. The name is ours.
    void releaseData() {
        if (mpAttributeSeData) {
            delete[] mpAttributeSeData;
            mpAttributeSeData = 0;
        }
    }

    s32 mAttributeSeDataNum;
    cSoundAttributeSeData* mpAttributeSeData;
};

// The same, loaded from an XML file.
class rSoundAttributeSeXml : public rSoundAttributeSe {
    MT_CLASS(rSoundAttributeSeXml)

    rSoundAttributeSeXml() {
        mAttr = 11;
    }
    virtual const char* vf1C() const {
        return "ase.xml";
    }
    virtual bool vf2C(MtStream& stream);
};

#endif
