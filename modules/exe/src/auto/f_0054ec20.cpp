// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct ScoredItem_0054ec20
{
    int m_id;
    unsigned int m_rank;
    float m_score;

    bool operator<(const ScoredItem_0054ec20& o) const
    {
        bool less = m_rank == o.m_rank ? m_score < o.m_score : m_rank < o.m_rank;
        return less;
    }
};

// std::_Med3 over ScoredItem_0054ec20, emitted on its own.
template void std::_Med3<ScoredItem_0054ec20*>(ScoredItem_0054ec20*, ScoredItem_0054ec20*, ScoredItem_0054ec20*);
