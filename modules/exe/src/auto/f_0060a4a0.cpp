// src: GUESS (confidence: low)
class RleImage_0060a4a0
{
public:
    // src: GUESS (confidence: medium) [0x0060a4a0]
    void DecodeRows(const int* rowOffsets, unsigned char* out);

    char m_pad0[0x30];
    // src: GUESS (confidence: low)
    unsigned char* m_data;
};

void RleImage_0060a4a0::DecodeRows(const int* rowOffsets, unsigned char* out)
{
    for (unsigned int row = 0; row < 128; row++)
    {
        const unsigned char* src = m_data + rowOffsets[row];
        unsigned char* dst = out;
        int remaining = 128;
        do
        {
            for (int i = 0; i < (remaining < src[0] ? remaining : src[0]); i++)
                *dst++ = src[1];
            remaining -= src[0];
            src += 2;
        } while (remaining > 0);
        out += 128;
    }
}
