// src: GUESS (confidence: medium) [0x00852310]
class Unknown852310 {
public:
    int m_type;
    int m_pad4;
    unsigned char m_payload[0x6e];
    short m_76;
    union {
        int m_78;
        struct {
            short m_78_lo;
            short m_7a;
        };
    };

    void GetInfo(int* outVal, void** outPayload);
};

// src: GUESS (confidence: medium) [0x00852310]
void Unknown852310::GetInfo(int* outVal, void** outPayload) {
    switch (m_type) {
    case 2:
        *outVal = m_76;
        *outPayload = m_payload;
        break;
    case 3:
        *outVal = m_78;
        *outPayload = m_payload;
        break;
    case 4:
        *outVal = m_7a;
        *outPayload = m_payload;
        break;
    default:
        *outVal = m_76;
        *outPayload = m_payload;
        break;
    }
}
