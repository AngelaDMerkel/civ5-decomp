// c5d-cflags: -/O2 -/Ob1 +/Od -/arch:SSE2
// src: GUESS (confidence: medium) [0x007fa200]
float g_f0_007fa200;
float g_f1_007fa200;
float g_f2_007fa200;
float g_f3_007fa200;

// src: GUESS (confidence: medium) [0x007fa200]
void SetIfNonNeg_007fa200(float a, float b, float c, float d)
{
    if (g_f0_007fa200 >= 0.0)
        g_f0_007fa200 = a;
    if (g_f1_007fa200 >= 0.0)
        g_f1_007fa200 = b;
    if (g_f2_007fa200 >= 0.0)
        g_f2_007fa200 = c;
    if (g_f3_007fa200 >= 0.0)
        g_f3_007fa200 = d;
}
