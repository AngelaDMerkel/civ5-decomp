#pragma once

// src: EXE 0x100a23150
class ModType
{
public:
    // src: EXE 0x100a23150
    unsigned int GetFieldCount() const;

private:
    friend class ModDataEntry;

    // src: SDK
    struct Field
    {
        // src: SDK
        unsigned int dwFieldType;
        // src: SDK
        unsigned int dwFieldName;
        // src: SDK
        unsigned int dwDefault;
    };

    // src: GUESS (confidence: low)
    unsigned char unknown_[8];
    // src: GUESS (confidence: high)
    const Field* fields_;
    // src: GUESS (confidence: high) The getter reads the field count here.
    unsigned int fieldCount_;
};
