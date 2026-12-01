#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"
#include "Database/Results.h"

// src: GUESS [0x10002c20] (confidence: high)
bool PrepareCommand_10002c20(Database::Command* pCmd, const char* szSQL, int iLength);

// src: GUESS (confidence: low)
class ResultsExt_10007bd0 {
public:
    // src: GUESS [0x10007bd0] (confidence: high)
    bool SetCommand(const Database::Command& cmd);
};

namespace Database {

// src: EXE [0x100039b0]
bool Connection::Execute(Results& kResults, const char* szSQL, int iLength) const {
    Command cmd = { this, 0 };
    if (PrepareCommand_10002c20(&cmd, szSQL, iLength)) {
        return reinterpret_cast<ResultsExt_10007bd0*>(&kResults)->SetCommand(cmd);
    }
    return false;
}

}  // namespace Database
