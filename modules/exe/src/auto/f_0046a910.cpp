#include <set>

// The linker folds every tree with this node layout (a 4-byte value) into one copy, so
// the element type is a stand-in.
// src: LIB 0x0046a910
template void std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::const_iterator::_Inc();
