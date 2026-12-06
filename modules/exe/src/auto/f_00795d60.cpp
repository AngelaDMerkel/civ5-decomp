// c5d-cflags: -/GL -/EHsc
#include <string.h>
#include <vector>

// src: GUESS (confidence: low)
struct NamedEntry_00795d60
{
    int m_data00;
    int m_data04;
    int m_data08;
    int m_data0C;
    char m_name[0x200];
    int m_data210;

    NamedEntry_00795d60(const NamedEntry_00795d60& o)
    {
        m_data210 = o.m_data210;
        m_data00 = o.m_data00;
        m_data04 = o.m_data04;
        m_data08 = o.m_data08;
        m_data0C = o.m_data0C;
        strcpy_s(m_name, sizeof(m_name), o.m_name);
    }
};

// src: GUESS (confidence: low)
void ForceNamedEntryVectorCopy_00795d60(std::vector<NamedEntry_00795d60>& dst, const std::vector<NamedEntry_00795d60>& src)
{
    new (&dst) std::vector<NamedEntry_00795d60>(src);
}
