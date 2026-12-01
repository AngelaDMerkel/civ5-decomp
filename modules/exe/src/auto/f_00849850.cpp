#include <algorithm>

// src: GUESS (confidence: low)
struct Item_00849850;

// src: GUESS (confidence: low)
struct Node_00849850
{
    char m_pad00[0x14];
    int m_count;              // +0x14
    Item_00849850** m_items;  // +0x18
};

// src: GUESS (confidence: low)
struct Group_00849850
{
    char m_pad00[0x4c];
    int m_count;              // +0x4c
    Node_00849850** m_nodes;  // +0x50
};

// src: GUESS (confidence: medium) [0x00849850]
int CollectUniqueItems_00849850(const Group_00849850* group, Item_00849850** out, int maxCount, int start)
{
    if (!group)
        return 0;
    if (!out || maxCount <= 0)
        return 0;
    int n = start;
    for (int i = 0; i < group->m_count; ++i)
    {
        Node_00849850* node = group->m_nodes[i];
        if (!node)
            continue;
        int itemCount = node->m_count;
        for (int j = 0; j < itemCount; ++j)
        {
            Item_00849850* item = node->m_items[j];
            if (!item)
                continue;
            if (std::find(out, out + n, item) == out + n)
            {
                if (n >= maxCount)
                    return n - start;
                out[n++] = item;
            }
        }
    }
    return n - start;
}
