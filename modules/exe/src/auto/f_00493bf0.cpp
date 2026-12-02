// c5d-cflags: -/arch:SSE2 +/arch:SSE
// src: GUESS (confidence: low)
struct ChunkHeader_00493bf0
{
    int m_type;
    int m_version;
    // src: GUESS (confidence: low)
    int m_id;          // -1 marks the last chunk
    // src: GUESS (confidence: low)
    int m_size;        // bytes of data after this header
};

// src: GUESS (confidence: low)
class ChunkReader_00493bf0
{
public:
    int Next();

    int IsOpen() const { return m_flags & 2; }

    bool CanAdvance() const
    {
        if (!IsOpen())
            return false;
        if (m_flags & 1)
            return true;
        if ((unsigned int)(m_cursor - m_begin) >= m_length)
            return false;
        if (m_header.m_id == -1)
            return false;
        return true;
    }

    int AtEnd() const
    {
        if (m_flags & 1)
            return 0;
        if ((unsigned int)(m_cursor - m_begin) >= m_length)
            return 1;
        return m_header.m_id == -1;
    }

    char m_pad0[0x280];
    // src: GUESS (confidence: low)
    ChunkHeader_00493bf0 m_header;   // +0x280
    // src: GUESS (confidence: low)
    char* m_begin;                   // +0x290
    // src: GUESS (confidence: low)
    char* m_cursor;                  // +0x294
    // src: GUESS (confidence: low)
    unsigned int m_length;           // +0x298
    char m_pad29c[0x2b0 - 0x29c];
    // src: GUESS (confidence: low)
    unsigned int m_flags;            // +0x2b0
};

// Skips the current chunk's data and reads the next chunk header.
// src: GUESS (confidence: low)
int ChunkReader_00493bf0::Next()
{
    if (!CanAdvance())
        return 0;
    m_cursor += m_header.m_size;
    m_header = *(const ChunkHeader_00493bf0*)m_cursor;
    m_cursor += sizeof(ChunkHeader_00493bf0);
    return !AtEnd();
}
