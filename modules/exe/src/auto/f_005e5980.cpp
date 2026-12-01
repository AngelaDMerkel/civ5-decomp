// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: medium) [0x005e5980]
struct Elem5e5980 {
    int a;
    int b;
    unsigned int c;
};

// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: medium) [0x005e5980]
void PushHeap5e5980(Elem5e5980* first, int hole, int top, Elem5e5980 val) {
    int idx = (hole - 1) / 2;
    while (top < hole && first[idx].c < val.c) {
        first[hole] = first[idx];
        hole = idx;
        idx = (hole - 1) / 2;
    }
    first[hole] = val;
}
