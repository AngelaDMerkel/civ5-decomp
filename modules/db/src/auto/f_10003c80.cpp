// c5d-cflags: -/GL -/EHsc +/GS-
// c5d-pch: sstream string
#include <sstream>
#include <string>
#include "sqlite3_api.h"
#include "Database/Connection.h"

namespace Database {

// SQLite's process-wide memory counters and this connection's lookaside use, formatted
// into a report that is logged and kept in the connection's string buffer.
// src: EXE [0x10003c80]
const char* Connection::CalculateMemoryStats()
{
    int iUnused;
    int iMemoryCur, iMemoryMax;
    sqlite3_status(0, &iMemoryCur, &iMemoryMax, 0);          // SQLITE_STATUS_MEMORY_USED
    int iPageCacheCur, iPageCacheMax;
    sqlite3_status(1, &iPageCacheCur, &iPageCacheMax, 0);    // SQLITE_STATUS_PAGECACHE_USED
    int iScratchCur, iScratchMax;
    sqlite3_status(3, &iScratchCur, &iScratchMax, 0);        // SQLITE_STATUS_SCRATCH_USED
    int iLargestMalloc;
    sqlite3_status(5, &iUnused, &iLargestMalloc, 0);         // SQLITE_STATUS_MALLOC_SIZE
    int iLargestPageCache;
    sqlite3_status(7, &iUnused, &iLargestPageCache, 0);      // SQLITE_STATUS_PAGECACHE_SIZE
    int iLargestScratch;
    sqlite3_status(8, &iUnused, &iLargestScratch, 0);        // SQLITE_STATUS_SCRATCH_SIZE
    int iPageCacheOverflowCur, iPageCacheOverflowMax;
    sqlite3_status(2, &iPageCacheOverflowCur, &iPageCacheOverflowMax, 0); // SQLITE_STATUS_PAGECACHE_OVERFLOW
    int iScratchOverflowCur, iScratchOverflowMax;
    sqlite3_status(4, &iScratchOverflowCur, &iScratchOverflowMax, 0);     // SQLITE_STATUS_SCRATCH_OVERFLOW
    int iLookAsideCur, iLookAsideMax;
    sqlite3_db_status(m_pDb, 0, &iLookAsideCur, &iLookAsideMax, 0);       // SQLITE_DBSTATUS_LOOKASIDE_USED

    int iStatements = 0;
    for (sqlite3_stmt* pStmt = sqlite3_next_stmt(m_pDb, 0); pStmt != 0; pStmt = sqlite3_next_stmt(m_pDb, pStmt)) {
        ++iStatements;
    }

    std::stringstream ss;
    ss << std::endl;
    ss << "-- SQLite Memory Statistics --" << std::endl;
    ss << "Memory Usage:" << std::endl;
    ss << "\t\t[Cur]\t\t[Max]" << std::endl;
    ss << "Malloc:\t\t" << iMemoryCur << "\t\t" << iMemoryMax << std::endl;
    ss << "PageCache:\t" << iPageCacheCur << "\t\t" << iPageCacheMax << std::endl;
    ss << "LookAside:\t" << iLookAsideCur << "\t\t" << iLookAsideMax << std::endl;
    ss << "Scratch:\t" << iScratchCur << "\t\t" << iScratchMax << std::endl;
    ss << std::endl;
    ss << "Static Buffer Overflows:" << std::endl;
    ss << "\t\t[TooLarge]\t[NoSpace]" << std::endl;
    ss << "PageCache:\t" << iPageCacheOverflowCur << "\t\t" << iPageCacheOverflowMax << std::endl;
    ss << "Scratch:\t" << iScratchOverflowCur << "\t\t" << iScratchOverflowMax << std::endl;
    ss << std::endl;
    ss << "Largest Allocations:" << std::endl;
    ss << "Malloc:\t\t" << iLargestMalloc << std::endl;
    ss << "PageCache:\t" << iLargestPageCache << std::endl;
    ss << "Scratch:\t" << iLargestScratch << std::endl;
    ss << std::endl;
    ss << "Prepared Statements:" << std::endl;
    ss << "Current:\t\t" << iStatements << std::endl;
    ss << "------------------------------";

    m_strFileName = ss.str();
    const char* szStats = m_strFileName.c_str();
    IDatabaseLogger* pLogger = m_pLogger;
    if (pLogger != 0) {
        pLogger->LogMessage(szStats, 0);
    }
    return m_strFileName.c_str();
}

}  // namespace Database
