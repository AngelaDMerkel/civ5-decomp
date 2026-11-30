// Advances a wrap-around cursor over a vector of 16-byte entries.
#include <vector>

// src: GUESS (confidence: low)
struct Entry_0063e440 {
    // src: GUESS (confidence: low)
    int m_data[4];
};

// src: GUESS (confidence: medium)
class Cursor_0063e440 {
public:
    // src: GUESS (confidence: high)
    int m_iIndex;
    // src: GUESS (confidence: low)
    int m_pad04;
    // src: GUESS (confidence: high)
    std::vector<Entry_0063e440> m_entries;

    // src: GUESS (confidence: medium) [0x0063e440]
    int Advance();
};

int Cursor_0063e440::Advance() {
    if (m_iIndex + 1 < (int)m_entries.size())
        m_iIndex++;
    else
        m_iIndex = 0;
    return m_iIndex;
}
