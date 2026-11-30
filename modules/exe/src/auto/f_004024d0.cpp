// c5d-review: inline asm for lock cmpxchg; the spills through locals show the original used an __asm block, not the intrinsic
// Atomically replaces the value with exchange if it equals comparand; returns the old value.

// src: GUESS (confidence: medium) [0x004024d0]
class AtomicInt_004024d0 {
public:
    // src: GUESS (confidence: medium) [0x004024d0]
    int CompareExchange(int iExchange, int iComparand);

    int m_iValue;
};

int AtomicInt_004024d0::CompareExchange(int iExchange, int iComparand) {
    int iNew = iExchange;
    int iCmp = iComparand;
    int* pDest = &m_iValue;
    int iOld;
    __asm {
        mov edx, pDest
        mov ecx, iNew
        mov eax, iCmp
        lock cmpxchg [edx], ecx
        mov iOld, eax
    }
    return iOld;
}
