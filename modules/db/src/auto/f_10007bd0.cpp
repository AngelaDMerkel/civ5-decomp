// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"

// src: GUESS (confidence: low)
struct Command_10002ce0;
// src: GUESS 0x10002ce0 (confidence: high)
void FinalizeCommand_10002ce0(Command_10002ce0* cmd);

namespace Database {

bool Results::SetCommand(const Command& cmd) {
    if (m_Command.stmt != 0) {
        FinalizeCommand_10002ce0(reinterpret_cast<Command_10002ce0*>(&m_Command));
    }
    m_Command = cmd;
    m_columnPositions.clear();
    if (m_bSingleQuery) {
        return Step();
    }
    return true;
}

}  // namespace Database
