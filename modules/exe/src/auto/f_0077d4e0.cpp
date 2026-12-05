// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <string.h>

// src: GUESS (confidence: low)
struct TrackerEntry_0077d4e0
{
    char m_name[0x28]; // +0x00
};

// src: GUESS (confidence: low)
struct TrackerWriter_0077d4e0
{
    char m_pad000[0xa0];
    TrackerEntry_0077d4e0* m_trackers; // +0xa0
    unsigned int m_trackerCount;       // +0xa4
    char m_pad0a8[0x8dc - 0xa8];
    unsigned int m_pos;                // +0x8dc
    int m_pad8e0;
    char m_buffer[0x80000];            // +0x8e4

    void WriteString(const char* s)
    {
        unsigned int len = strlen(s) + 1;
        unsigned int end = m_pos + len;
        if (end <= 0x80000)
        {
            memcpy(m_buffer + m_pos, s, len);
            m_pos = end;
        }
    }

    void WriteTrackerList();
};

// src: GUESS 0x0077d4e0 (confidence: medium)
void TrackerWriter_0077d4e0::WriteTrackerList()
{
    WriteString("TrackerList");
    for (unsigned int i = 0; i < m_trackerCount; i++)
        WriteString(m_trackers[i].m_name);
}
