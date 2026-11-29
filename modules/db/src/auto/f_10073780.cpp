// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/XMLSerializer.h"

namespace Database {

void XMLSerializer::AddTableToPackageTagList(const char* szTableName) {
    if (szTableName != 0) {
        m_packageTagList.push_back(std::string(szTableName));
    }
}

}  // namespace Database
