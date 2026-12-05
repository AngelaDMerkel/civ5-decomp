#include "FCriticalSection.h"

// src: GUESS (confidence: low) [0x007d2800]
class MessageQueue_007d2800
{
public:
    // src: GUESS (confidence: low) [0x007d2800]
    long* PushMessage98();
    char m_pad[0x34];
};

// src: GUESS (confidence: low) [0x02896388]
struct NetQueueSlot_007d28b0
{
    MessageQueue_007d2800 m_queue;
    FCriticalSection m_lock;
};

// src: GUESS (confidence: low) [0x02895780]
extern int g_Idx_0053c4c0;
// src: GUESS (confidence: low) [0x02896388]
extern NetQueueSlot_007d28b0 g_netQueues_02896388[];

// src: GUESS (confidence: low) [0x007d28b0]
void NetUnlockDefault_007d28b0()
{
    g_netQueues_02896388[g_Idx_0053c4c0].m_queue.PushMessage98();
    g_netQueues_02896388[g_Idx_0053c4c0].m_lock.Leave();
}
