#include <vector>

// src: GUESS (confidence: low)
struct UnkItem40_00502180
{
    char m_pad0[0x0a];
    // src: GUESS (confidence: low)
    short m_state;
    char m_pad0c[0x32 - 0x0c];
    // src: GUESS (confidence: low)
    unsigned short m_range;
    char m_pad34[0x40 - 0x34];
};

// src: GUESS (confidence: low)
struct UnkItemList_00502180
{
    char m_pad0[0x1c];
    // src: GUESS (confidence: low)
    std::vector<UnkItem40_00502180> m_items;
};

// src: GUESS (confidence: low)
struct UnkItemOwner_00502180
{
    UnkItemList_00502180* m_list;
    char m_pad04[0x30 - 0x04];
    // src: GUESS (confidence: low)
    UnkItem40_00502180* m_items;
};

// src: GUESS (confidence: low)
struct UnkRange_00502180
{
    float m_start;
    float m_length;
    int m_08;
};

// src: GUESS (confidence: low)
class UnkTimeline_00502180
{
public:
    // src: GUESS (confidence: low) [0x00502180]
    void ActivateAt(float time);

    char m_pad0[0x4c];
    // src: GUESS (confidence: low)
    UnkItemOwner_00502180* m_owner;
    char m_pad50[0x1d4 - 0x50];
    // src: GUESS (confidence: low)
    UnkRange_00502180 m_ranges[1];
};

void UnkTimeline_00502180::ActivateAt(float time)
{
    UnkItemOwner_00502180* owner = m_owner;
    unsigned int count = owner->m_list->m_items.size();
    UnkItem40_00502180* items = owner->m_items;
    for (unsigned int i = 0; i < count; i++)
    {
        UnkRange_00502180& range = m_ranges[items[i].m_range];
        if (time >= range.m_start && range.m_length + range.m_start >= time)
            items[i].m_state = 2;
    }
}
