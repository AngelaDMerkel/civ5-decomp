// c5d-cflags: +/Oy- -/GL -/EHsc +/GS-
// c5d-pch: string vector
#include <string>
#include <vector>

// src: GUESS (confidence: low)
void ForceStringVectorPushBack_0040ec90(std::vector<std::string>& v, const std::string& s)
{
    v.push_back(s);
}
