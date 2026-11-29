// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/ResultsCache.h"

namespace Database {

ResultsCache::ResultsCache(Database::Connection& db) : m_db(db) {
}

}  // namespace Database
