#include <algorithm>

// src: GUESS (confidence: low)
struct Vec2_006b6990
{
    float x;
    float y;
};

// src: GUESS (confidence: low)
class Rect_006b6990
{
public:
    // src: GUESS (confidence: medium) [0x006b6990]
    void UnionOffset(const Rect_006b6990& r, const Vec2_006b6990& offset);

    float m_minX;
    float m_minY;
    float m_maxX;
    float m_maxY;
};

void Rect_006b6990::UnionOffset(const Rect_006b6990& r, const Vec2_006b6990& offset)
{
    m_minX = std::min(m_minX, r.m_minX + offset.x);
    m_minY = std::min(m_minY, r.m_minY + offset.y);
    m_maxX = std::max(m_maxX, r.m_maxX + offset.x);
    m_maxY = std::max(m_maxY, r.m_maxY + offset.y);
}
