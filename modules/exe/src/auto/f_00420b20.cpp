#include <string.h>

// src: EXE [0x00a13f97]
extern "C" char aDefault_009dea08[];

// Reads from a byte buffer: a cursor and the bytes left.
// src: GUESS (confidence: low)
class BufferReader_00420b20 {
public:
    // Reads a NUL-terminated string in place; on overrun yields the default string,
    // empties the reader and fails.
    // src: GUESS 0x00420b20 (confidence: medium)
    bool ReadString(const char*& szOut);

private:
    // src: GUESS (confidence: medium)
    const char* m_pCursor;        // +0
    // src: GUESS (confidence: medium)
    unsigned int m_uiRemaining;   // +4
};

bool BufferReader_00420b20::ReadString(const char*& szOut)
{
    const char* pCursor = m_pCursor;
    szOut = pCursor;
    unsigned int uiSize = strlen(pCursor) + 1;
    if (uiSize > m_uiRemaining) {
        szOut = aDefault_009dea08;
        m_uiRemaining = 0;
        return false;
    }
    m_uiRemaining -= uiSize;
    m_pCursor = szOut + uiSize;
    return true;
}
