// src: GUESS (confidence: low)
struct TableA_00823010 {
    int m_index;
    char m_04[0x2c];
};

// src: GUESS (confidence: low)
struct CellB_00823010 {
    int m_index;
    int m_04[4];
};

// src: GUESS (confidence: low)
struct RowB_00823010 {
    CellB_00823010 m_cells[65];
    char m_514[0x0c];
};

// src: GUESS (confidence: low)
struct CellC_00823010 {
    int m_value;
    int m_04;
    int m_08;
};

// src: GUESS (confidence: low) [0x04adb064]
extern TableA_00823010 g_tableA_04adb064[];
// src: GUESS (confidence: low) [0x05baf480]
extern RowB_00823010 g_tableB_05baf480[];
// src: GUESS (confidence: low) [0x02cdaea0]
extern CellC_00823010 g_tableC_02cdaea0[][29];
// src: GUESS (confidence: low) [0x02e96d78]
extern int g_flagsX_02e96d78[];
// src: GUESS (confidence: low) [0x02e96d00]
extern int g_flagsY_02e96d00[];

// src: GUESS (confidence: low)
class TableQuery_00823010 {
public:
    bool Check(int a, int b, int c);
};

// src: GUESS (confidence: low) [0x00823010]
bool TableQuery_00823010::Check(int a, int b, int c)
{
    int k = g_tableB_05baf480[g_tableA_04adb064[b].m_index].m_cells[c].m_index;
    if (g_tableC_02cdaea0[k][a].m_value == 0)
        return g_flagsX_02e96d78[a] != 0 || g_flagsY_02e96d00[a] != 0;
    return true;
}
