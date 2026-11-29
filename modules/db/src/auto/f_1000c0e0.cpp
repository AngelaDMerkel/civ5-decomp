// c5d-cflags: -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/ResultsCache.h"
#include "Database/Connection.h"

namespace Database {

const char* ResultsCache::ErrorMessage() const {
    return m_db.ErrorMessage();
}

}  // namespace Database
