// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

typedef std::list<std::pair<const std::string, unsigned int> > List_10004bc0;

// src: LIB 0x10004bc0
template void List_10004bc0::_Insert<List_10004bc0::const_iterator>(List_10004bc0::const_iterator,
    List_10004bc0::const_iterator, List_10004bc0::const_iterator, std::forward_iterator_tag);
