#include <vector>
#include <algorithm>

// src: GUESS (confidence: low) [0x004b8e10]
void __cdecl FillBits_004b8e10(std::vector<bool>::iterator first, std::vector<bool>::iterator last, const bool& value)
{
    std::fill(first, last, value);
}
