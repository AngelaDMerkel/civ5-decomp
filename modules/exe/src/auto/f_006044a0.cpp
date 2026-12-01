// src: GUESS (confidence: low)
struct ListRecord_006044a0
{
    // src: GUESS (confidence: low)
    int m_next;
    // src: GUESS (confidence: low)
    int m_prev;
    char m_pad08[0xfc - 0x08];
};

// src: GUESS (confidence: low)
struct ListStore_006044a0
{
    int m_00;
    int m_04;
    // src: GUESS (confidence: low)
    ListRecord_006044a0* m_records;
};

// src: GUESS (confidence: low)
class LinkedList_006044a0
{
public:
    // Links record `index` in front of record `before` (0xfffffff = none).
    // src: GUESS (confidence: low) [0x006044a0]
    void InsertBefore(int index, int before);

    // src: GUESS (confidence: low)
    ListStore_006044a0* m_store;
};

void LinkedList_006044a0::InsertBefore(int index, int before)
{
    ListRecord_006044a0* records = m_store->m_records;
    ListRecord_006044a0& record = records[index];
    if (before == 0xfffffff)
    {
        record.m_prev = before;
        record.m_next = before;
        return;
    }
    ListRecord_006044a0& other = records[before];
    int next = other.m_next & 0x7fffffff;
    record.m_prev = before;
    record.m_next = next;
    if (next != 0xfffffff)
        m_store->m_records[next].m_prev = index;
    other.m_next = index;
}
