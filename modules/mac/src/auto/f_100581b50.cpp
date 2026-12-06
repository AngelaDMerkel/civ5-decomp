#include "Civ5App.h"
#include "CvDLLUtility.h"

// src: EXE 0x100581b50
Database::Connection* CvDLLUtility::GetModsDatabase()
{
    return gCiv5App->modsConnection();
}
