#include <vector>

// src: GUESS (confidence: low) [0x05df4810]
extern unsigned char g_uDisabledPasses_05df4810;

// src: GUESS (confidence: low)
struct Item_0084e240
{
    char m_pad[0x28];
};

// src: GUESS (confidence: low)
class Renderer_0084e240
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
    virtual void PassA(Item_0084e240* item);
    virtual void v10();
    virtual void PassB(Item_0084e240* item);

    // src: GUESS (confidence: low) [0x0084e240]
    void RenderItems();

    char m_pad04[0x60];
    Item_0084e240* m_pBegin;
    Item_0084e240* m_pEnd;
    char m_pad6c[0x69];
    unsigned char m_uDisabledPasses;
};

void Renderer_0084e240::RenderItems()
{
    for (Item_0084e240* it = m_pBegin; it != m_pEnd; ++it) {
        if (!(g_uDisabledPasses_05df4810 & 1) && !(m_uDisabledPasses & 1))
            PassA(it);
        if (!(g_uDisabledPasses_05df4810 & 4) && !(m_uDisabledPasses & 4))
            PassB(it);
    }
}
