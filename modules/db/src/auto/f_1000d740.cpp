// c5d-cflags: -/EHsc -/GL
#include <list>
#include <vector>
#include <string>
namespace Database { class Results; }
// src: GUESS (confidence: low)
typedef std::list<std::pair<const std::string, Database::Results*> > BucketList_1000d740;

// src: LIB 0x1000d740
template void std::vector<BucketList_1000d740::iterator>::_Assign_n(
    size_type, const BucketList_1000d740::iterator&);
