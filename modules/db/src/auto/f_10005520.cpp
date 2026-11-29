// c5d-cflags: -/EHsc -/GL
#include <list>
#include <vector>
#include <string>

// src: GUESS (confidence: low)
typedef std::list<std::pair<const std::string, unsigned int> > BucketList_10005520;

// src: LIB 0x10005520
template void std::vector<BucketList_10005520::iterator>::_Assign_n(
    size_type, const BucketList_10005520::iterator&);
