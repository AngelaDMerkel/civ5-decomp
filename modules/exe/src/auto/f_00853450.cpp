#include <algorithm>
#include <vector>

// src: GUESS (confidence: low)
struct SortPair_00853450
{
    int m_first;
    int m_second;
};

// src: GUESS (confidence: low)
typedef bool (*SortPairLess_00853450)(const SortPair_00853450&, const SortPair_00853450&);
typedef std::vector<SortPair_00853450>::iterator SortPairIter_00853450;

// std::_Med3 over a vector of SortPair_00853450 with a function-pointer predicate, emitted on its own.
template void std::_Med3<SortPairIter_00853450, SortPairLess_00853450>(
    SortPairIter_00853450, SortPairIter_00853450, SortPairIter_00853450, SortPairLess_00853450);
