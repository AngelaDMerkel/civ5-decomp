#include <vector>
#include <string.h>

// A named, intrusively counted object (name from vtable slot 4, count at +4).
// src: GUESS (confidence: low)
class Named_00481030 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    // src: GUESS (confidence: medium)
    virtual const char* GetName() const;

    // src: GUESS (confidence: medium)
    int m_iRefCount;   // +4
};

// A counted reference to a Named_00481030.
// src: GUESS (confidence: low)
class NamedRef_00481030 {
public:
    NamedRef_00481030() : m_p(0) {}
    NamedRef_00481030(Named_00481030* p) : m_p(p)
    {
        if (p != 0) {
            ++p->m_iRefCount;
        }
    }

    Named_00481030* m_p;
};

// src: GUESS (confidence: low)
class NamedList_00481030 {
public:
    // A reference to the object called szName, or an empty one.
    // src: GUESS 0x00481030 (confidence: medium)
    NamedRef_00481030 Find(const char* szName) const;

private:
    // src: GUESS (confidence: medium)
    std::vector<Named_00481030*> m_kItems;   // +0x00 (_Myfirst at +4)
};

NamedRef_00481030 NamedList_00481030::Find(const char* szName) const
{
    for (std::vector<Named_00481030*>::const_iterator it = m_kItems.begin(); it != m_kItems.end(); ++it) {
        if (strcmp((*it)->GetName(), szName) == 0) {
            return NamedRef_00481030(*it);
        }
    }
    return NamedRef_00481030();
}
