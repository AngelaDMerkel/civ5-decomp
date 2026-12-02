#include <algorithm>

// src: GUESS (confidence: low)
struct ScoreRecord_0054eec0
{
    // src: GUESS (confidence: low)
    float m_secondary;
    // src: GUESS (confidence: low)
    float m_primary;
    int m_data[3];
};

// src: GUESS (confidence: low)
struct ScoreTable_0054eec0
{
    // src: GUESS (confidence: low)
    ScoreRecord_0054eec0* m_records;
};

// src: GUESS (confidence: low)
struct ScoreLess_0054eec0
{
    const ScoreTable_0054eec0* m_table;

    bool operator()(int a, int b) const
    {
        const ScoreRecord_0054eec0& ra = m_table->m_records[a];
        const ScoreRecord_0054eec0& rb = m_table->m_records[b];
        if (ra.m_primary == rb.m_primary)
            return ra.m_secondary < rb.m_secondary;
        return ra.m_primary < rb.m_primary;
    }
};

// std::_Push_heap over record indices, emitted on its own.
template void std::_Push_heap<int*, int, int, ScoreLess_0054eec0>(int*, int, int, int, ScoreLess_0054eec0);
