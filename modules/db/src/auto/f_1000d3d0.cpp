// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/ResultsCache.h"
#include "Database/Results.h"

namespace Database {

Results* ResultsCache::Get(const std::string& strKey) {
    stdext::hash_map<std::string, Results*, StringHashCompare_10002420>::iterator it = m_results.find(strKey);
    if (it != m_results.end()) {
        it->second->Reset();
        return it->second;
    }
    return 0;
}

}  // namespace Database
