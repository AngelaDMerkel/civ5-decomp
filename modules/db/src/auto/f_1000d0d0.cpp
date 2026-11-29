// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

namespace Database { class Results; }

typedef std::list<std::pair<const std::string, Database::Results*> > List_1000d0d0;

// src: LIB 0x1000d0d0
template void List_1000d0d0::_Insert(List_1000d0d0::const_iterator,
    const std::pair<const std::string, Database::Results*>&);
