#include <vector>

// src: GUESS (confidence: low)
struct Record_0086cc30 {
    int m_ai[18];

    Record_0086cc30() {}
};

// src: GUESS (confidence: low)
void ForceRecordVectorCopy_0086cc30(std::vector<Record_0086cc30>& kDest, const std::vector<Record_0086cc30>& kSource)
{
    std::vector<Record_0086cc30> kCopy(kSource);
    kDest.swap(kCopy);
}
