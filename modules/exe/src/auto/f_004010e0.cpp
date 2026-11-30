// c5d-review: inline asm for fstcw/fldcw/fistp; C has no way to set the x87 rounding mode
// without a CRT call, so the original almost certainly used inline asm too.
// Truncates a float to an int with the x87 rounding mode forced to chop.

// src: GUESS (confidence: medium) [0x004010e0]
int TruncToInt_004010e0(float f) {
    unsigned short cwOld;
    unsigned short cwNew;
    int iResult;
    __asm fstcw cwOld
    cwNew = cwOld | 0x0c00;
    __asm {
        fldcw cwNew
        fld f
        fistp iResult
        fldcw cwOld
    }
    return iResult;
}
