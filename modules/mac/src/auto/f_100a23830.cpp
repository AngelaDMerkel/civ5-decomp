#include "ModDataEntry.h"

// src: EXE 0x100a23830
bool ModDataEntry::IsFieldDefaultValue(unsigned int index) const
{
    return m_aFields[index] == m_kModType.fields_[index].dwDefault;
}
