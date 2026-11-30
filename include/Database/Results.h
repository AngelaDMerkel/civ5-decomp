// Database::Results: the rows of one prepared SQLite statement, read by column name or
// index. Layout from the DLL's code (offsets below); names follow the SDK.
#pragma once
#include "DatabaseAPI.h"
#include <string>
#include <hash_map>

// The hash traits of Results' column-position map: a type of its own, so its _Hash
// members are separate functions from Connection's string-to-unsigned map.
// src: GUESS (confidence: low)
struct StringHashCompare_10007460 : public stdext::hash_compare<std::string, std::less<std::string> > {
};

namespace Database { struct Command; }
// src: GUESS 0x10002ce0 (confidence: high)
void FinalizeCommand_10002ce0(Database::Command* pCmd);
// src: GUESS 0x1000ecc0 (confidence: low)
void Free_1000ecc0(void* p);

namespace Database {

// src: EXE [0x10006a40]
enum ColumnTypes {
    CT_INTEGER = 1,
    CT_FLOAT = 2,
    CT_TEXT = 3,
    CT_BLOB = 4,
    CT_NONE = 5,
    CT_BOOL = 6
};

// The connection a statement was prepared on, and the statement.
struct Command {
    const Connection* connection;      // +0
    sqlite3_stmt* stmt;                // +4
};

// The command a Results object owns: starts out empty (the constructors zero it before
// anything else) and takes a prepared Command by assignment.
// src: GUESS (confidence: low)
struct OwnedCommand : public Command {
    OwnedCommand() { connection = 0; stmt = 0; }
    OwnedCommand& operator=(const Command& kOther) { Command::operator=(kOther); return *this; }
};

class Results {
public:
    // src: EXE [0x10006d60]
    CVGAMEDATABASE_API static void* operator new(unsigned int uiSize);
    // src: EXE [0x10006d70]
    CVGAMEDATABASE_API static void operator delete(void* pMem) { free(pMem); }
    // src: EXE [0x10007cd0]
    CVGAMEDATABASE_API Results(const char* szColumns = 0);
    // src: EXE [0x10007af0]
    CVGAMEDATABASE_API Results(const Results& kOther);
    // src: EXE [0x10007520]
#ifdef CVGAMEDATABASE_BUILD
    // Inline in the DLL: its vector deleting destructor (0x10007670) inlines it.
    CVGAMEDATABASE_API virtual ~Results()
    {
        if (m_Command.stmt != 0) {
            FinalizeCommand_10002ce0(&m_Command);
        }
        if (m_szColumns != 0) {
            Free_1000ecc0((void*)m_szColumns);
        }
        m_szColumns = 0;
    }
#else
    CVGAMEDATABASE_API virtual ~Results();
#endif
    // src: EXE [0x100066f0]
    CVGAMEDATABASE_API virtual const char* GetColumns() const;

    // src: EXE [0x10006700]
    CVGAMEDATABASE_API void SetColumns(const char* szColumns);
    // src: EXE [0x10006740]
    CVGAMEDATABASE_API bool Reset();
    // src: EXE
    CVGAMEDATABASE_API bool Step();
    // src: EXE [0x10006770]
    CVGAMEDATABASE_API bool TryReset();
    // src: EXE [0x10006ea0]
    CVGAMEDATABASE_API bool Execute();
    // src: EXE [0x10006f30]
    CVGAMEDATABASE_API bool TryExecute();
    // src: EXE
    CVGAMEDATABASE_API void Release();
    // src: EXE [0x100067d0]
    CVGAMEDATABASE_API bool Bind(int iColumn, const char* szValue, int iLength, bool bStatic);
    // src: EXE [0x10006830]
    CVGAMEDATABASE_API bool Bind(int iColumn, const char* szValue, bool bStatic);
    // src: EXE [0x10006880]
    CVGAMEDATABASE_API bool Bind(int iColumn, const wchar_t* wszValue, int iLength, bool bStatic);
    // src: EXE [0x100068e0]
    CVGAMEDATABASE_API bool Bind(int iColumn, const wchar_t* wszValue, bool bStatic);
    // src: EXE [0x10006930]
    CVGAMEDATABASE_API bool Bind(int iColumn, double dValue);
    // src: EXE [0x10006960]
    CVGAMEDATABASE_API bool Bind(int iColumn, float fValue);
    // src: EXE [0x10006990]
    CVGAMEDATABASE_API bool Bind(int iColumn, int iValue);
    // src: EXE [0x100069b0]
    CVGAMEDATABASE_API bool Bind(int iColumn, __int64 iValue);
    // src: EXE [0x100069e0]
    CVGAMEDATABASE_API bool BindNULL(int iColumn);
    // src: EXE [0x10006a00]
    CVGAMEDATABASE_API int ColumnCount() const;
    // src: EXE [0x10006a20]
    CVGAMEDATABASE_API const char* ColumnName(int iColumn);
    CVGAMEDATABASE_API int ColumnPosition(const char* szColumn);
    // src: EXE [0x10006a40]
    CVGAMEDATABASE_API ColumnTypes ColumnType(int iColumn);
    // src: EXE [0x10007060]
    CVGAMEDATABASE_API const char* ColumnTypeName(int iColumn);

