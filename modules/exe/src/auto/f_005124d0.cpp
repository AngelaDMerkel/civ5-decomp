// src: GUESS (confidence: low)
struct Grid_005124d0
{
    char m_pad00[0x18];
    int* m_piCells;
    int m_iStride;
};

// src: GUESS (confidence: low)
class GridIterator_005124d0
{
public:
    // src: GUESS (confidence: low) [0x005124d0]
    void SkipEmpty();

    int m_iMinX;
    int m_iMinY;
    int m_iMaxX;
    int m_iMaxY;
    int m_iX;
    int m_iY;
    char m_pad18[0x10];
    Grid_005124d0* m_pGrid;
    int m_iCurrent;
};

void GridIterator_005124d0::SkipEmpty()
{
    while (m_iCurrent == 0x0fffffff) {
        m_iX += 1;
        if (m_iX >= m_iMaxX) {
            m_iX = m_iMinX;
            m_iY += 1;
            if (m_iY >= m_iMaxY) {
                m_iCurrent = 0x0fffffff;
                return;
            }
        }
        m_iCurrent = m_pGrid->m_piCells[m_pGrid->m_iStride * m_iY + m_iX];
    }
}
