// src: GUESS (confidence: low)
struct ErrorSource_00478b40
{
    char m_pad[4];
    // src: GUESS (confidence: low)
    int m_code;
};

// src: GUESS (confidence: low)
struct Error_00478b40
{
    explicit Error_00478b40(int code) : m_code(code) {}
    virtual ~Error_00478b40();

    // src: GUESS (confidence: low)
    int m_code;
};

// src: GUESS (confidence: low)
struct Thrower_00478b40
{
    void ThrowError(const ErrorSource_00478b40* source);
};

// src: GUESS (confidence: low) [0x00478b40]
void Thrower_00478b40::ThrowError(const ErrorSource_00478b40* source)
{
    throw Error_00478b40(source->m_code);
}
