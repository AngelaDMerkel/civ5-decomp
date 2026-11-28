// c5d-cflags: -/EHsc -/GL
// c5d-pch: string sstream
#include <sstream>
#include <string>

// src: GUESS (confidence: low)
class Parser_10008760 {
public:
    // src: GUESS 0x10008760 (confidence: medium)
    bool ParseValue(double& out, const std::string& text);
};

bool Parser_10008760::ParseValue(double& out, const std::string& text)
{
    std::stringstream ss;
    ss << text;
    if (!(ss >> out).fail()) {
        return true;
    }
    return false;
}
