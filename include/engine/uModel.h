#ifndef ENGINE_U_MODEL_H
#define ENGINE_U_MODEL_H

#include "engine/MtPropertyList.h"
#include "engine/MtMatrix.h"
#include "engine/MtQuaternion.h"
#include "engine/uBaseModel.h"

// A model in the world. Of its members only the joints are declared so far.
class uModel : public uBaseModel {
    MT_CLASS(uModel)

    class Joint : public MtObject {
        MT_CLASS(Joint)

        Joint();
        virtual ~Joint() {
            unk9C = 0;
        }
        virtual void vf10(MtPropertyList* list);

        Joint* FUN_00643918();         // the joint numbered mParent
        void FUN_00643948(u32 parent); // sets mParent
        void setSymmetry(u32 symmetry);
        void setNo(u32 no);
        void setAttr(u32 attr);
        void setType(u32 type);
        void FUN_00643974(const MtVector3& scale);
        u32 getChildNum() const {
            return mChildNum;
        }
        MtMatrix FUN_00719cbc() const; // the matrix of mQuat and mTrans
        u32 FUN_00719d9c() const {     // mParent
            return mParent;
        }
        u32 getSymmetry() const {
            return mSymmetry;
        }
        u32 getNo() const {
            return mNo;
        }
        u32 getAttr() const {
            return mAttr;
        }
        u32 getType() const {
            return mType;
        }

        char unk04[0x44];
        MtVector3 mOffset;
        MtQuaternion mQuat;
        MtVector3 mScale;
        MtVector3 mTrans;
        void* mpConstraint;
        f32 mLength;
        u32 mDepth;
        u32 mAttr : 8;
        u32 mParent : 8; // 255 for none
        u32 mType : 8;
        u32 mNo : 8;
        u32 mSymmetry : 8;
        u32 mChildNum : 8;
        u32 unk98_16 : 1;
        uModel* unk9C; // probably the model the joint belongs to
    };

    char unk238[0x25c - 0x238];
    Joint* unk25C; // the joints
    char unk260[0xca0 - 0x260];
};

#endif
