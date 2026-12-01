#include <windows.h>

// src: GUESS (confidence: low)
class UnkWatchList_00472580
{
public:
    // src: GUESS (confidence: low) [0x00472580]
    void AddUnique(int id);

    char m_pad0[7];
    // src: GUESS (confidence: low)
    bool m_dirty;
    char m_pad8[0x118 - 8];
    // src: GUESS (confidence: low)
    CRITICAL_SECTION m_lock;
    char m_pad130[4];
    // src: GUESS (confidence: low)
    int m_count;
    // src: GUESS (confidence: low)
    int m_ids[32];
};

void UnkWatchList_00472580::AddUnique(int id)
{
    EnterCriticalSection(&m_lock);
    m_dirty = true;
    for (int i = m_count; i != 0; )
    {
        if (m_ids[--i] == id)
            goto done;
    }
    if (m_count < 32)
    {
        m_ids[m_count] = id;
        m_count++;
    }
done:
    LeaveCriticalSection(&m_lock);
}
