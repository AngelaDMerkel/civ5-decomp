#include <vector>

// src: GUESS (confidence: low)
class UnkChild_00468910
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
    // src: GUESS (confidence: low)
    virtual void Release(int flags);
};

// src: GUESS (confidence: low)
class Vtbl_00a1a6a8
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    // src: GUESS (confidence: medium) [0x00468910]
    virtual bool RemoveChild(UnkChild_00468910* child);

    // src: GUESS (confidence: low)
    std::vector<UnkChild_00468910*> m_children;
};

bool Vtbl_00a1a6a8::RemoveChild(UnkChild_00468910* child)
{
    for (std::vector<UnkChild_00468910*>::iterator it = m_children.begin(); it != m_children.end(); ++it)
    {
        if (*it == child)
        {
            if (*it)
                (*it)->Release(1);
            m_children.erase(it);
            return true;
        }
    }
    return false;
}
