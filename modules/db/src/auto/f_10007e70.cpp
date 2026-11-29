// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"

namespace Database {

int Results::ColumnPosition(const char* szColumn) {
    if (m_columnPositions.size() == 0) {
        HashColumnPositions();
    }
    stdext::hash_map<std::string, unsigned int, StringHashCompare_10007460>::iterator it;
    {
        std::string strColumn(szColumn);
        it = m_columnPositions.find(strColumn);
    }
    if (it != m_columnPositions.end()) {
        return it->second;
    }
    return -1;
}

}  // namespace Database
