// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

typedef std::list<std::pair<const std::string, unsigned int> > List_10004f40;

// src: LIB 0x10004f40
template void List_10004f40::_Splice(List_10004f40::const_iterator, List_10004f40&,
    List_10004f40::const_iterator, List_10004f40::const_iterator, List_10004f40::size_type, bool);
