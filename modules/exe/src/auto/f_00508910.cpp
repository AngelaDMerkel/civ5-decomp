// c5d-cflags: -/GL +/GS- -/arch:SSE2 +/arch:SSE
// src: GUESS (confidence: low)
struct GridCell_00508910
{
    // src: GUESS (confidence: low)
    float m_value;
    // src: GUESS (confidence: low)
    float m_epsilon;
    // src: GUESS (confidence: low)
    union
    {
        unsigned char m_flags[4];
        unsigned int m_packed;
    };
};

// src: GUESS (confidence: low)
extern unsigned int g_gridSize_00a2a434;

// src: GUESS (confidence: low)
struct GridOwner_00508910
{
    char m_pad0[0x7e4];
    // src: GUESS (confidence: low)
    GridCell_00508910 (*m_cells)[64];

    void ResetCells();
};

// src: GUESS (confidence: low)
void GridOwner_00508910::ResetCells()
{
    GridCell_00508910 cell;
    cell.m_epsilon = 1e-6f;
    cell.m_value = 0.0f;
    cell.m_flags[0] = 4;
    cell.m_flags[1] = 3;
    cell.m_flags[2] = 0;
    cell.m_flags[3] = 0;
    for (unsigned int i = 0; i < g_gridSize_00a2a434; ++i)
    {
        for (unsigned int j = 0; j < g_gridSize_00a2a434; ++j)
        {
            m_cells[i][j] = cell;
        }
    }
}
