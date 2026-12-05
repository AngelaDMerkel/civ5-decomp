// c5d-cflags: -/GL
// src: GUESS (confidence: low)
struct Range_005856a0
{
    float m_min;
    float m_max;

    Range_005856a0(float fMin, float fMax) : m_min(fMin), m_max(fMax) {}
};

// src: GUESS (confidence: low)
class CameraSettings_005856a0
{
public:
    void ResetDefaults();

private:
    char m_pad000[0x868];
    float m_f868;
    float m_f86c;
    float m_f870;
    float m_f874;
    float m_f878;
    float m_f87c;
    float m_f880;
    float m_f884;
    float m_f888;
    float m_f88c;
    bool m_b890;
    float m_f894;
    float m_f898;
    float m_f89c;
    float m_f8a0;
    Range_005856a0 m_range;   // +0x8a4
};

// src: GUESS (confidence: low) [0x005856a0]
void CameraSettings_005856a0::ResetDefaults()
{
    m_f870 = 15.0f;
    m_f86c = 50.0f;
    m_f868 = 500.0f;
    m_f874 = 2.0f;
    m_f878 = 3.0f;
    m_f87c = 1.0f;
    m_f880 = 0.7f;
    m_f884 = 1.0f;
    m_f888 = 1.0f;
    m_f88c = 1.0f;
    m_b890 = true;
    m_range = Range_005856a0(5.0f, 1500.0f);
    m_f894 = 200.0f;
    m_f898 = 0.7f;
    m_f89c = 0.7f;
    m_f8a0 = 0.7f;
}
