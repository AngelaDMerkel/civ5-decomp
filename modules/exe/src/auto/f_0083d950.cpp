// src: GUESS (confidence: low)
struct Bucket_0083d950 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_count;
    void** m_items;
};

// src: GUESS (confidence: low)
struct BucketTable_0083d950 {
    int m_count;
    Bucket_0083d950** m_buckets;
};

// src: GUESS (confidence: low)
struct BucketIter_0083d950 {
    int m_00;
    int m_bucket;
    int m_item;
    int m_0c;
    BucketTable_0083d950* m_table;

    void* Next();
};

// src: GUESS (confidence: low) [0x0083d950]
void* BucketIter_0083d950::Next()
{
    void* item = m_table->m_buckets[m_bucket]->m_items[m_item];
    ++m_item;
    if (m_item >= m_table->m_buckets[m_bucket]->m_count)
    {
        ++m_bucket;
        m_item = 0;
    }
    while (m_bucket < m_table->m_count && m_table->m_buckets[m_bucket]->m_count == 0)
        ++m_bucket;
    return item;
}
