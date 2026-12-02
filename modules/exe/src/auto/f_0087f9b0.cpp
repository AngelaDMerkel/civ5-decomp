// Stores the new values (-1 leaves one unchanged) and, when flag 8 is set, passes
// them on to the global manager's handler (virtual slot 45).

// src: GUESS (confidence: low)
class Handler_0090e9c0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    // src: GUESS (confidence: low)
    virtual void SetParams(int id, int kind, int a, int b, float c);
};

// src: GUESS (confidence: low)
struct Manager_0090e9c0
{
    char m_pad0[0x9c];
    // src: GUESS (confidence: low)
    Handler_0090e9c0* m_handler;
};

// src: GUESS (confidence: low) [0x0606baf0]
extern Manager_0090e9c0* g_manager_0606baf0;

// src: GUESS (confidence: low)
class Reporter_0087f9b0
{
public:
    bool SetParams(int a, int b, float c);

    int m_00;
    // src: GUESS (confidence: low)
    int m_id;                 // +0x04
    char m_pad8[0x14 - 8];
    // src: GUESS (confidence: low)
    int m_kind;               // +0x14
    // src: GUESS (confidence: low)
    unsigned char m_flags;    // +0x18
    char m_pad19[0x28 - 0x19];
    // src: GUESS (confidence: low)
    bool m_locked;            // +0x28
    char m_pad29[0xe8 - 0x29];
    // src: GUESS (confidence: low)
    int m_a;                  // +0xe8
    // src: GUESS (confidence: low)
    int m_b;                  // +0xec
    // src: GUESS (confidence: low)
    float m_c;                // +0xf0
};

// src: GUESS (confidence: low)
bool Reporter_0087f9b0::SetParams(int a, int b, float c)
{
    unsigned char flags;
    if (!m_locked && ((flags = m_flags) & 1))
    {
        if ((float)a != -1.0f)
            m_a = a;
        if ((float)b != -1.0f)
            m_b = b;
        if (c != -1.0f)
            m_c = c;
        if (flags & 8)
            g_manager_0606baf0->m_handler->SetParams(m_id, m_kind, m_a, m_b, m_c);
        return true;
    }
    return false;
}
