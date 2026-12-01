// src: GUESS (confidence: low)
inline unsigned int Log2_00466d20(unsigned int v)
{
    unsigned int n = 0;
    while (v > 0)
    {
        v >>= 1;
        ++n;
    }
    return n - 1;
}

// src: GUESS (confidence: low)
struct TileLayout_00466d20
{
    // src: GUESS (confidence: low) [0x00466d20]
    TileLayout_00466d20(unsigned int width, unsigned int height, unsigned int tileSize, unsigned int blockSize,
                        unsigned int a, unsigned int b, unsigned char c, unsigned char d, unsigned char e);

    unsigned int m_width;
    unsigned int m_height;
    unsigned int m_tileSize;
    unsigned int m_blockSize;
    unsigned int m_a;
    unsigned int m_b;
    unsigned char m_c;
    unsigned char m_d;
    unsigned char m_e;
    unsigned int m_tilesX;
    unsigned int m_blocksX;
    unsigned int m_blocksPerTile;
    unsigned int m_blocksY;
    unsigned int m_tilesY;
    unsigned int m_blockShift;
    unsigned int m_tileShift;
    unsigned int m_aspect;
};

TileLayout_00466d20::TileLayout_00466d20(unsigned int width, unsigned int height, unsigned int tileSize,
                                         unsigned int blockSize, unsigned int a, unsigned int b, unsigned char c,
                                         unsigned char d, unsigned char e)
{
    m_a = a;
    m_b = b;
    m_c = c;
    m_d = d;
    m_e = e;
    m_width = width;
    m_height = height;
    m_tileSize = tileSize;
    m_blockSize = blockSize;
    m_tilesX = width / tileSize;
    m_blocksX = width / blockSize;
    m_blocksPerTile = tileSize / blockSize;
    m_blocksY = height / blockSize;
    m_tilesY = height / tileSize;
    m_blockShift = Log2_00466d20(blockSize);
    m_tileShift = Log2_00466d20(tileSize);
    m_aspect = a / b;
}
