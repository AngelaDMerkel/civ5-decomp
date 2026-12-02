// src: GUESS (confidence: low)
struct MeshEdge_0060f020
{
    char m_pad0[0x14];
    // src: GUESS (confidence: low)
    unsigned short m_vertexA;   // +0x14
    // src: GUESS (confidence: low)
    unsigned short m_vertexB;   // +0x16
    char m_pad18[0x38 - 0x18];
};

// src: GUESS (confidence: low)
struct MeshEdgeTable_0060f020
{
    char m_pad0[0xc4];
    // src: GUESS (confidence: low)
    MeshEdge_0060f020* m_edges;  // +0xc4
};

// An edge reference: low 28 bits index the edge table, bit 28 walks it backwards.
// src: GUESS (confidence: low)
struct MeshFace_0060f020
{
    char m_pad0[0xc];
    // src: GUESS (confidence: low)
    unsigned short m_edgeCount;  // +0x0c
    char m_pade[2];
    // src: GUESS (confidence: low)
    unsigned int m_edgeRefs[12]; // +0x10
};

// src: GUESS (confidence: low)
class MeshTopology_0060f020
{
public:
    bool IsFaceClosed(unsigned int face);

private:
    char m_pad0[0x30];
    // src: GUESS (confidence: low)
    MeshFace_0060f020* m_faces;      // +0x30
    char m_pad34[0x3c - 0x34];
    // src: GUESS (confidence: low)
    MeshEdgeTable_0060f020* m_table; // +0x3c
};

// src: GUESS (confidence: low)
bool MeshTopology_0060f020::IsFaceClosed(unsigned int face)
{
    MeshFace_0060f020& f = m_faces[face];
    MeshEdge_0060f020* edges = m_table->m_edges;
    unsigned int count = f.m_edgeCount;
    unsigned int lastRef = f.m_edgeRefs[count - 1];
    const MeshEdge_0060f020& last = edges[lastRef & 0xfffffff];
    unsigned int prevEnd;
    if (lastRef & 0x10000000)
        prevEnd = last.m_vertexA;
    else
        prevEnd = last.m_vertexB;
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int ref = f.m_edgeRefs[i];
        const MeshEdge_0060f020& e = edges[ref & 0xfffffff];
        unsigned int start;
        unsigned int end;
        if (ref & 0x10000000)
        {
            start = e.m_vertexB;
            end = e.m_vertexA;
        }
        else
        {
            end = e.m_vertexB;
            start = e.m_vertexA;
        }
        if (start != prevEnd)
            return false;
        prevEnd = end;
    }
    return true;
}
