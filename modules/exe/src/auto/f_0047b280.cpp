// c5d-cflags: -/EHsc +/GS-
#include <sstream>

// Parses the first len characters of text as a T; false if that fails.
// src: GUESS (confidence: medium)
template <class T>
bool __stdcall ParseValue(T& out, const char* text, int len)
{
    std::stringstream ss;
    ss.write(text, len);
    if (!(ss >> out).fail()) {
        return true;
    }
    return false;
}

// src: GUESS 0x0047b280 (confidence: medium)
template bool __stdcall ParseValue<unsigned int>(unsigned int& out, const char* text, int len);
