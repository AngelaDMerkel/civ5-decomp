// src: GUESS (confidence: low)
template <class T, int N>
struct InlineArray_0059bb20 {
    // src: GUESS (confidence: low)
    T* m_pData;
    // src: GUESS (confidence: low)
    int m_iSize;
    // src: GUESS (confidence: low)
    int m_iCapacity;
    // src: GUESS (confidence: low)
    T m_aBuffer[N];
    int m_iReserved;

    InlineArray_0059bb20()
    {
        m_iSize = 0;
        m_iCapacity = N;
        m_pData = m_aBuffer;
    }
};

// src: GUESS (confidence: low)
struct Point3_0059bb20 {
    int m_iX, m_iY, m_iZ;

    Point3_0059bb20(const Point3_0059bb20& kOther) : m_iX(kOther.m_iX), m_iY(kOther.m_iY), m_iZ(kOther.m_iZ) {}
};

// src: GUESS (confidence: low)
struct IntTriple_0059bb20 {
    int m_iA, m_iB, m_iC;

    IntTriple_0059bb20() : m_iA(0), m_iB(0), m_iC(0) {}
};

// src: GUESS (confidence: low)
struct PathRequest_0059bb20 {
    // src: GUESS (confidence: low)
    bool m_bPending;                          // +0x00
    // src: GUESS (confidence: low)
    float m_fA;                               // +0x04
    // src: GUESS (confidence: low)
    float m_fB;                               // +0x08
    // src: GUESS (confidence: low)
    float m_fC;                               // +0x0c
    // src: GUESS (confidence: low)
    float m_fD;                               // +0x10
    // src: GUESS (confidence: low)
    IntTriple_0059bb20 m_kCounts;             // +0x14
    // src: GUESS (confidence: low)
    InlineArray_0059bb20<int, 4> m_kSmall;    // +0x20
    // src: GUESS (confidence: low)
    InlineArray_0059bb20<int, 8> m_kLarge;    // +0x40
    // src: GUESS (confidence: low)
    int m_iH;                                 // +0x70
    // src: GUESS (confidence: low)
    Point3_0059bb20 m_kTarget;                // +0x74
    // src: GUESS (confidence: low)
    int m_iTag;                               // +0x80

    PathRequest_0059bb20(const Point3_0059bb20& kTarget, int iTag);
};

// src: GUESS (confidence: low) [0x0059bb20]
PathRequest_0059bb20::PathRequest_0059bb20(const Point3_0059bb20& kTarget, int iTag)
    : m_bPending(true), m_fA(0.0f), m_fB(0.0f), m_fC(0.0f), m_fD(0.0f), m_iH(0), m_kTarget(kTarget), m_iTag(iTag)
{
}
