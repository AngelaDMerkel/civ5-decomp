// Database::XMLSerializer: loads the game's XML data files into the SQLite database.
// Layout from the DLL's code (offsets below); names follow the SDK.
#pragma once
#include "DatabaseAPI.h"
#include <list>
#include <string>
#include <iosfwd>

// The element handle the loader walks the document with (db-only type).
class XmlElement_10076390;

namespace Database {

class Connection;
class ResultsCache;

class XMLSerializer {
public:
    // src: EXE [0x10076690]
    CVGAMEDATABASE_API bool Load(const wchar_t* wszFilename);
    // src: EXE [0x10076640]
    CVGAMEDATABASE_API bool LoadFromMemory(const wchar_t* wszFilename, char* szMemory, unsigned int uiSize);
    // src: EXE [0x100765c0]
    CVGAMEDATABASE_API bool Load(const wchar_t* wszFilename, ResultsCache& kCache);
    // src: EXE [0x10076390]
    CVGAMEDATABASE_API bool LoadFromMemory(const wchar_t* wszFilename, char* szMemory, unsigned int uiSize, ResultsCache& kCache);
    CVGAMEDATABASE_API const char* ErrorMessage() const;

    CVGAMEDATABASE_API bool UseTransactions() const;
    CVGAMEDATABASE_API void UseTransactions(bool bUse);
    // src: EXE [0x10071740]
    CVGAMEDATABASE_API void SetPackageTag(const char* szPackageTag);
    // src: EXE [0x10073780]
    CVGAMEDATABASE_API void AddTableToPackageTagList(const char* szTableName);
    // src: EXE [0x100737c0]
    CVGAMEDATABASE_API void RemoveTableFromPackageTagList(const char* szTableName);
    // src: EXE [0x10073840]
    CVGAMEDATABASE_API void ClearPackageTagList();

private:
    // Handlers for the top-level elements of a database XML file.
    // src: GUESS 0x10072900 (confidence: medium)
    bool ReadTable(XmlElement_10076390* pElement);
    // src: GUESS 0x100730c0 (confidence: medium)
    bool ReadIndex(XmlElement_10076390* pElement);
    // src: GUESS 0x10072240 (confidence: medium)
    bool ReadDeleteMissingReferences(XmlElement_10076390* pElement);
    // src: GUESS 0x10076120 (confidence: medium)
    bool ReadTableData(XmlElement_10076390* pElement, ResultsCache& kCache);
    // Row, Replace, InsertOrIgnore and InsertOrAbort elements (iConflict picks which).
    // src: GUESS 0x10073d10 (confidence: medium)
    bool ReadRow(XmlElement_10076390* pRow, ResultsCache& kCache, const char* szTable, unsigned int uiTableLength, int iConflict);
    // src: GUESS 0x100758e0 (confidence: medium)
    bool ReadDelete(XmlElement_10076390* pRow, ResultsCache& kCache, const char* szTable, unsigned int uiTableLength);
    // src: GUESS 0x10074a50 (confidence: medium)
    bool ReadUpdate(XmlElement_10076390* pRow, ResultsCache& kCache, const char* szTable, unsigned int uiTableLength);

    // Reads the whole file into *ppBuffer, growing it to fit; doesn't use the object.
    // src: GUESS (confidence: medium) [0x10071650]
    bool ReadFileToBuffer(const wchar_t* wszPath, void** ppBuffer, unsigned int* pCapacity, unsigned int* pOutSize);

    // When the table is on the package-tag list, adds a PackageID column and the
    // current package tag to the row being built.
    // src: GUESS 0x10073850 (confidence: medium)
    void AddPackageTagColumn(std::stringstream* pColumns, std::list<std::string>& values,
        const char* szTableName, unsigned int uiTableNameLength);

    char m_szCurrentFileName[256];     // +0x000
    char m_szErrorMessage[512];        // +0x100
    Connection& m_db;                  // +0x300
    char* m_pkFileBuffer;              // +0x304
    unsigned int m_lenFileBuffer;      // +0x308
    bool m_bUseTransactions;           // +0x30c
    // src: GUESS (confidence: high)
    std::list<std::string> m_packageTagList; // +0x310
    // src: GUESS (confidence: high)
    std::string m_strPackageTag;       // +0x31c
};

}  // namespace Database
