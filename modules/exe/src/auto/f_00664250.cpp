#include <string.h>

// src: GUESS (confidence: low) [0x0096dc64]
extern const int g_hexDirOffsets_0096dc64[6];

// src: GUESS (confidence: low)
struct HexBasis_00664250 {
    int m[16];
};

// src: GUESS (confidence: low) [0x00664250]
HexBasis_00664250* MakeHexBasis_00664250(HexBasis_00664250* out, int direction)
{
    memset(out, 0, sizeof(*out));
    int dir = direction % 6;
    const int& a = g_hexDirOffsets_0096dc64[(dir + 8) % 6];
    out->m[1] = -a;
    const int& b = g_hexDirOffsets_0096dc64[(dir + 10) % 6];
    out->m[2] = b;
    out->m[4] = b;
    out->m[6] = -a;
    out->m[8] = -a;
    out->m[9] = b;
    out->m[15] = 1;
    return out;
}
