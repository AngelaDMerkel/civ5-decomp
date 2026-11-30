// src: GUESS (confidence: low)
struct Triple_004c05a0 {
    int m_00;
    int m_04;
    int m_08;

    Triple_004c05a0() : m_00(0), m_04(0), m_08(0) {}
};

// src: GUESS (confidence: low)
struct Vec3_004c05a0 {
    float x;
    float y;
    float z;

    Vec3_004c05a0() : x(0.0f), y(0.0f), z(0.0f) {}
};

// src: GUESS (confidence: low)
struct Handle_004c05a0 {
    int m_owner;
    int m_index;

    Handle_004c05a0() : m_owner(0), m_index(-1) {}
};

// src: GUESS (confidence: low)
struct TripleTable_004c05a0 {
    Handle_004c05a0 m_handle;
    Triple_004c05a0 m_header;
    Triple_004c05a0 m_entries[0x40];
    char m_314[0x100];
    int m_414;
    Vec3_004c05a0 m_min;
    Vec3_004c05a0 m_max;
    int m_430;
    int m_434;
    int m_438;

    TripleTable_004c05a0();
};

// src: GUESS (confidence: low) [0x004c05a0]
TripleTable_004c05a0::TripleTable_004c05a0()
    : m_414(0), m_430(1), m_434(0), m_438(0)
{
}
