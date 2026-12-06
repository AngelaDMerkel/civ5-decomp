#include <cstring>
#include "ModDataEntry.h"

// src: EXE 0x100a237e0
float ModDataEntry::GetFieldAsFloat(unsigned int index) const
{
    float value;
    std::memcpy(&value, &m_aFields[index], sizeof(value));
    return value;
}
