#include <map>

// src: GUESS (confidence: medium) [0x00788700]
struct Value788700 {
    unsigned char data[0x104];
};

// src: GUESS (confidence: medium) [0x00788700]
class MapHolder788700 {
public:
    std::map<unsigned int, Value788700> m_map;

    std::map<unsigned int, Value788700>::iterator FindKey(const unsigned int& key);
};

// src: GUESS (confidence: medium) [0x00788700]
std::map<unsigned int, Value788700>::iterator MapHolder788700::FindKey(const unsigned int& key) {
    return m_map.find(key);
}
