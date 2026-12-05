// src: GUESS (confidence: low) [0x007d2a20]
class NetSlotState_007d2a20
{
public:
    // src: GUESS (confidence: low) [0x007d2a20]
    void Init(int index);

    int m_index;
    int m_value04;
    int m_value08;
    bool m_flag0c;
    bool m_flag0d;
    bool m_flag0e;
    bool m_flag0f;
    bool m_flag10;
    int m_value14;
};

void NetSlotState_007d2a20::Init(int index)
{
    m_index = index;
    m_value04 = -1;
    m_value08 = -1;
    m_flag0c = false;
    m_flag0d = false;
    m_flag0e = false;
    m_value14 = -1;
    m_flag0f = false;
    m_flag10 = false;
}
