// c5d-cflags: -/EHsc +/GS- -/GL
// c5d-pch: string
#include <string>

// src: GUESS (confidence: low)
struct TextObj_10008480 {
    // src: GUESS (confidence: low)
    virtual void Slot0() = 0;
    // src: GUESS (confidence: low)
    virtual void GetSpan(const char*& outPtr, unsigned int& outLen) = 0;
    // src: GUESS 0x10008480 (confidence: medium)
    bool GetAsciiSpan(const char*& outPtr, unsigned int& outLen);
    // src: GUESS 0x100086e0 (confidence: medium)
    bool ParseValue(bool& out, const std::string& text);
    // src: GUESS 0x10009280 (confidence: medium)
    bool GetBool(bool& out);
};

bool TextObj_10008480::GetBool(bool& out) {
    std::string text;
    const char* ptr;
    unsigned int len;
    if (GetAsciiSpan(ptr, len)) {
        text.assign(ptr, len);
        char c = text.at(0);
        if (c == 't' || c == 'T') {
            out = true;
            return true;
        }
        if (c == 'f' || c == 'F') {
            out = false;
            return true;
        }
        return ParseValue(out, text);
    }
    return false;
}
