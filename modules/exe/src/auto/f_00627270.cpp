// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE   (this function keeps doubles on the x87 stack)
#include "Unk_05f54f38.h"

// src: GUESS (confidence: low)
extern double g_dRate_00a34408;
// src: GUESS (confidence: low)
extern double g_dPeriod_00a34410;

// src: GUESS 0x00627270 (confidence: low)
void ResetValues_00627270()
{
    g_unk_05f54f38->m_value = 1.0;
    g_unk_05f54f38->m_value30 = -1.0;
    g_dPeriod_00a34410 = 60.0;
    g_dRate_00a34408 = 1.0;
}
