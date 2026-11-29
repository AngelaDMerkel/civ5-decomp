// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/ResultsCache.h"

namespace Database {

ResultsCache::~ResultsCache() {
    Clear();
}

}  // namespace Database
