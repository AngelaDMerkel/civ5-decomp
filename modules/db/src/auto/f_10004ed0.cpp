// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

typedef std::list<std::pair<const std::string, int> > List_10004ed0;

// src: LIB 0x10004ed0
template void List_10004ed0::_Splice(List_10004ed0::const_iterator, List_10004ed0&,
    List_10004ed0::const_iterator, List_10004ed0::const_iterator, List_10004ed0::size_type, bool);
