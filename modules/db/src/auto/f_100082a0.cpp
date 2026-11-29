// c5d-cflags: -/EHsc
#include <string>

// src: GUESS (confidence: low)
struct TextObj_10008230 {

    // src: GUESS (confidence: low)
    virtual void GetSpan(const char*& outPtr, unsigned int& outLen) = 0;
    // src: GUESS 0x10008230 (confidence: medium)
    bool GetAsciiSpan(const char*& outPtr, unsigned int& outLen);
    // src: GUESS 0x100082a0 (confidence: medium)
    bool GetAsciiString(std::string& out);
};

bool TextObj_10008230::GetAsciiString(std::string& out) {
    const char* ptr;
    unsigned int len;
    if (GetAsciiSpan(ptr, len)) {
        out.assign(ptr, len);
        return true;
    }
    return false;
}
