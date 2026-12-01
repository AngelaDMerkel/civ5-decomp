// c5d-cflags: -/GL -/EHsc
#include <list>

// src: GUESS (confidence: low)
struct ListItem_004f1550
{
    int m_data[40];
};

// std::list<ListItem_004f1550>::_Incsize, emitted on its own.
template void std::list<ListItem_004f1550>::_Incsize(std::list<ListItem_004f1550>::size_type);
