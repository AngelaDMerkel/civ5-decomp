// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

typedef std::list<std::pair<const std::string, int> > List_10004870;

// src: LIB 0x10004870
template void List_10004870::_Insert(List_10004870::const_iterator,
    const std::pair<const std::string, int>&);
