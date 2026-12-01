// src: GUESS (confidence: low)
struct TileCoord_0050d300
{
    unsigned int x;
    unsigned int y;
};

// src: GUESS (confidence: low)
struct TileId_0050d300
{
    TileId_0050d300(short id) : m_id(id) {}

    short m_id;
};

// src: GUESS (confidence: low)
struct TileBlock_0050d300
{
    // src: GUESS (confidence: low)
    short m_uniform;
    short m_02;
    // src: GUESS (confidence: low)
    int m_value;
};

// src: GUESS (confidence: low)
class TileMap_0050d300
{
public:
    // src: GUESS (confidence: medium) [0x0050d300]
    TileId_0050d300 GetTile(const TileCoord_0050d300& coord) const;

    int m_00;
    int m_04;
    // src: GUESS (confidence: low)
    unsigned int m_blocksWide;
    int m_0C;
    // src: GUESS (confidence: low)
    TileBlock_0050d300* m_blocks;
    int m_14;
    int m_18;
    // src: GUESS (confidence: low)
    short* m_tiles;
};

TileId_0050d300 TileMap_0050d300::GetTile(const TileCoord_0050d300& coord) const
{
    const TileBlock_0050d300& block = m_blocks[(coord.y >> 6) * m_blocksWide + (coord.x >> 6)];
    if (block.m_uniform != 0)
        return TileId_0050d300((short)block.m_value);
    return TileId_0050d300(m_tiles[((((block.m_value << 6) + (coord.y & 0x3f)) << 6) + (coord.x & 0x3f))]);
}
