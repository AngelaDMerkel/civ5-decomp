// c5d-cflags: -/EHsc -/GL
// std::_Push_heap for a vector of object pointers ordered by a virtual priority.

#include <algorithm>
#include <vector>

// src: GUESS (confidence: low)
class Prioritized_00866b20
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual int GetPriority();
};

// src: GUESS (confidence: low)
struct PriorityLess_00866b20
{
    bool operator()(Prioritized_00866b20* pLeft, Prioritized_00866b20* pRight) const
    {
        return pLeft->GetPriority() < pRight->GetPriority();
    }
};

// src: LIB
typedef std::vector<Prioritized_00866b20*>::iterator PrioritizedIt_00866b20;

// src: LIB
template void std::_Push_heap<PrioritizedIt_00866b20, int, Prioritized_00866b20*, PriorityLess_00866b20>(PrioritizedIt_00866b20, int, int, Prioritized_00866b20*, PriorityLess_00866b20);
