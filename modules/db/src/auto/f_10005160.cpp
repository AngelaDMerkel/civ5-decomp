// c5d-cflags: -/EHsc -/GL
#include <list>
#include <string>
#include <vector>

typedef std::list<std::pair<const std::string, unsigned int> >::iterator ListIter_10005160;
typedef std::vector<ListIter_10005160> Buckets_10005160;

// src: LIB 0x10005160
template void Buckets_10005160::_Insert_n(Buckets_10005160::const_iterator,
    Buckets_10005160::size_type, const ListIter_10005160&);
