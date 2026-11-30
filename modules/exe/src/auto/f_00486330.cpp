#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class Registered_00486330
{
public:
    Registered_00486330() : m_kLink(this) {}

    virtual void Unused0();

    StaticLink_00b897ec m_kLink;
};

// src: GUESS (confidence: low) [0x00486330]
StaticRef_00b897ec<Registered_00486330>* GetInstance_00486330()
{
    static Registered_00486330 s_kInstance;
    static StaticRef_00b897ec<Registered_00486330> s_kRef(&s_kInstance);
    return &s_kRef;
}
