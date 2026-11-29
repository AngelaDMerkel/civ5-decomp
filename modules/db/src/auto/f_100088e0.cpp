// c5d-cflags: -/EHsc -/GL
// c5d-pch: string sstream
#include <sstream>
#include <string>

// src: GUESS (confidence: low)
class Parser_100088e0 {
public:
    // src: GUESS 0x100088e0 (confidence: medium)
    bool ParseValue(short& out, const std::string& text);
};

bool Parser_100088e0::ParseValue(short& out, const std::string& text)
{
    std::stringstream ss;
    ss << text;
    if (!(ss >> out).fail()) {
        return true;
    }
    return false;
}
