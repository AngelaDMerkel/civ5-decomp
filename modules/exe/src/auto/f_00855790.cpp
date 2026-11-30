#include <vector>

// src: GUESS (confidence: low)
class Shared_00855790 {
public:
    virtual ~Shared_00855790();
    // src: GUESS (confidence: low)
    int m_iRefs;     // +0x4
};

// src: GUESS (confidence: low)
struct SharedRef_00855790 {
    // src: GUESS (confidence: low)
    Shared_00855790* m_p;

    ~SharedRef_00855790()
    {
        Shared_00855790* p = m_p;
        if (p)
        {
            --p->m_iRefs;
            if (p->m_iRefs <= 0)
                delete p;
        }
    }
};

// src: GUESS (confidence: low)
struct Entry_00855790 {
    unsigned char m_pad0[0x104];
    // src: GUESS (confidence: low)
    SharedRef_00855790 m_kRef;   // +0x104
};

// src: GUESS (confidence: low)
void ForceDestroy_00855790(std::vector<Entry_00855790>& v)
{
    v.clear();
}
