// src: GUESS (confidence: low)
struct ResourceEntry_00827280
{
    // src: GUESS (confidence: low)
    int m_pending;
    char m_pad4[0x40 - 4];
};

// src: GUESS (confidence: low) [0x04b9ca20]
extern ResourceEntry_00827280 g_resources_04b9ca20[];

// src: GUESS (confidence: low)
struct DrawItem_00827280
{
    char m_pad0[0xc];
    // src: GUESS (confidence: low)
    unsigned int m_resource;    // +0x0c, 0 = none
    char m_pad10[0x20 - 0x10];
};

// src: GUESS (confidence: low)
struct DrawSource_00827280
{
    char m_pad0[0x14];
    // src: GUESS (confidence: low)
    DrawItem_00827280* m_items; // +0x14
};

// src: GUESS (confidence: low)
struct DrawBatch_00827280
{
    // src: GUESS (confidence: low)
    unsigned int m_flags;       // +0x00
    char m_pad4[0x58 - 4];
    // src: GUESS (confidence: low)
    unsigned int m_firstItem;   // +0x58
    // src: GUESS (confidence: low)
    unsigned int m_endItem;     // +0x5c
    char m_pad60[0x74 - 0x60];
    // src: GUESS (confidence: low)
    int m_locked;               // +0x74
};

// src: GUESS (confidence: low)
class DrawQueue_00827280
{
public:
    static bool IsFinished(const DrawBatch_00827280* batch, const DrawSource_00827280* source)
    {
        DrawItem_00827280* it = source->m_items + batch->m_firstItem;
        DrawItem_00827280* end = source->m_items + batch->m_endItem;
        for (; it != end; ++it)
        {
            if (it->m_resource == 0 || g_resources_04b9ca20[it->m_resource].m_pending != 0)
                return false;
        }
        return true;
    }

    void RemoveFinished();

private:
    char m_pad0[0x46c];
    // src: GUESS (confidence: low)
    DrawSource_00827280* m_sources[0x8001];   // +0x46c
    // src: GUESS (confidence: low)
    DrawBatch_00827280* m_batches[0x4001];    // +0x20470
    // src: GUESS (confidence: low)
    unsigned int m_count;                     // +0x30474
};

// Drops batches whose items all reference loaded resources, closing the gaps.
// src: GUESS (confidence: low)
void DrawQueue_00827280::RemoveFinished()
{
    unsigned int removed = 0;
    for (unsigned int i = 0; i < m_count; ++i)
    {
        DrawBatch_00827280* batch = m_batches[i];
        DrawSource_00827280* source = m_sources[i];
        if (!(batch->m_flags & 0xf00001ce) && batch->m_locked == 0 && IsFinished(batch, source))
        {
            ++removed;
            continue;
        }
        if (removed)
        {
            m_sources[i - removed] = source;
            m_batches[i - removed] = m_batches[i];
        }
    }
    m_count -= removed;
    m_batches[m_count] = 0;
}
