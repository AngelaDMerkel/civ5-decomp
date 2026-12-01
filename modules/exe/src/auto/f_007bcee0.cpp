#include <vector>

// src: GUESS (confidence: low)
struct IntPair_007bcee0
{
    int x;
    int y;
};

// src: GUESS (confidence: low)
class Control_007bcee0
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
    // src: GUESS (confidence: low)
    virtual void SetPosition(int x, int y);
    virtual void v16();
    // src: GUESS (confidence: low)
    virtual const IntPair_007bcee0* GetPosition();
    // src: GUESS (confidence: low)
    virtual void SetSize(int w, int h);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    // src: GUESS (confidence: low)
    virtual const IntPair_007bcee0* GetSize();
};

// src: GUESS (confidence: low)
class HorizontalLayout_007bcee0
{
public:
    // src: GUESS (confidence: low) [0x007bcee0]
    void Arrange();

    char m_pad00[0x3c];
    std::vector<Control_007bcee0*> m_children; // +0x3c
};

void HorizontalLayout_007bcee0::Arrange()
{
    if (m_children.size() <= 1)
        return;
    int x = 0;
    for (std::vector<Control_007bcee0*>::iterator it = m_children.begin(); it != m_children.end(); ++it)
    {
        Control_007bcee0* c = *it;
        c->SetSize(c->GetSize()->x, c->GetSize()->y);
        const IntPair_007bcee0* pos = c->GetPosition();
        if (x == 0)
            x = c->GetPosition()->x;
        c->SetPosition(x, pos->y);
        x += c->GetSize()->x;
    }
}
