// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

typedef std::list<std::pair<const std::string, unsigned int> > List_10004920;

// src: LIB 0x10004920
template void List_10004920::_Insert(List_10004920::const_iterator,
    const std::pair<const std::string, unsigned int>&);
