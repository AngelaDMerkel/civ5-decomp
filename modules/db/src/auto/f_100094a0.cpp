// c5d-cflags: -/EHsc +/GS- -/GL
#include <string>

// src: GUESS (confidence: low)
struct TextObj_10008480 {
    // src: GUESS (confidence: low)
    virtual void Slot0() = 0;
    // src: GUESS (confidence: low)
    virtual void GetSpan(const char*& outPtr, unsigned int& outLen) = 0;
    // src: GUESS 0x10008480 (confidence: medium)
    bool GetAsciiSpan(const char*& outPtr, unsigned int& outLen);
    // src: GUESS 0x100088e0 (confidence: medium)
    bool ParseValue(short& out, const std::string& text);
    // src: GUESS 0x100094a0 (confidence: medium)
    bool GetShort(short& out);
};

bool TextObj_10008480::GetShort(short& out) {
    std::string text;
    const char* ptr;
    unsigned int len;
    if (GetAsciiSpan(ptr, len)) {
        text.assign(ptr, len);
        return ParseValue(out, text);
    }
    return false;
}