    // src: EXE [0x10006ac0]
    CVGAMEDATABASE_API const char* GetText(int iColumn);
    // src: EXE [0x10006ae0]
    CVGAMEDATABASE_API const wchar_t* GetText16(int iColumn);
    // src: EXE [0x10006b00]
    CVGAMEDATABASE_API int GetInt(int iColumn);
    // src: EXE [0x10006b20]
    CVGAMEDATABASE_API __int64 GetInt64(int iColumn);
    // src: EXE [0x10006b40]
    CVGAMEDATABASE_API float GetFloat(int iColumn);
    // src: EXE [0x10006b70]
    CVGAMEDATABASE_API double GetDouble(int iColumn);
    // src: EXE [0x100070c0]
    CVGAMEDATABASE_API bool GetBool(int iColumn);
    // src: EXE [0x10006ba0]
    CVGAMEDATABASE_API void GetValue(int iColumn, bool& bValue);
    // src: EXE [0x10006be0]
    CVGAMEDATABASE_API void GetValue(int iColumn, int& iValue);
    // src: EXE [0x10006c10]
    CVGAMEDATABASE_API void GetValue(int iColumn, __int64& iValue);
    // src: EXE [0x10006c50]
    CVGAMEDATABASE_API void GetValue(int iColumn, float& fValue);
    // src: EXE [0x10006c90]
    CVGAMEDATABASE_API void GetValue(int iColumn, double& dValue);
    // src: EXE [0x10006ce0]
    CVGAMEDATABASE_API void GetValue(int iColumn, const char*& szValue);
    // src: EXE [0x10006d10]
    CVGAMEDATABASE_API void GetValue(int iColumn, const wchar_t*& wszValue);

    CVGAMEDATABASE_API const char* GetText(const char* szColumn);
    // src: EXE [0x10007f00]
    CVGAMEDATABASE_API const wchar_t* GetText16(const char* szColumn);
    CVGAMEDATABASE_API int GetInt(const char* szColumn);
    // src: EXE [0x10007f80]
    CVGAMEDATABASE_API __int64 GetInt64(const char* szColumn);
    // src: EXE [0x10007fb0]
    CVGAMEDATABASE_API float GetFloat(const char* szColumn);
    // src: EXE [0x10007ff0]
    CVGAMEDATABASE_API double GetDouble(const char* szColumn);
    // src: EXE [0x10007f30]
    CVGAMEDATABASE_API bool GetBool(const char* szColumn);
    // src: EXE [0x10008030]
    CVGAMEDATABASE_API void GetValue(const char* szColumn, bool& bValue);
    // src: EXE [0x10008070]
    CVGAMEDATABASE_API void GetValue(const char* szColumn, int& iValue);
    // src: EXE [0x100080b0]
    CVGAMEDATABASE_API void GetValue(const char* szColumn, __int64& iValue);
    // src: EXE [0x10008190]
    CVGAMEDATABASE_API void GetValue(const char* szColumn, const char*& szValue);
    // src: EXE [0x100081d0]
    CVGAMEDATABASE_API void GetValue(const char* szColumn, const wchar_t*& wszValue);
    // src: EXE [0x10008210]
    CVGAMEDATABASE_API bool HasColumn(const char* szColumn);

    CVGAMEDATABASE_API bool SingleQuery() const;
    // src: EXE [0x10006d50]
    CVGAMEDATABASE_API void SingleQuery(bool bSingleQuery);

    // Takes over a prepared statement, forgets the old column positions and, for a
    // single-row query, steps to the first row.
    // src: GUESS 0x10007bd0 (confidence: high)
    bool SetCommand(const Command& cmd);

protected:
    // src: EXE [0x10007d30]
    CVGAMEDATABASE_API void HashColumnPositions();

private:
    OwnedCommand m_Command;            // +0x04
    const char* m_szColumns;           // +0x0c
protected:
    bool m_bSingleQuery;               // +0x10
private:
    // src: GUESS (confidence: high)
    stdext::hash_map<std::string, unsigned int, StringHashCompare_10007460> m_columnPositions; // +0x14
};

}  // namespace Database
