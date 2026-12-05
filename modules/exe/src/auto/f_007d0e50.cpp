// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-pch: string
#include <string>
#include <vector>
#include <utility>

// src: GUESS (confidence: medium)
struct Stream_0082bde0
{
    // src: GUESS (confidence: medium) [0x0082bde0]
    void ReadInt(int* out);
};

// src: GUESS (confidence: low) [0x004896e0]
void ReadString_004896e0(Stream_0082bde0& stream, std::string& out);

// src: GUESS (confidence: low) [0x007d0e50]
void ReadStringPairs_007d0e50(Stream_0082bde0& stream, std::vector<std::pair<std::string, std::string> >& pairs)
{
    pairs.clear();
    unsigned int count = 0;
    stream.ReadInt((int*)&count);
    for (unsigned int i = 0; i < count; ++i)
    {
        std::pair<std::string, std::string> entry;
        ReadString_004896e0(stream, entry.first);
        ReadString_004896e0(stream, entry.second);
        pairs.push_back(entry);
    }
}
