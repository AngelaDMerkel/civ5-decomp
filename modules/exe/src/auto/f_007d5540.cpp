#include <vector>
#include <algorithm>

// src: GUESS (confidence: low) [0x007d3080]
class Host_005e88c0
{
public:
    // src: GUESS (confidence: low) [0x007d5540]
    bool IsSlotLoaded(int slot);

    void* m_callee;
    char m_pad004[0x114 - 0x004];
    // src: GUESS (confidence: low) [0x007d5540]
    std::vector<int> m_loadedSlots;
    // src: GUESS (confidence: low) [0x007d5540]
    std::vector<int> m_pendingSlots;
};

bool Host_005e88c0::IsSlotLoaded(int slot)
{
    std::vector<int>::iterator it = std::find(m_pendingSlots.begin(), m_pendingSlots.end(), slot);
    if (it != m_pendingSlots.end())
        return true;
    it = std::find(m_loadedSlots.begin(), m_loadedSlots.end(), slot);
    bool found = it != m_loadedSlots.end();
    return found;
}
