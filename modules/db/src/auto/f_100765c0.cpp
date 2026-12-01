// c5d-cflags: -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/XMLSerializer.h"
#include "Database/Connection.h"

// src: GUESS (confidence: high) [0x10001b20]
int Sprintf512_10001b20(char* dst, const char* fmt, ...);

namespace Database {

bool XMLSerializer::Load(const wchar_t* wszFilename, ResultsCache& kCache) {
    unsigned int uiSize = 0;
    if (!ReadFileToBuffer(wszFilename, (void**)&m_pkFileBuffer, &m_lenFileBuffer, &uiSize)) {
        Sprintf512_10001b20(m_szErrorMessage, "Database::XMLSerializer (%s): %s", m_szCurrentFileName,
            "Cannot load file into memory.");
        m_db.LogError(m_szErrorMessage);
        return false;
    }
    return LoadFromMemory(wszFilename, m_pkFileBuffer, uiSize, kCache);
}

}  // namespace Database
