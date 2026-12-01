// src: GUESS (confidence: medium) [0x004af120]
class Unknown4af120 {
public:
    unsigned char pad0[0x80];
    int m_80;
    unsigned char pad1[0x14];
    int m_98;
    int m_9c;

    void SetMode(int mode);
};

// src: GUESS (confidence: medium) [0x004af120]
void Unknown4af120::SetMode(int mode) {
    switch (mode) {
    case 1:
        m_80 = 2;
        m_98 = 1;
        m_9c = 20;
        break;
    case 2:
        m_80 = 1;
        m_98 = -10;
        m_9c = 10;
        break;
    case 3:
        m_80 = 0;
        m_98 = 1;
        m_9c = 20;
        break;
    }
}
