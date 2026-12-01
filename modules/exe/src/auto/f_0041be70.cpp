// c5d-cflags: +/Oy-

// src: GUESS (confidence: low)
struct UnkEntry18_0041be70
{
    int m_00;
    // src: GUESS (confidence: low)
    int m_value;
    int m_08[4];
};

// src: GUESS (confidence: low)
struct UnkArray_0041be70
{
    // src: GUESS (confidence: low)
    UnkEntry18_0041be70* m_entries;
    int m_04[3];
    // src: GUESS (confidence: low)
    int m_count;
};

// src: GUESS (confidence: medium) [0x0041be70]
int SumValues_0041be70(const UnkArray_0041be70* array)
{
    int sum = 0;
    for (unsigned int i = 0; i < (unsigned int)array->m_count; i++)
        sum += array->m_entries[i].m_value;
    return sum;
}
