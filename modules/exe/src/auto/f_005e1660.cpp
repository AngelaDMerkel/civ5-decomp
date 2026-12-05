// c5d-cflags: -/GL -/EHsc
#include <list>

// src: GUESS (confidence: low)
struct ListItem_005e1660
{
    int m_data[65586];
};

// std::list<ListItem_005e1660>::_Incsize, emitted on its own.
template void std::list<ListItem_005e1660>::_Incsize(std::list<ListItem_005e1660>::size_type);
