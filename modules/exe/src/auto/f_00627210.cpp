// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE   (this function keeps doubles on the x87 stack)
// Toggles the rate: zero it if running, otherwise restore it and its step.
#include "Unk_05f54f38.h"

// src: GUESS (confidence: low) [0x00a34408]
extern double g_dRate_00a34408;
// src: GUESS (confidence: low) [0x00a34410]
extern double g_dPeriod_00a34410;

// src: GUESS (confidence: low) [0x00627210]
void ToggleRate_00627210()
{
    if (g_unk_05f54f38->m_value != 0.0) {
        g_unk_05f54f38->m_value = 0.0;
    } else {
        g_unk_05f54f38->m_value = g_dRate_00a34408;
        g_unk_05f54f38->m_value30 = 1.0 / g_dPeriod_00a34410;
    }
}
