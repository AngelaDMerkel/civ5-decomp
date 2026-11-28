// c5d-cflags: -/EHsc -/GL
// c5d-pch: string sstream
#include <sstream>
#include <string>

// src: GUESS (confidence: low)
class Parser_100086e0 {
public:
    // src: GUESS 0x100086e0 (confidence: medium)
    bool ParseValue(bool& out, const std::string& text);
};

bool Parser_100086e0::ParseValue(bool& out, const std::string& text)
{
    std::stringstream ss;
    ss << text;
    if (!(ss >> out).fail()) {
        return true;
    }
    return false;
}
