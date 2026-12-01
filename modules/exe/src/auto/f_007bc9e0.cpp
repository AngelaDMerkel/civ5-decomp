#include <string>
#include <string.h>

// src: GUESS (confidence: medium) [0x007bc9e0]
class Obj7bc9e0 {
public:
    virtual void V0() {}
    virtual void V4() {}
    virtual void V8() {}
    virtual void Vc() {}
    virtual void V10() {}
    virtual void V14() {}
    virtual void V18() {}
    virtual void V1c() {}
    virtual void V20() {}
    virtual void V24() {}
    virtual void V28() {}
    virtual void V2c() {}
    virtual void V30() {}
    virtual void V34() {}
    virtual void V38() {}

    unsigned char pad4[0x60];
    int m_64;
    unsigned char pad68[0xc];
    std::string m_name;

    void SetName(const char* name);
};

// src: GUESS (confidence: medium) [0x007bc9e0]
void Obj7bc9e0::SetName(const char* name) {
    if (name && strcmp(m_name.c_str(), name) != 0) {
        m_name.assign(name);
        m_64 = 1;
        V38();
    }
}
