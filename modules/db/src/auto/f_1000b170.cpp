// c5d-cflags: -/GL
// src: GUESS (confidence: low)
class XmlReader_1000b080
{
public:
    // src: GUESS (confidence: low) [0x1000b080]
    void Read(void* pSource);
};

// src: GUESS (confidence: low)
class XmlReaderOwner_1000b170
{
public:
    // src: GUESS (confidence: low) [0x1000b170]
    bool Read(void* pSource);

    int m_pad00;
    XmlReader_1000b080* m_pReader;
};

bool XmlReaderOwner_1000b170::Read(void* pSource)
{
    m_pReader->Read(pSource);
    return true;
}
