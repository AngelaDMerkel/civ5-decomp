// CvGameDatabase DLL: export/import of its classes.
//
// The DLL's own sources (modules/db/src) define CVGAMEDATABASE_API as
// __declspec(dllexport) before including any Database header; everything else (the
// exe, the localization DLL) sees __declspec(dllimport), which is how the shipped
// binaries call into it.
#pragma once

#ifndef CVGAMEDATABASE_API
#define CVGAMEDATABASE_API __declspec(dllimport)
#else
// Set only while compiling the DLL itself: headers use it for inline bodies that call
// DLL-internal helpers the exe can't link against.
#define CVGAMEDATABASE_BUILD 1
#endif

struct sqlite3;
struct sqlite3_stmt;

namespace Database {
class Connection;
}
