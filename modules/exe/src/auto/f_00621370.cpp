// src: GUESS (confidence: low)
struct CountedString_00621370
{
    const char* m_data;

    unsigned int GetLength() const { return ((const unsigned int*)m_data)[-2]; }
};

// src: GUESS (confidence: medium) [0x00621370]
bool ParseHexShort_00621370(const CountedString_00621370& s, unsigned int& pos, unsigned short& out)
{
    unsigned int i = pos;
    unsigned int len = s.GetLength();
    while (i < len)
    {
        char c = s.m_data[i];
        if (c != '{' && c != '-' && c != ' ')
            break;
        ++i;
    }
    pos = i;
    out = 0;
    len = s.GetLength();
    if (pos < len)
    {
        for (int n = 4; n != 0; --n)
        {
            char c = s.m_data[pos];
            int v;
            if (c >= '0' && c <= '9')
                v = c - '0';
            else if (c >= 'a' && c <= 'f')
                v = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                v = c - 'A' + 10;
            else
                return false;
            out = (unsigned short)((out << 4) + v);
            ++pos;
            if (pos >= len)
                break;
        }
        return true;
    }
    return false;
}
