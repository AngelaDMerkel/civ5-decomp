#include <vector>
#include <algorithm>

// src: GUESS (confidence: low)
struct IdPair_00668f20
{
    int m_a;
    int m_b;

    bool operator==(const IdPair_00668f20& o) const { return m_a == o.m_a && m_b == o.m_b; }
};

// src: GUESS (confidence: low)
std::vector<IdPair_00668f20>::iterator ForceRemove_00668f20(std::vector<IdPair_00668f20>& v, const IdPair_00668f20& val)
{
    return std::remove(v.begin(), v.end(), val);
}
