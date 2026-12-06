#include "ModDataEntry.h"

// src: EXE 0x100a237b0
bool ModDataEntry::GetFieldAsBool(unsigned int index) const
{
    return m_aFields[index] != 0;
}
