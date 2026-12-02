#include <algorithm>
#include <vector>

// src: GUESS (confidence: low)
class Ranked_0048f790
{
public:
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    // src: GUESS (confidence: low)
    virtual float GetRank();
};

// src: GUESS (confidence: low)
struct RankLess_0048f790
{
    bool operator()(Ranked_0048f790* a, Ranked_0048f790* b) const { return a->GetRank() < b->GetRank(); }
};

typedef std::vector<Ranked_0048f790*>::iterator RankedIter_0048f790;

// std::_Med3 over a vector of Ranked_0048f790 pointers, emitted on its own.
template void std::_Med3<RankedIter_0048f790, RankLess_0048f790>(
    RankedIter_0048f790, RankedIter_0048f790, RankedIter_0048f790, RankLess_0048f790);
