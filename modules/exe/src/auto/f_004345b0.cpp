#include <map>

// The linker folds every tree with this node layout (an 8-byte value) into one copy, so
// the element type is a stand-in.
// src: LIB 0x004345b0
template void std::_Tree<std::_Tmap_traits<int, int, std::less<int>, std::allocator<std::pair<const int, int> >, false> >::const_iterator::_Inc();
