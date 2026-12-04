#pragma once

// src: EXE 0x100a23150
class ModType
{
public:
    // src: EXE 0x100a23150
    // The export names the getter. Its result is 32 bits; signedness is inferred.
    unsigned int GetFieldCount() const;

private:
    // src: GUESS (confidence: low) Contents of the preceding fields are unknown.
    unsigned char unknown_[16];
    // src: GUESS (confidence: high) The getter reads the field count here.
    unsigned int fieldCount_;
};
