#ifndef ENGINE_U_CNS_GROUP_H
#define ENGINE_U_CNS_GROUP_H

#include "engine/uConstraint.h"

// Constraints that work on several joints: each group holds a list of joints and one constraint for each. The members'
// names are the property labels with m or mp in front.
class uCnsGroup : public uConstraint {
    MT_CLASS(uCnsGroup)

    class cGroup;
    class cCnsChild;

    // A joint of a group.
    class cNode : public MtObject {
        MT_CLASS(cNode)

        cNode();
        virtual void vf10(MtPropertyList* list);

        u32 mJointNo;
    };

    // Where a property's label lacks the m, the member's name adds it; the names that no property gives are ours.
    class cGroup : public MtObject {
        MT_CLASS(cGroup)

        cGroup(uCnsGroup* owner = 0);
        virtual ~cGroup();
        virtual void vf10(MtPropertyList* list);
        virtual void vf18(u32 pri);     // sets mPri of every child
        virtual s8 vf1C(bool notify);   // probably puts the children on their joints; false if a joint is missing
        virtual void vf20(bool notify); // probably takes them off
        virtual void vf24(u32 no, uModel::Joint* joint, uModel* model);
        virtual u32 vf28(u32 no);                        // the owner's vf48
        virtual uModel::Joint* vf2C(u32 no, u32 target); // the owner's vf4C
        virtual void vf30();
        virtual void vf34();         // the event "Depend Reset"
        virtual cNode* vf38(u32 no); // makes node no
        virtual void vf3C();
        virtual void vf40(u32 no, cNode* node);
        virtual cNode* vf44(u32 no);

        // The accessors of the length of the property "Nodes".
        u32 FUN_006aa33c();
        void FUN_006aa344(u32 num);
        // Makes a child for each node.
        void FUN_006aa88c();

        uCnsGroup* mpOwner;
        u32 unk08;
        u32 mNodeNum;
        cNode** mpNodes;
        cCnsChild* mpChildren;
        s8 unk18; // set while the children are on their joints
    };

    // The constraint on one node's joint; it asks its group for the work. The names of the members are ours.
    class cCnsChild : public uConstraint {
        MT_CLASS(cCnsChild)

        cCnsChild();
        virtual ~cCnsChild() {
        }
        MT_ARRAY_NEW
        MT_ARRAY_DELETE
        virtual void vf10(MtPropertyList* list);
        virtual void vf18();
        virtual void vf24();
        virtual void vf2C(cDraw* context);
        virtual u32 vf48();
        virtual uModel::Joint* vf4C(u32 no);
        virtual void vf54(uModel::Joint* joint, uModel* model);
        virtual void vf60(cResource* res) {
        } // removed from the vtable in the image
        virtual cResource* vf64() {
            return 0;
        } // removed from the vtable in the image

        cGroup* mpGroup;
        u32 mNodeNo;
    };

    uCnsGroup();
    virtual ~uCnsGroup();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* context);
    virtual u32 vf48();
    virtual uModel::Joint* vf4C(u32 no);
    virtual void vf50(u32 value);
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res);
    virtual cResource* vf64();
    virtual void vf7C();
    virtual cGroup* vf80(u32 no); // makes group no
    virtual void vf84();
    virtual void vf88() {
    } // removed from the vtable in the image
    virtual void vf8C() {
    } // removed from the vtable in the image

    // The accessors of the property "Groups".
    cGroup* FUN_006aae5c(u32 no);
    void FUN_006aae68(u32 no, cGroup* group);
    u32 FUN_006a9e10();
    void FUN_006a9e20(u32 num);

    u32 mGroupNum;
    cGroup** mpGroups;
    u8 unk70;
    u8 unk71;
};

#endif
