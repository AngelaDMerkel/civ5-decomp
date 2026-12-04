#pragma once

#include "ModType.h"

// src: EXE 0x100a237b0
class ModDataEntry
{
public:
    // src: EXE 0x100a237b0
    bool GetFieldAsBool(unsigned int index) const;
    // src: EXE 0x100a237d0
    int GetFieldAsInt(unsigned int index) const;
    // src: EXE 0x100a237e0
    float GetFieldAsFloat(unsigned int index) const;
    // src: EXE 0x100a23830
    bool IsFieldDefaultValue(unsigned int index) const;

private:
    // src: SDK
    ModDataEntry(ModType& type, unsigned int* fields);

    // src: SDK
    ModType& m_kModType;
    // src: SDK
    unsigned int* m_aFields;
};
