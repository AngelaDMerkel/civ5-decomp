// c5d-cflags: -/GL -/EHsc
#include <list>

// src: GUESS (confidence: low)
struct ListItem_00622a90
{
    int m_data[2];
};

// std::list<ListItem_00622a90>::_Incsize, emitted on its own.
template void std::list<ListItem_00622a90>::_Incsize(std::list<ListItem_00622a90>::size_type);
