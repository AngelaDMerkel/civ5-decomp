// c5d-cflags: -/EHsc +/GS-
// src: GUESS (confidence: low)
struct XmlAttr_10009840
{
    // src: GUESS (confidence: high) [0x10009840]
    XmlAttr_10009840* FindAttr(const unsigned char* name, unsigned int len, bool caseSensitive);
};

// A handle wrapping one node of the XML tree.
// src: GUESS (confidence: low)
struct XmlHandle_1000a4c0
{
    int m_pad00;
    XmlAttr_10009840* m_node;  // +4

    // src: GUESS 0x1000a4c0 (confidence: medium)
    bool GetAttribute(XmlHandle_1000a4c0& out, const unsigned char* name, unsigned int len);
};

bool XmlHandle_1000a4c0::GetAttribute(XmlHandle_1000a4c0& out, const unsigned char* name, unsigned int len)
{
    if (m_node)
    {
        XmlAttr_10009840* found = m_node->FindAttr(name, len, true);
        if (found)
        {
            out.m_node = found;
            return true;
        }
    }
    return false;
}
