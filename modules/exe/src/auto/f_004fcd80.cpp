// Maps an offset into the object's chunk list (at +0x0c) to (chunk index, offset in chunk).

// src: GUESS (confidence: low)
struct Chunk_004fcd80
{
    int m_00;
    // src: GUESS (confidence: low)
    unsigned int m_size;   // +0x04
};

// src: GUESS (confidence: low)
class ChunkedData_004fcd80
{
public:
    // src: GUESS (confidence: medium) [0x004fcd80]
    bool Locate(unsigned int offset, int* outIndex, unsigned int* outOffset) const;

    char m_pad00[0x0c];
    // src: GUESS (confidence: low)
    Chunk_004fcd80** m_chunks;   // +0x0c
    // src: GUESS (confidence: low)
    unsigned int m_count;        // +0x10
};

bool ChunkedData_004fcd80::Locate(unsigned int offset, int* outIndex, unsigned int* outOffset) const
{
    int index = 0;
    unsigned int n = m_count;
    if (n != 0)
    {
        Chunk_004fcd80** chunk = m_chunks;
        do
        {
            unsigned int size = (*chunk)->m_size;
            --n;
            if (offset < size)
            {
                *outIndex = index;
                *outOffset = offset;
                return true;
            }
            offset -= size;
            ++index;
            ++chunk;
        } while (n != 0);
    }
    return false;
}
