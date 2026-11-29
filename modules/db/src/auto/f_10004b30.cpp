// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

typedef std::list<std::pair<const std::string, int> > List_10004b30;

// src: LIB 0x10004b30
template void List_10004b30::_Insert<List_10004b30::const_iterator>(List_10004b30::const_iterator,
    List_10004b30::const_iterator, List_10004b30::const_iterator, std::forward_iterator_tag);
