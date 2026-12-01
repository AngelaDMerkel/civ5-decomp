// c5d-cflags: -/arch:SSE2 +/arch:SSE
// src: GUESS (confidence: low) [0x00512530]

struct HeapItem_00512530 {
    int a;
    int b;
    float key;
};

void __cdecl PushHeap_00512530(HeapItem_00512530* first, int hole, int top, HeapItem_00512530 val) {
    int parent = (hole - 1) / 2;
    while (top < hole && first[parent].key < val.key) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = val;
}
