// c5d-cflags: -/arch:SSE2
#include <algorithm>

// src: GUESS (confidence: low)
struct Assignment_0053f440 {
    // src: GUESS (confidence: low)
    int m_iOwner;     // +0x00
    // src: GUESS (confidence: low)
    int m_iTarget;    // +0x04
    int m_ai[7];
};

// src: GUESS (confidence: low)
struct NotBothEqual_0053f440 {
    // src: GUESS (confidence: low)
    int m_iValue;

    bool operator()(const Assignment_0053f440& kEntry) const
    {
        return !(kEntry.m_iOwner == m_iValue && kEntry.m_iTarget == m_iValue);
    }
};

// src: GUESS (confidence: low)
Assignment_0053f440* ForcePartition_0053f440(Assignment_0053f440* pFirst, Assignment_0053f440* pLast, int iValue)
{
    NotBothEqual_0053f440 kPred;
    kPred.m_iValue = iValue;
    return std::partition(pFirst, pLast, kPred);
}
