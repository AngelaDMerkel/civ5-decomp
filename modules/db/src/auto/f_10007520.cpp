// c5d-cflags: -/GL -/EHsc
// Results::~Results is defined inline in Database/Results.h: the DLL inlines it into the
// array branch of the vector deleting destructor (0x10007670), which the compiler only
// does for an inline destructor. Being exported, its out-of-line copy is emitted here.
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
