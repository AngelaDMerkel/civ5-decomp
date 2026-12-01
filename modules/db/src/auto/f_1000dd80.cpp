// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/ResultsCache.h"
#include "Database/Results.h"
#include "Database/Connection.h"

namespace Database {

Results* ResultsCache::Prepare(const std::string& strKey, const char* szSQL, int iLength) {
    Results* pResults = new Results();
    if (m_db.Execute(*pResults, szSQL, iLength)) {
        stdext::hash_map<std::string, Results*, StringHashCompare_10002420>::iterator it = m_results.find(strKey);
        if (it != m_results.end()) {
            it->second->Reset();
            if (it->second != 0) {
                delete it->second;
            }
        }
        m_results[strKey] = pResults;
        return pResults;
    }
    if (pResults != 0) {
        delete pResults;
    }
    return 0;
}

}  // namespace Database
