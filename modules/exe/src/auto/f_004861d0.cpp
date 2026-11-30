#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class Registered_004861d0
{
public:
    Registered_004861d0() : m_kLink(this) {}

    virtual void Unused0();

    StaticLink_00b897ec m_kLink;
};

// src: GUESS (confidence: low) [0x004861d0]
StaticRef_00b897ec<Registered_004861d0>* GetInstance_004861d0()
{
    static Registered_004861d0 s_kInstance;
    static StaticRef_00b897ec<Registered_004861d0> s_kRef(&s_kInstance);
    return &s_kRef;
}
