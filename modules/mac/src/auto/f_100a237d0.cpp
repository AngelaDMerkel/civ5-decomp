#include "ModDataEntry.h"

// src: EXE 0x100a237d0
int ModDataEntry::GetFieldAsInt(unsigned int index) const
{
    return static_cast<int>(m_aFields[index]);
}
