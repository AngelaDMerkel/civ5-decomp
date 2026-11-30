#include <string.h>

// src: GUESS (confidence: low) [0x00a2ca28]
extern const char* const g_apszReserved_00a2ca28[7];

// src: GUESS (confidence: low) [0x0058b580]
bool IsNotReserved_0058b580(const char* name)
{
    for (unsigned int i = 0; i < 7; i++) {
        if (strcmp(name, g_apszReserved_00a2ca28[i]) == 0)
            return false;
    }
    return true;
}
