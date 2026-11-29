// Database::SingleResult: Results that stop after the first row.
// c5d-vtable: 0x10078a34
#pragma once
#include "Results.h"

namespace Database {

// src: EXE
class SingleResult : public Results {
public:
    // src: EXE [0x10007e20]
    CVGAMEDATABASE_API SingleResult(const char* szColumns = 0);
};

}  // namespace Database
