#include <algorithm>

// src: GUESS (confidence: low)
struct Elem64_00570640
{
    int m_v[16];
};

// src: LIB (forces std::_Rotate<Elem64*, int, Elem64>)
void Rotate_00570640(Elem64_00570640* first, Elem64_00570640* mid, Elem64_00570640* last)
{
    std::rotate(first, mid, last);
}
