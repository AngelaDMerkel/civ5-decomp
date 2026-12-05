// src: GUESS (confidence: low)
struct Item_00617760
{
    int m_v[11];
};

// src: GUESS (confidence: low)
template <class T, int N>
struct InlineArray_00617760
{
    T* m_data;
    int m_size;
    int m_capacity;
    T m_inline[N];
    int m_pad;

    InlineArray_00617760()
    {
        m_capacity = N;
        m_size = 0;
        m_data = m_inline;
    }
};

// src: GUESS (confidence: low)
struct FreeList_00617760
{
    unsigned int m_head;    // +0x00
    int m_count;            // +0x04
    int m_a;                // +0x08
    int m_b;                // +0x0c
    int m_c;                // +0x10
    int m_d;                // +0x14

    FreeList_00617760()
    {
        m_head = 0xfffffff;
        m_count = 0;
        m_b = 0;
        m_c = 0;
        m_a = 0;
        m_d = 0;
    }
};

// src: GUESS (confidence: low)
struct Range_00617760
{
    unsigned int m_first;
    unsigned int m_last;

    Range_00617760() : m_first(0xfffffff), m_last(0xfffffff) {}
};

// src: GUESS (confidence: low)
struct Bounds_00617760
{
    float m_minX;
    float m_minY;
    float m_maxX;
    float m_maxY;

    Bounds_00617760() : m_minX(0.0f), m_minY(0.0f), m_maxX(0.0f), m_maxY(0.0f) {}
};

// src: GUESS (confidence: low)
struct Slots_00617760
{
    int m_slot[4];  // +0x00
    int m_limit;    // +0x10

    Slots_00617760()
    {
        m_slot[0] = -1;
        m_slot[1] = -1;
        m_slot[2] = -1;
        m_slot[3] = -1;
        m_limit = 100;
    }
};

// src: GUESS (confidence: low)
struct Settings_00617760
{
    int m_mode;     // +0x00
    int m_a;        // +0x04
    int m_b;        // +0x08
    int m_c;        // +0x0c
    float m_f;      // +0x10

    Settings_00617760()
    {
        m_c = -1;
        m_mode = 2;
        m_a = 0;
        m_b = 0;
        m_f = 0.0f;
    }
};

// src: GUESS (confidence: low)
class Tracker_00617760
{
public:
    Tracker_00617760(const int& owner);

private:
    InlineArray_00617760<Item_00617760, 0x10> m_items;  // +0x000
    int m_owner;                // +0x2d0
    int m_target;               // +0x2d4
    Bounds_00617760 m_bounds;   // +0x2d8
    Slots_00617760 m_slots;         // +0x2e8
    Settings_00617760 m_settings;   // +0x2fc
    int m_i310;                 // +0x310
    int m_pad314;
    bool m_enabled;             // +0x318
    FreeList_00617760 m_free;   // +0x31c
    Range_00617760 m_range;     // +0x334
};

// src: GUESS (confidence: low) [0x00617760]
Tracker_00617760::Tracker_00617760(const int& owner)
    : m_owner(owner)
    , m_target(-1)
    , m_i310(0)
    , m_enabled(true)
{
}
