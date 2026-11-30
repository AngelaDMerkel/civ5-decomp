// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low) [0x00636850]
struct HeapElem_00636850 {
    int m_a;
    int m_b;
    int m_c;
};

// std::_Push_heap with a function-pointer predicate over 12-byte elements.
// src: GUESS (confidence: medium) [0x00636850]
void __cdecl PushHeap_00636850(HeapElem_00636850* first, int hole, int top, HeapElem_00636850 val,
                               bool (__cdecl* pred)(const HeapElem_00636850&, const HeapElem_00636850&))
{
    int parent = (hole - 1) / 2;
    while (top < hole && pred(first[parent], val)) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = val;
}
