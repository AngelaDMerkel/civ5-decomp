#include <vector>

// src: GUESS (confidence: low)
struct UnkItem40_005021e0
{
    char m_pad0[0x0a];
    // src: GUESS (confidence: low)
    short m_state;
    // src: GUESS (confidence: low)
    int m_def;
    char m_pad10[0x32 - 0x10];
    // src: GUESS (confidence: low)
    unsigned short m_range;
    char m_pad34[0x40 - 0x34];
};

// src: GUESS (confidence: low)
struct UnkItemList_005021e0
{
    char m_pad0[0x1c];
    // src: GUESS (confidence: low)
    std::vector<UnkItem40_005021e0> m_items;
};

// src: GUESS (confidence: low)
struct UnkItemDef30_005021e0
{
    // src: GUESS (confidence: low)
    int m_type;
    char m_pad04[0x30 - 0x04];
};

// src: GUESS (confidence: low)
struct UnkItemOwner_005021e0
{
    UnkItemList_005021e0* m_list;
    char m_pad04[0x30 - 0x04];
    // src: GUESS (confidence: low)
    UnkItem40_005021e0* m_items;
    char m_pad34[0x40 - 0x34];
    // src: GUESS (confidence: low)
    UnkItemDef30_005021e0* m_defs;
};

// src: GUESS (confidence: low)
class UnkTimeline_005021e0
{
public:
    // src: GUESS (confidence: low) [0x005021e0]
    void SetRangeState(int range, short state);

    char m_pad0[0x4c];
    // src: GUESS (confidence: low)
    UnkItemOwner_005021e0* m_owner;
};

void UnkTimeline_005021e0::SetRangeState(int range, short state)
{
    unsigned int count = m_owner->m_list->m_items.size();
    for (unsigned int i = 0; i < count; i++)
    {
        UnkItem40_005021e0& item = m_owner->m_items[i];
        if (item.m_range == range)
        {
            int type = m_owner->m_defs[item.m_def].m_type;
            if (type != 0x58 && type != 0x59)
                item.m_state = state;
        }
    }
}
