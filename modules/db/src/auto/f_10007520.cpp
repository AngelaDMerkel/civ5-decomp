// c5d-cflags: -/GL -/EHsc
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"

// src: GUESS (confidence: low)
struct Command_10002ce0;
// src: GUESS 0x10002ce0 (confidence: high)
void FinalizeCommand_10002ce0(Command_10002ce0* cmd);
// src: GUESS (confidence: low)
void Free_1000ecc0(void* p);

namespace Database {

Results::~Results() {
    if (m_Command.stmt != 0) {
        FinalizeCommand_10002ce0(reinterpret_cast<Command_10002ce0*>(&m_Command));
    }
    if (m_szColumns != 0) {
        Free_1000ecc0((void*)m_szColumns);
    }
    m_szColumns = 0;
}

}  // namespace Database
