// c5d-cflags: -/GL -/EHsc +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/XMLSerializer.h"
#include "Database/ResultsCache.h"

namespace Database {

bool XMLSerializer::Load(const wchar_t* wszFilename) {
    ResultsCache kCache(m_db);
    return Load(wszFilename, kCache);
}

}  // namespace Database
