// src: GUESS (confidence: low)
class EntrySink_0086c030
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    // src: GUESS (confidence: low)
    virtual bool SetPosition(float x, float y, float z);
    // src: GUESS (confidence: low)
    virtual bool SetSize(float width, float height);
    // src: GUESS (confidence: low)
    virtual bool SetValue(int value);
};

// src: GUESS (confidence: low)
struct EntryRecord_0086c030
{
    float m_x;
    float m_y;
    float m_z;
    float m_width;
    float m_height;
    int m_value;
};

// src: GUESS (confidence: low)
class EntryList_0086c030
{
public:
    bool ApplyEntry(int index);

private:
    char m_pad0[0x9c];
    // src: GUESS (confidence: low)
    EntrySink_0086c030* m_sink;          // +0x9c
    char m_padA0[0x3fe8 - 0xa0];
    // src: GUESS (confidence: low)
    int m_count;                         // +0x3fe8
    // src: GUESS (confidence: low)
    EntryRecord_0086c030* m_entries;     // +0x3fec
};

// src: GUESS (confidence: low)
bool EntryList_0086c030::ApplyEntry(int index)
{
    if (index < 0 || index >= m_count)
        return false;
    if (!m_sink->SetPosition(m_entries[index].m_x, m_entries[index].m_y, m_entries[index].m_z))
        return false;
    if (!m_sink->SetSize(m_entries[index].m_width, m_entries[index].m_height))
        return false;
    bool ok = m_sink->SetValue(m_entries[index].m_value) != 0;
    return ok;
}
