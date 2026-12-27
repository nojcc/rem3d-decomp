#ifndef ENGINE_UNK00273E18_H
#define ENGINE_UNK00273E18_H

#include "engine/cAITaskJobPrim.h"

// A list of jobs, chained through the jobs.
class Unk00273e18 {
  public:
    void FUN_00273e18(cAITaskJobPrim* job); // not written; adds the job at the end

    char unk00[4];
    cAITaskJobPrim* mpFirst;
    cAITaskJobPrim* mpLast;
};

#endif
