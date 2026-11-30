// c5d-cflags: -/arch:SSE2
#include <memory>

// src: GUESS (confidence: low)
struct Vec4_004c27b0
{
    Vec4_004c27b0(const Vec4_004c27b0& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    float x;
    float y;
    float z;
    float w;
};

// src: GUESS (confidence: low)
struct Sample_004c27b0
{
    int m_iId;
    Vec4_004c27b0 m_kValue;
};

// src: GUESS (confidence: low) [0x004c27b0]
Sample_004c27b0* __cdecl UninitializedCopy_004c27b0(const Sample_004c27b0* first, const Sample_004c27b0* last, Sample_004c27b0* dest)
{
    return std::uninitialized_copy(first, last, dest);
}
