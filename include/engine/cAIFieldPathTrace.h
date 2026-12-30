#ifndef ENGINE_C_AI_FIELD_PATH_TRACE_H
#define ENGINE_C_AI_FIELD_PATH_TRACE_H

#include "engine/cAIWayPathTrace.h"

// A walk along a path over a field.
class cAIFieldPathTrace : public cAIWayPathTrace {
    MT_CLASS(cAIFieldPathTrace)

    // A point of a walk over a field.
    class FieldTracePoint : public TracePoint {
        MT_CLASS(FieldTracePoint)

        FieldTracePoint() : unk20(false) {
        }
        virtual ~FieldTracePoint();

        bool unk20;
    };

    virtual ~cAIFieldPathTrace();
    virtual void vf18(cAITaskJobPrimList* list);

    // The jobs of the search.
    void FUN_00268544();
    void FUN_00268074();

    char unk1E0[0x10];
};

#endif
