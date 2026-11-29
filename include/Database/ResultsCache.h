// Database::ResultsCache: prepared statements kept per SQL string, all on one connection.
// Layout from the DLL's code (offsets below); names follow the SDK.
#pragma once
#include "DatabaseAPI.h"
#include <string>
#include <hash_map>
#include "StringHashCompare_10002420.h"

namespace Database {

class Connection;
class Results;

class ResultsCache {
public:
    // src: EXE [0x1000dcc0]
    CVGAMEDATABASE_API ResultsCache(Database::Connection& db);
    // src: EXE [0x1000dcf0]
    CVGAMEDATABASE_API ~ResultsCache();

    CVGAMEDATABASE_API Connection& Connection();
    // src: EXE [0x1000db30]
    CVGAMEDATABASE_API void Clear();
    // src: EXE [0x1000dd30]
    CVGAMEDATABASE_API void Clear(const std::string& strKey);
    // src: EXE [0x1000d3d0]
    CVGAMEDATABASE_API Results* Get(const std::string& strKey);
    // src: EXE [0x1000dd80]
    CVGAMEDATABASE_API Results* Prepare(const std::string& strKey, const char* szSQL, int iLength);
    // src: EXE [0x1000c0e0]
    CVGAMEDATABASE_API const char* ErrorMessage() const;

private:
    Database::Connection& m_db;                        // +0
    // src: GUESS (confidence: high)
    stdext::hash_map<std::string, Results*, StringHashCompare_10002420> m_results; // +4
};

}  // namespace Database
