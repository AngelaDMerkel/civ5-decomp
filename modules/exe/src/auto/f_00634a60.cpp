// c5d-cflags: -/arch:SSE2
// Copies another array's 3D points into this one's (already allocated) storage.

#include <new>

// src: GUESS (confidence: low)
struct Point_00634a60
{
    Point_00634a60(const Point_00634a60& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// src: GUESS (confidence: low)
class PointArray_00634a60
{
public:
    // src: GUESS (confidence: low) [0x00634a60]
    void CopyFrom(const PointArray_00634a60& other);

    // src: GUESS (confidence: low)
    Point_00634a60* m_points;   // +0x00
    // src: GUESS (confidence: low)
    unsigned int m_count;       // +0x04
};

void PointArray_00634a60::CopyFrom(const PointArray_00634a60& other)
{
    m_count = other.m_count;
    for (unsigned int i = 0; i < m_count; ++i)
        new (&m_points[i]) Point_00634a60(other.m_points[i]);
}
