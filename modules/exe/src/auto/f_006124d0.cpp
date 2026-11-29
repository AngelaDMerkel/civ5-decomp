// src: GUESS (confidence: low)
struct Item8_006124d0
{
    char m_data[8];
};

// src: GUESS (confidence: low)
struct ItemArray_006124d0
{
    // src: GUESS (confidence: low)
    Item8_006124d0* m_data;
    // src: GUESS (confidence: low)
    int m_size;

    Item8_006124d0* End() { return &m_data[m_size]; }
    Item8_006124d0* At(int i) { return &m_data[i]; }
};

// src: GUESS (confidence: low)
struct List_006124d0
{
    char m_pad0[0x70];
    // src: GUESS (confidence: low)
    int m_current;
    char m_pad1[0x18];
    // src: GUESS (confidence: low)
    ItemArray_006124d0 m_items;

    Item8_006124d0* Current();
};

// src: GUESS (confidence: low) [0x006124d0]
Item8_006124d0* List_006124d0::Current()
{
    if (m_current == m_items.m_size)
        return m_items.End();
    return m_items.At(m_current);
}
