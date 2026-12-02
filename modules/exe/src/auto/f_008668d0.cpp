#include <algorithm>
#include <vector>

// src: GUESS (confidence: low)
class SortableItem_008668d0
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10();
    // src: GUESS (confidence: low)
    virtual int GetSortKey();
};

// src: GUESS (confidence: low)
struct SortKeyLess_008668d0
{
    bool operator()(SortableItem_008668d0* a, SortableItem_008668d0* b) const
    {
        return a->GetSortKey() < b->GetSortKey();
    }
};

typedef std::vector<SortableItem_008668d0*>::iterator SortableIter_008668d0;

// std::_Med3 over a vector of SortableItem_008668d0 pointers, emitted on its own.
template void std::_Med3<SortableIter_008668d0, SortKeyLess_008668d0>(
    SortableIter_008668d0, SortableIter_008668d0, SortableIter_008668d0, SortKeyLess_008668d0);
