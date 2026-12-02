// src: GUESS (confidence: low)
struct AreaCell_00516320
{
    // src: GUESS (confidence: low)
    unsigned int m_flags;
    char m_pad4;
    // src: GUESS (confidence: low)
    bool m_used;          // +0x05
    char m_pad6[2];
};

// src: GUESS (confidence: low)
struct Area_00516320
{
    char m_pad0[0x94];
    // src: GUESS (confidence: low)
    int m_rows;                           // +0x94
    // src: GUESS (confidence: low)
    int m_cols;                           // +0x98
    // src: GUESS (confidence: low)
    AreaCell_00516320 m_cells[16][10];    // +0x9c
};

// Classifies an area by the kinds of cells in use: 1 only kind A, 2 only kind C,
// 0 kind B without kind A, 4 anything else.
// src: GUESS (confidence: low)
int __cdecl ClassifyArea_00516320(const Area_00516320* area)
{
    int kindA = 0;
    int kindB = 0;
    int kindC = 0;
    int rows = area->m_rows;
    int cols = area->m_cols;
    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < cols; ++col)
        {
            const AreaCell_00516320& cell = area->m_cells[col][row];
            if (cell.m_used)
            {
                if (cell.m_flags & 0xf3ef9fff)
                    ++kindB;
                else if (cell.m_flags & 0xc102000)
                    ++kindA;
                else if (cell.m_flags & 0x4000)
                    ++kindC;
            }
        }
    }
    if (kindA != 0 && kindB == 0 && kindC == 0)
        return 1;
    if (kindC != 0)
    {
        if (kindB == 0 && kindA == 0)
            return 2;
        return 4;
    }
    if (kindB != 0 && kindA == 0)
        return 0;
    return 4;
}
