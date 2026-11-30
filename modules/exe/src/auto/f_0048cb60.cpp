#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class Registered_0048cb60
{
public:
    Registered_0048cb60() : m_kLink(this) {}

    virtual void Unused0();

    StaticLink_00b897ec m_kLink;
};

// src: GUESS (confidence: low) [0x0048cb60]
StaticRef_00b897ec<Registered_0048cb60>* GetInstance_0048cb60()
{
    static Registered_0048cb60 s_kInstance;
    static StaticRef_00b897ec<Registered_0048cb60> s_kRef(&s_kInstance);
    return &s_kRef;
}
