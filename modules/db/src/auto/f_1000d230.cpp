// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

namespace Database { class Results; }

typedef std::list<std::pair<const std::string, Database::Results*> > List_1000d230;

// src: LIB 0x1000d230
template void List_1000d230::_Insert<List_1000d230::const_iterator>(List_1000d230::const_iterator,
    List_1000d230::const_iterator, List_1000d230::const_iterator, std::forward_iterator_tag);
