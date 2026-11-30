// Maps an offset into a sequence of chunks to (chunk index, offset within that chunk).

// src: GUESS (confidence: low)
struct Chunk_004fcd40
{
    int m_00;
    // src: GUESS (confidence: low)
    unsigned int m_size;   // +0x04
};

// src: GUESS (confidence: low)
class ChunkList_004fcd40
{
public:
    // src: GUESS (confidence: medium) [0x004fcd40]
    bool Locate(unsigned int offset, int* outIndex, unsigned int* outOffset) const;

    // src: GUESS (confidence: low)
    Chunk_004fcd40** m_chunks;   // +0x00
    // src: GUESS (confidence: low)
    unsigned int m_count;        // +0x04
};

bool ChunkList_004fcd40::Locate(unsigned int offset, int* outIndex, unsigned int* outOffset) const
{
    int index = 0;
    unsigned int n = m_count;
    if (n != 0)
    {
        Chunk_004fcd40** chunk = m_chunks;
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
