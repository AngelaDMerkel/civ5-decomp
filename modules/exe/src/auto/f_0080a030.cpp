// c5d-cflags: -/O2 -/Ob1 +/Od

// src: GUESS (confidence: medium) [0x008a3590]
extern int __cdecl GetGlobal_008a3590();
// src: GUESS (confidence: low) [0x00b2fcf4]
extern int g_00c9ed34;

#define ALIGN_UP(sz, a) (((sz) % (a)) ? ((sz) + ((a) - ((sz) % (a)))) : (sz))

// src: GUESS (confidence: low) [0x0080a030]
void __cdecl CalcPoolSize_0080a030(int count, int* outTotal) {
    unsigned int a4;
    int a5;
    a5 = 0;
    a4 = GetGlobal_008a3590();
    if (count < 0x40) {
        count = 0x40;
    }
    a5 += ALIGN_UP(0xc10, a4) * count;
    a5 += ALIGN_UP(0x90, a4) * count;
    a5 += ALIGN_UP(0x14, a4) * 3;
    g_00c9ed34 = count;
    if (outTotal) {
        *outTotal = a5;
    }
}
