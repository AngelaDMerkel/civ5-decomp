// c5d-cflags: -/GL -/EHsc +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/XMLSerializer.h"
#include "Database/ResultsCache.h"

namespace Database {

bool XMLSerializer::LoadFromMemory(const wchar_t* wszFilename, char* szMemory, unsigned int uiSize) {
    ResultsCache kCache(m_db);
    return LoadFromMemory(wszFilename, szMemory, uiSize, kCache);
}

}  // namespace Database
