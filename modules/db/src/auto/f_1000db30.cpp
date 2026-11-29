// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/ResultsCache.h"
#include "Database/Results.h"

namespace Database {

void ResultsCache::Clear() {
    for (stdext::hash_map<std::string, Results*>::iterator it = m_results.begin();
         it != m_results.end(); ++it) {
        delete it->second;
    }
    m_results.clear();
}

}  // namespace Database
