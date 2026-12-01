// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low) [0x0059f750]

struct Item24_0059f750 {
    int f[6];
};

void __cdecl Swap24_0059f750(Item24_0059f750* a, Item24_0059f750* b) {
    if (a != b) {
        Item24_0059f750 tmp = *a;
        *a = *b;
        *b = tmp;
    }
}
