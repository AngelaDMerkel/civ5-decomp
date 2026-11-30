#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class Registered_00486160
{
public:
    Registered_00486160() : m_kLink(this) {}

    virtual void Unused0();

    StaticLink_00b897ec m_kLink;
};

// src: GUESS (confidence: low) [0x00486160]
StaticRef_00b897ec<Registered_00486160>* GetInstance_00486160()
{
    static Registered_00486160 s_kInstance;
    static StaticRef_00b897ec<Registered_00486160> s_kRef(&s_kInstance);
    return &s_kRef;
}
