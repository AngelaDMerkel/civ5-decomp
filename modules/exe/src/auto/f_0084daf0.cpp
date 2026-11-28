#include <vector>

// src: GUESS (confidence: low)
class Valued_0084daf0 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    // src: GUESS (confidence: low)
    virtual float GetValue();
};

// src: GUESS (confidence: low)
struct ValueList_0084daf0 {
    char m_pad0[0x4c];
    // src: GUESS (confidence: low)
    std::vector<Valued_0084daf0*> m_values;     // +0x4c

    float GetValueAt(unsigned int i);
};

// The value of entry i, or 0 when i is out of range or the entry is empty.
// src: GUESS 0x0084daf0 (confidence: low)
float ValueList_0084daf0::GetValueAt(unsigned int i)
{
    if (i < m_values.size()) {
        Valued_0084daf0* p = m_values[i];
        if (p)
            return p->GetValue();
    }
    return 0.0f;
}
