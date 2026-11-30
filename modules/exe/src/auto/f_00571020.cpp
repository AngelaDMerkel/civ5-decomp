#include <new>

// src: GUESS (confidence: low)
struct Matrix_00571020
{
    float m[4][4];
};

// src: GUESS (confidence: low)
struct MatrixStack_00571020
{
    Matrix_00571020* m_pBase;
    Matrix_00571020* m_pTop;
    Matrix_00571020* m_pHigh;
};

// src: GUESS (confidence: low)
class MatrixOwner_00571020
{
public:
    // src: GUESS (confidence: low) [0x00571020]
    MatrixOwner_00571020& Push(const Matrix_00571020& m);

    char m_pad00[0x10];
    MatrixStack_00571020* m_pStack;
};

MatrixOwner_00571020& MatrixOwner_00571020::Push(const Matrix_00571020& m)
{
    if (m_pStack->m_pTop < m_pStack->m_pHigh) {
        *m_pStack->m_pTop = m;
        ++m_pStack->m_pTop;
    } else {
        new (m_pStack->m_pTop) Matrix_00571020(m);
        ++m_pStack->m_pTop;
        m_pStack->m_pHigh = m_pStack->m_pTop;
    }
    return *this;
}
