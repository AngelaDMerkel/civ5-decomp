// c5d-cflags: -/GL -/EHsc
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/SingleResult.h"

namespace Database {

SingleResult::SingleResult(const char* szColumns) : Results(szColumns) {
    m_bSingleQuery = true;
}

}  // namespace Database
