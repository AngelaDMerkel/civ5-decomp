// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>

namespace Database { class Results; }

typedef std::list<std::pair<const std::string, Database::Results*> > List_1000d440;

// src: LIB 0x1000d440
template void List_1000d440::_Splice(List_1000d440::const_iterator, List_1000d440&,
    List_1000d440::const_iterator, List_1000d440::const_iterator, List_1000d440::size_type, bool);
