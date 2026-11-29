// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/XMLSerializer.h"

namespace Database {

void XMLSerializer::ClearPackageTagList() {
    m_packageTagList.clear();
}

}  // namespace Database
