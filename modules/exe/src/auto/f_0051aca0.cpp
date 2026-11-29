// A packed handle: a 28-bit id and a 3-bit type (all-ones id means none).
// src: GUESS (confidence: low)
struct Handle_0051aca0 {
    Handle_0051aca0() : m_uiId(0x0fffffff), m_uiType(0) {}

    // src: GUESS (confidence: medium)
    unsigned int m_uiId : 28;
    // src: GUESS (confidence: low)
    unsigned int m_uiType : 3;
    // src: GUESS (confidence: low)
    unsigned int m_bFlag : 1;
};

// Up to four handles kept inline.
// src: GUESS (confidence: low)
class HandleSet_0051aca0 {
public:
    // The stored handle with this id, or an empty handle.
    // src: GUESS 0x0051aca0 (confidence: medium)
    Handle_0051aca0 Find(unsigned int uiId) const;

private:
    Handle_0051aca0 m_aHandles[4];   // +0x00
    // src: GUESS (confidence: medium)
    unsigned int m_uiCount : 31;     // +0x10
    unsigned int m_bFlag : 1;
};

Handle_0051aca0 HandleSet_0051aca0::Find(unsigned int uiId) const
{
    for (unsigned int i = 0; i < m_uiCount; ++i) {
        if (m_aHandles[i].m_uiId == uiId) {
            return m_aHandles[i];
        }
    }
    return Handle_0051aca0();
}
