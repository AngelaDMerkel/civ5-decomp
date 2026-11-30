// c5d-cflags: +/Oy- +/hotpatch
// Throws an error object carrying two values.

// src: GUESS (confidence: low) [0x009d443c]
class Error_009d443c {
public:
    Error_009d443c(int a, int b) : m_a(a), m_b(b), m_c(0) {}
    virtual ~Error_009d443c() {}

    int m_a;
    int m_b;
    int m_c;
};

// src: GUESS (confidence: low) [0x00889bd0]
void __cdecl ThrowError_00889bd0(int a, int b) {
    throw Error_009d443c(a, b);
}
