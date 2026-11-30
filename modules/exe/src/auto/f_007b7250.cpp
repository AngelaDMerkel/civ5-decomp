// Destructor: frees the owned object and the GDI handle.

// src: SDK [0x00939204]
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* hObject);

// src: GUESS (confidence: low) [0x007b7250]
class Owned_007b7250 {
public:
    virtual ~Owned_007b7250();
};

// src: GUESS (confidence: low) [0x009ac720]
class Class_007b7250 {
public:
    // src: GUESS (confidence: low) [0x007b7250]
    virtual ~Class_007b7250();

    // src: GUESS (confidence: low) [0x007b7250]
    Owned_007b7250* m_pOwned;
    // src: GUESS (confidence: medium) [0x007b7250]
    void* m_hGdiObject;
    int m_c;
    int m_10;
};

Class_007b7250::~Class_007b7250() {
    m_c = 0;
    m_10 = 0;
    if (m_pOwned != 0) {
        delete m_pOwned;
        m_pOwned = 0;
    }
    if (m_hGdiObject != 0) {
        DeleteObject(m_hGdiObject);
        m_hGdiObject = 0;
    }
}
