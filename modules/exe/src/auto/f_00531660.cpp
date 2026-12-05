// src: GUESS (confidence: low)
struct Triple_00531660
{
    int m_a;
    int m_b;
    int m_c;

    Triple_00531660() : m_a(0), m_b(0), m_c(0) {}
};

// src: GUESS (confidence: low)
struct Pair_00531660
{
    int m_a;
    int m_b;

    Pair_00531660() { m_a = m_b = 0; }
};

// src: GUESS (confidence: low)
struct Vec3_00531660
{
    float x;
    float y;
    float z;

    Vec3_00531660() : x(0.0f), y(0.0f), z(0.0f) {}
};

// src: GUESS (confidence: low)
struct CallbackData_00531660
{
    CallbackData_00531660() : m_data(0) {}

    int m_data;
};

// src: GUESS (confidence: low)
class Callback_00957e58 : public CallbackData_00531660
{
public:
    // src: GUESS (confidence: low)
    virtual void Invoke();
};

// src: GUESS (confidence: low)
class Callback_00957e5c : public CallbackData_00531660
{
public:
    // src: GUESS (confidence: low)
    virtual void Invoke();
};

// src: GUESS (confidence: low)
struct Handler_00531660
{
    float m_x; // +0x00
    float m_y; // +0x04
    float m_z; // +0x08
    char m_pad0c[0x1c - 0x0c];
    Callback_00957e58 m_callback; // +0x1c

    Handler_00531660()
    {
        m_x = 0.0f;
        m_y = 0.0f;
        m_z = 0.0f;
    }
};

// src: GUESS (confidence: low)
class Unk_00531660
{
public:
    Unk_00531660();

    int m_pad00;
    Triple_00531660 m_slots[16];   // +0x04
    char m_padc4[0xd4 - 0xc4];
    Pair_00531660 m_pair0;         // +0xd4
    Pair_00531660 m_pair1;         // +0xdc
    Pair_00531660 m_pair2;         // +0xe4
    char m_padec[0x10c - 0xec];
    Vec3_00531660 m_vec0;          // +0x10c
    Vec3_00531660 m_vec1;          // +0x118
    Handler_00531660 m_handler;    // +0x124
    char m_pad148[0x1e4 - 0x148];
    Callback_00957e5c m_callbackB; // +0x1e4
};

// src: GUESS 0x00531660 (confidence: low)
Unk_00531660::Unk_00531660()
{
}
