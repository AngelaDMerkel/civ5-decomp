// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low)
struct Params_00821c40
{
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
};

// src: GUESS (confidence: low) [0x02ea0e28]
extern Params_00821c40 g_aParams_02ea0e28[65];

// src: GUESS (confidence: low) [0x00821c40]
void __stdcall SetParams_00821c40(int id, const Params_00821c40* p)
{
    unsigned int i = id - 1;
    if (i <= 0x40) {
        g_aParams_02ea0e28[i].a = p->a;
        g_aParams_02ea0e28[i].b = p->b;
        g_aParams_02ea0e28[i].c = p->c;
        g_aParams_02ea0e28[i].d = p->d;
        g_aParams_02ea0e28[i].e = p->e;
        g_aParams_02ea0e28[i].f = p->f;
    }
}
