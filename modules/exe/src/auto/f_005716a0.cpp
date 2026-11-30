#include <vector>

// src: GUESS (confidence: low)
struct Record_005716a0 {
    int m_ai[16];

    Record_005716a0() {}
};

// src: GUESS (confidence: low)
void ForceRecordVectorCopy_005716a0(std::vector<Record_005716a0>& kDest, const std::vector<Record_005716a0>& kSource)
{
    std::vector<Record_005716a0> kCopy(kSource);
    kDest.swap(kCopy);
}
