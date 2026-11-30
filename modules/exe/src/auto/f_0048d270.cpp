#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class Registered_0048d270
{
public:
    Registered_0048d270() : m_kLink(this) {}

    virtual void Unused0();

    StaticLink_00b897ec m_kLink;
};

// src: GUESS (confidence: low) [0x0048d270]
StaticRef_00b897ec<Registered_0048d270>* GetInstance_0048d270()
{
    static Registered_0048d270 s_kInstance;
    static StaticRef_00b897ec<Registered_0048d270> s_kRef(&s_kInstance);
    return &s_kRef;
}
