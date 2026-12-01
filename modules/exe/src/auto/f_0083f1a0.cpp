#include <vector>

// src: GUESS (confidence: low) [0x05de5ddc]
extern std::vector<int> g_ids_0083f1a0;

// src: GUESS (confidence: medium) [0x0083f1a0]
void RemoveId_0083f1a0(int id)
{
    for (std::vector<int>::iterator it = g_ids_0083f1a0.begin(); it != g_ids_0083f1a0.end();)
    {
        if (*it == id)
            it = g_ids_0083f1a0.erase(it);
        else
            ++it;
    }
}
