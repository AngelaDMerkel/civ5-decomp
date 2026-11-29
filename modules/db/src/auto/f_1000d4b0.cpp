// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>
#include <vector>

namespace Database { class Results; }

typedef std::list<std::pair<const std::string, Database::Results*> >::iterator ListIter_1000d4b0;
typedef std::vector<ListIter_1000d4b0> Buckets_1000d4b0;

// src: LIB 0x1000d4b0
template void Buckets_1000d4b0::_Insert_n(Buckets_1000d4b0::const_iterator,
    Buckets_1000d4b0::size_type, const ListIter_1000d4b0&);
