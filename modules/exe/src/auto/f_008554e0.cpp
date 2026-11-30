// std::vector<Record_008554e0>::erase(iterator) for a 0x44-byte record.

#include <vector>

// src: GUESS (confidence: low)
struct Record_008554e0
{
    int m_data[0x11];
};

// src: LIB [0x008554e0]
template std::vector<Record_008554e0>::iterator
std::vector<Record_008554e0>::erase(std::vector<Record_008554e0>::const_iterator);
