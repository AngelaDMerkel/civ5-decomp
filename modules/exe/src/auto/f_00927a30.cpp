// Dynamic initializer of a static object whose constructor stores nothing:
// only its exit-time destructor gets registered.
// c5d-review: the constructor's unused 8-byte-aligned local reproduces the original's
// `and esp, -8` frame; the real constructor's dead aligned temporary is unknown.

// src: GUESS (confidence: low)
class Static_00b48718 {
public:
    // src: GUESS (confidence: low)
    char m_data[0x90];

    Static_00b48718() { __declspec(align(8)) char scratch[8]; (void)scratch; }
    // src: GUESS (confidence: medium) [0x00404db0]
    ~Static_00b48718();
};

// src: GUESS (confidence: low) [0x00b48718]
Static_00b48718 g_static_00b48718;
