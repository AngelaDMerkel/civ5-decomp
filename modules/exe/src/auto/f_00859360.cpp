// src: GUESS (confidence: low)
struct LeanFileHeader_00859360
{
    char m_magic[4];
    float m_f04;
    int m_08;
    int m_0C;
    int m_10;
    int m_14;
    int m_ofsA;
    int m_ofsB;
    unsigned char m_20;
};

// src: GUESS (confidence: low)
struct LeanFileInfo_00859360
{
    const char* m_a;
    const char* m_b;
    float m_f08;
    int m_0C;
    int m_10;
    int m_14;
    int m_18;
    unsigned char m_1C;
};

// src: GUESS (confidence: medium) [0x00859360]
bool ParseLeanHeader_00859360(const LeanFileHeader_00859360* hdr, LeanFileInfo_00859360* out)
{
    if (hdr == 0 || hdr->m_magic[0] != 'L' || hdr->m_magic[1] != 'E' || hdr->m_magic[2] != 'A' || hdr->m_magic[3] != 'N')
        return false;
    out->m_a = (const char*)hdr + hdr->m_ofsA;
    out->m_b = (const char*)hdr + hdr->m_ofsB;
    out->m_0C = hdr->m_08;
    out->m_10 = hdr->m_0C;
    out->m_14 = hdr->m_10;
    out->m_18 = hdr->m_14;
    out->m_f08 = hdr->m_f04;
    out->m_1C = hdr->m_20;
    return true;
}
