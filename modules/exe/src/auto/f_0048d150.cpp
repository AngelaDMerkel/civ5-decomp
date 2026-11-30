#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class Registered_0048d150
{
public:
    Registered_0048d150() : m_kLink(this) {}

    virtual void Unused0();

    StaticLink_00b897ec m_kLink;
};

// src: GUESS (confidence: low) [0x0048d150]
StaticRef_00b897ec<Registered_0048d150>* GetInstance_0048d150()
{
    static Registered_0048d150 s_kInstance;
    static StaticRef_00b897ec<Registered_0048d150> s_kRef(&s_kInstance);
    return &s_kRef;
}
