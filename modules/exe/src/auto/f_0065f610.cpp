// src: GUESS (confidence: low)
struct Vertex_0065f610
{
    float x;
    float rest[7];
};

// src: GUESS (confidence: low)
struct Span_0065f610
{
    unsigned int m_uFirst;
    unsigned int m_uCount;
    int m_pad08[2];
    float m_fLeft;
    int m_pad14[2];
    float m_fRight;
};

// src: GUESS (confidence: low)
class TextLayout_0065f610
{
public:
    // src: GUESS (confidence: low) [0x0065f610]
    void CenterSpan(Span_0065f610& span);

    char m_pad00[0xc0];
    Vertex_0065f610* m_pVerts;
};

void TextLayout_0065f610::CenterSpan(Span_0065f610& span)
{
    float half = (span.m_fRight + span.m_fLeft) * 0.5f;
    for (unsigned int i = 0; i < span.m_uCount; i++)
        m_pVerts[span.m_uFirst + i].x -= half;
    span.m_fLeft = span.m_fLeft - half - half;
}
