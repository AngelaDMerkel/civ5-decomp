#include <map>

// src: GUESS (confidence: low)
struct KeyedList_00669300 {
    unsigned char m_pad0[0xb38];
    // src: GUESS (confidence: low)
    std::map<int, int> m_kMap;   // +0xb38

    int GetKeyAt(int iIndex);
};

// src: GUESS (confidence: low) [0x00669300]
int KeyedList_00669300::GetKeyAt(int iIndex)
{
    for (std::map<int, int>::iterator it = m_kMap.begin(); it != m_kMap.end(); ++it)
    {
        if (iIndex-- == 0)
            return it->first;
    }
    return -1;
}
