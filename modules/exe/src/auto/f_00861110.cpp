#include <algorithm>

// src: GUESS (confidence: low)
struct SortEntry_00861110
{
    int m_00;
    float m_key2;
    int m_08;
    int m_key1;

    bool operator<(const SortEntry_00861110& o) const
    {
        if (m_key1 < o.m_key1)
            return true;
        if (m_key1 > o.m_key1)
            return false;
        return m_key2 < o.m_key2;
    }
};

// src: GUESS (confidence: low)
SortEntry_00861110* ForceLowerBound_00861110(SortEntry_00861110* first, SortEntry_00861110* last, const SortEntry_00861110& val)
{
    return std::lower_bound(first, last, val);
}
