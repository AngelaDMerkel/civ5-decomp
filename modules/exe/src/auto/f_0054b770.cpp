// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct RankRecord_0054b770
{
    int m_00;
    int m_04;
    // src: GUESS (confidence: low)
    unsigned int m_rank;
};

// src: GUESS (confidence: low)
struct RankTable_0054b770
{
    char m_pad0[0xc];
    // src: GUESS (confidence: low)
    RankRecord_0054b770* m_records;
};

// src: GUESS (confidence: low)
struct RankedEntry_0054b770
{
    // src: GUESS (confidence: low)
    unsigned int m_index;
    int m_data;
    // src: GUESS (confidence: low)
    float m_weight;
};

// src: GUESS (confidence: low)
struct RankedEntryLess_0054b770
{
    RankTable_0054b770* m_table;

    bool operator()(const RankedEntry_0054b770& a, const RankedEntry_0054b770& b) const
    {
        unsigned int rankA = m_table->m_records[a.m_index].m_rank;
        unsigned int rankB = m_table->m_records[b.m_index].m_rank;
        if (rankA != rankB)
            return rankA < rankB;
        if (a.m_index != b.m_index)
            return a.m_index < b.m_index;
        return a.m_weight < b.m_weight;
    }
};

// std::_Push_heap over RankedEntry_0054b770, emitted on its own.
template void std::_Push_heap<RankedEntry_0054b770*, int, RankedEntry_0054b770, RankedEntryLess_0054b770>(
    RankedEntry_0054b770*, int, int, RankedEntry_0054b770, RankedEntryLess_0054b770);
