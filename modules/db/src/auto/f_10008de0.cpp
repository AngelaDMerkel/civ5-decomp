// c5d-cflags: -/EHsc
#include <string>

// src: GUESS (confidence: low)
struct TextObj_10008480 {
    // src: GUESS (confidence: low)
    virtual void Slot0() = 0;
    // src: GUESS (confidence: low)
    virtual void GetSpan(const char*& outPtr, unsigned int& outLen) = 0;
    // src: GUESS 0x10008480 (confidence: medium)
    bool GetAsciiSpan(const char*& outPtr, unsigned int& outLen);
    // src: GUESS 0x10008de0 (confidence: medium)
    bool GetAsciiString(std::string& out);
};

bool TextObj_10008480::GetAsciiString(std::string& out) {
    const char* ptr;
    unsigned int len;
    if (GetAsciiSpan(ptr, len)) {
        out.assign(ptr, len);
        return true;
    }
    return false;
}
