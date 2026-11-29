// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include <sstream>
#include "Database/XMLSerializer.h"

namespace Database {

void XMLSerializer::AddPackageTagColumn(std::stringstream* pColumns, std::list<std::string>& values,
    const char* szTableName, unsigned int uiTableNameLength) {
    if (m_packageTagList.size() == 0) {
        return;
    }
    for (std::list<std::string>::iterator it = m_packageTagList.begin();
         it != m_packageTagList.end(); ++it) {
        if (it->compare(0, it->size(), szTableName, uiTableNameLength) == 0) {
            std::ostream* pOut = pColumns;
            *pOut << ", 'PackageID'";
            values.push_back(m_strPackageTag);
            return;
        }
    }
}

}  // namespace Database
