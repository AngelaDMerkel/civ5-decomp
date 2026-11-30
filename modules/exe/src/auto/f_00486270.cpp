#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class Registered_00486270
{
public:
    Registered_00486270() : m_kLink(this) {}

    virtual void Unused0();

    StaticLink_00b897ec m_kLink;
};

// src: GUESS (confidence: low) [0x00486270]
StaticRef_00b897ec<Registered_00486270>* GetInstance_00486270()
{
    static Registered_00486270 s_kInstance;
    static StaticRef_00b897ec<Registered_00486270> s_kRef(&s_kInstance);
    return &s_kRef;
}
