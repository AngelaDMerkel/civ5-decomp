#include <vector>

// src: GUESS (confidence: low)
class UnkPart_00502b10
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    // src: GUESS (confidence: low)
    virtual int IsReady(int stage);
};

// src: GUESS (confidence: low)
struct UnkAssembly_00502b10
{
    char m_pad0[0x70];
    // src: GUESS (confidence: low)
    std::vector<UnkPart_00502b10*> m_parts;
};

// src: GUESS (confidence: medium) [0x00502b10]
bool __stdcall AllPartsReady_00502b10(UnkAssembly_00502b10* assembly)
{
    if (!assembly)
        return false;
    if (assembly->m_parts.empty())
        return false;
    for (unsigned int i = 0; i < assembly->m_parts.size(); i++)
    {
        if (!assembly->m_parts[i]->IsReady(4))
            return false;
    }
    return true;
}
