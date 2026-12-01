#include <vector>

// src: GUESS (confidence: low)
class UnkListener_005678c0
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
    // src: GUESS (confidence: low)
    virtual void OnUpdate(float delta, float time);
};

// src: GUESS (confidence: low)
struct UnkListenerSet_005678c0
{
    char m_pad0[0x4c];
    // src: GUESS (confidence: low)
    std::vector<UnkListener_005678c0*> m_listeners;
};

// src: GUESS (confidence: low)
class UnkTimer_005678c0
{
public:
    // src: GUESS (confidence: low) [0x005678c0]
    void Advance(float delta);

    char m_pad0[0x94];
    // src: GUESS (confidence: low)
    UnkListenerSet_005678c0* m_set;
    char m_pad98[0xf0 - 0x98];
    // src: GUESS (confidence: low)
    float m_time;
};

void UnkTimer_005678c0::Advance(float delta)
{
    UnkListenerSet_005678c0* set = m_set;
    if (set)
    {
        m_time += delta;
        for (std::vector<UnkListener_005678c0*>::iterator it = set->m_listeners.begin(); it != set->m_listeners.end(); ++it)
            (*it)->OnUpdate(delta, m_time);
    }
}
