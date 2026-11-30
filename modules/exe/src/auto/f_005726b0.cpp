// src: GUESS (confidence: low)
struct Block64_005726b0 {
    int m_ai[16];
};

// src: GUESS (confidence: low) [0x005726b0]
void __stdcall ReverseBlocks_005726b0(Block64_005726b0* pFirst, Block64_005726b0* pLast)
{
    for (; pFirst != pLast && pFirst != --pLast; ++pFirst)
    {
        Block64_005726b0 kTemp = *pFirst;
        *pFirst = *pLast;
        *pLast = kTemp;
    }
}
