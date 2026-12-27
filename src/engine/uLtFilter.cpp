#include "engine/uFilter.h"

// The file's name is a guess: it fits the order of the static initialisers, which sets only limits on it.
uFilter::MyDTI uFilter::DTI("uFilter", dtiOf<cUnit>(), sizeof(uFilter), 0, 1, 0, 0);
