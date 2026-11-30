// src: GUESS (confidence: low) [0x004e2800]
int __stdcall RemapCode_004e2800(int iCode)
{
    switch (iCode)
    {
    case 1:
        return 3;
    case 2:
        return 6;
    case 54:
        return 0x38;
    case 55:
        return 0x39;
    case 83:
        return 0x57;
    case 85:
        return 0x58;
    case 84:
        return 0x5a;
    case 86:
        return 0x59;
    }
    return iCode;
}
