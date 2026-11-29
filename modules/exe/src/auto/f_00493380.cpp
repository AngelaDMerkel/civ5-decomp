#include <set>

// Another tree with a 4-byte value that the linker kept as its own copy; the element type
// is a stand-in.
// src: LIB 0x00493380
template void std::_Tree<std::_Tset_traits<unsigned int, std::less<unsigned int>, std::allocator<unsigned int>, false> >::const_iterator::_Inc();
