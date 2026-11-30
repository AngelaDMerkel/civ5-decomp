// Finds the non-null value stored under a key in the object's (value, key) pairs.

// src: GUESS (confidence: low)
struct Pair_00852e60
{
    void* m_value;
    int m_key;
};

// src: GUESS (confidence: low)
class Owner_00852e60
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    // src: GUESS (confidence: low)
    virtual unsigned int GetCount(int kind);

    // src: GUESS (confidence: medium) [0x00852e60]
    void* FindByKey(int key);

    char m_pad04[0x80 - 4];
    // src: GUESS (confidence: low)
    Pair_00852e60* m_pairs;   // +0x80
};

void* Owner_00852e60::FindByKey(int key)
{
    unsigned int count = GetCount(6);
    for (unsigned int i = 0; i < count; ++i)
    {
        const Pair_00852e60& pair = m_pairs[i];
        if (pair.m_key == key && pair.m_value != 0)
            return pair.m_value;
    }
    return 0;
}
