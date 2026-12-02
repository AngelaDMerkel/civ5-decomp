#include <string.h>

// src: GUESS (confidence: low)
struct OptionSlot_004a8480
{
    OptionSlot_004a8480() : m_enabled(true) {}

    bool m_enabled;
    int m_value;
};

// src: GUESS (confidence: low)
struct OptionFlag_004a8480
{
    OptionFlag_004a8480() : m_enabled(true) {}

    bool m_enabled;
    char m_value;
};

// src: GUESS (confidence: low)
class OptionSet_004a8480
{
public:
    OptionSet_004a8480();

    char m_name[0x200];                 // +0x000
    bool m_dirty;                       // +0x200
    char m_textA[0x80];                 // +0x201
    OptionSlot_004a8480 m_slotsA[5];    // +0x284
    char m_textB[0x80];                 // +0x2ac
    OptionSlot_004a8480 m_slotsB[5];    // +0x32c
    OptionFlag_004a8480 m_flags[3];     // +0x354
    OptionFlag_004a8480 m_lastFlag;     // +0x35a
    char m_textC[0x80];                 // +0x35c
    char m_textD[0x80];                 // +0x3dc
};

// src: GUESS (confidence: low)
OptionSet_004a8480::OptionSet_004a8480() : m_dirty(false)
{
    memset(m_textA, 0, sizeof(m_textA));
    memset(m_textB, 0, sizeof(m_textB));
    memset(m_textC, 0, sizeof(m_textC));
    memset(m_textD, 0, sizeof(m_textD));
    memset(m_name, 0, sizeof(m_name));
}
