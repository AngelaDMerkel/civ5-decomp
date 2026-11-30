#pragma once
// c5d-vtable: 0x00b897ec

// A small polymorphic link that remembers its owner; registry singletons in
// 0x0048xxxx embed one after their own vtable.

// src: GUESS (confidence: low) [0x00b897ec]
class StaticLink_00b897ec
{
public:
    StaticLink_00b897ec(void* pOwner)
    {
        m_iNext = 0;
        m_iFlags = 0;
        m_pOwner = pOwner;
    }

    virtual void Unused0();

    int m_iNext;
    void* m_pOwner;
    int m_iFlags;
};

// src: GUESS (confidence: low)
template <class T>
struct StaticRef_00b897ec
{
    StaticRef_00b897ec(T* p) : m_p(p) {}

    T* m_p;
};
