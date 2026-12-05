// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct ScoredItem_0054fdf0
{
    int m_id;
    unsigned int m_rank;
    float m_score;

    bool operator<(const ScoredItem_0054fdf0& o) const
    {
        bool less = m_rank == o.m_rank ? m_score < o.m_score : m_rank < o.m_rank;
        return less;
    }
};

// std::_Insertion_sort1 over ScoredItem_0054fdf0, emitted on its own.
template void std::_Insertion_sort<ScoredItem_0054fdf0*>(ScoredItem_0054fdf0*, ScoredItem_0054fdf0*);
