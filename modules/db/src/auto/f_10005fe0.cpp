// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

Connection::~Connection() {
    if (m_pDb != 0) {
        Close();
    }
    if (m_pLogger != 0) {
        delete m_pLogger;
    }
}

}  // namespace Database
