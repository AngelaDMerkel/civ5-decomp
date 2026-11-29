#include <string.h>

// src: GUESS (confidence: high)
struct MD5Context_00417b50
{
    MD5Context_00417b50();

    // src: GUESS (confidence: high)
    unsigned int m_state[4];
    // src: GUESS (confidence: medium)
    unsigned int m_bitCount[2];
};

// src: GUESS (confidence: high) [0x00417b50]
MD5Context_00417b50::MD5Context_00417b50()
{
    memset(m_bitCount, 0, sizeof(m_bitCount));
    m_state[0] = 0x67452301;
    m_state[1] = 0xefcdab89;
    m_state[2] = 0x98badcfe;
    m_state[3] = 0x10325476;
}
