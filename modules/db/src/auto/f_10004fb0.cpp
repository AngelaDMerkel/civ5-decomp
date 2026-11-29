// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>
#include <vector>

typedef std::list<std::pair<const std::string, int> >::iterator ListIter_10004fb0;
typedef std::vector<ListIter_10004fb0> Buckets_10004fb0;

// src: LIB 0x10004fb0
template void Buckets_10004fb0::_Insert_n(Buckets_10004fb0::const_iterator,
    Buckets_10004fb0::size_type, const ListIter_10004fb0&);
