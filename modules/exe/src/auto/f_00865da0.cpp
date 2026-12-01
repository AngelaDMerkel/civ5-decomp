#include <map>

// src: GUESS (confidence: medium) [0x00865da0]
struct Key865da0 {
    int a;
    int b;
    bool operator<(const Key865da0& o) const {
        return a < o.a || (a == o.a && b < o.b);
    }
};

// src: GUESS (confidence: medium) [0x00865da0]
class Holder865da0 {
public:
    unsigned char pad[0x38];
    std::map<Key865da0, void*> m_map;

    void* GetNth(int index);
};

// src: GUESS (confidence: medium) [0x00865da0]
void* Holder865da0::GetNth(int index) {
    for (std::map<Key865da0, void*>::iterator it = m_map.begin(); it != m_map.end(); ++it) {
        if (index-- == 0) {
            return it->second;
        }
    }
    return 0;
}
