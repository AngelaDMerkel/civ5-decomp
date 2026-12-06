// c5d-cflags: -/GL -/EHsc
// c5d-pch: string vector
#include <string>
#include <vector>

// src: GUESS (confidence: low)
struct StringRecord_004b1f30
{
    std::string m_text00;
    std::string m_text1C;
    std::string m_text38;
    std::string m_text54;
    std::string m_text70;
    std::string m_text8C;
};

// src: GUESS (confidence: low)
void ForceStringRecordVectorCopy_004b1f30(std::vector<StringRecord_004b1f30>& dst, const std::vector<StringRecord_004b1f30>& src)
{
    new (&dst) std::vector<StringRecord_004b1f30>(src);
}
