// src: SDK
struct Matrix_00664150 {
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

// src: SDK
inline void MatrixIdentity_00664150(Matrix_00664150* pOut)
{
    pOut->_12 = pOut->_13 = pOut->_14 = pOut->_21 = pOut->_23 = pOut->_24 =
    pOut->_31 = pOut->_32 = pOut->_34 = pOut->_41 = pOut->_42 = pOut->_43 = 0.0f;
    pOut->_11 = pOut->_22 = pOut->_33 = pOut->_44 = 1.0f;
}

// src: GUESS (confidence: low) [0x00664150]
void SetProjectionBasis_00664150(Matrix_00664150* pMatrix)
{
    MatrixIdentity_00664150(pMatrix);
    pMatrix->_13 = -1.0f;
    pMatrix->_23 = -1.0f;
    pMatrix->_33 = 0.0f;
}
