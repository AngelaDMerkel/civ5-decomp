// Virtual slot 0 of vtable 0x00a1b42c: reports the held entry's name (an empty string
// when it has none) and, when it has a name, its value.

// src: GUESS (confidence: low) [0x06027a70]
extern const char g_emptyString_06027a70[];

// src: GUESS (confidence: low)
struct Entry_0047a5b0
{
    // src: GUESS (confidence: low)
    const char* m_name;   // +0x00
    int m_04;
    // src: GUESS (confidence: low)
    int m_value;          // +0x08
};

// src: GUESS (confidence: low)
class EntryRef_0047a5b0
{
public:
    // src: GUESS (confidence: low) [0x0047a5b0]
    virtual bool Get(const char** outName, int* outValue);

    // src: GUESS (confidence: low)
    Entry_0047a5b0* m_entry;   // +0x04
};

bool EntryRef_0047a5b0::Get(const char** outName, int* outValue)
{
    if (m_entry != 0)
    {
        const char* name = m_entry->m_name;
        if (name == 0)
            name = g_emptyString_06027a70;
        *outName = name;
        *outValue = m_entry->m_name != 0 ? m_entry->m_value : 0;
        return true;
    }
    return false;
}
