// c5d-cflags: +/GS-
// src: GUESS (confidence: low) [0x007d0720]
class NetSlotMessage_007d0720
{
public:
    // src: GUESS (confidence: low) [0x007d0720]
    NetSlotMessage_007d0720(int slot, int value);

    char m_data[0x34];
};

// src: GUESS (confidence: low) [0x007d3080]
class Host_005e88c0
{
public:
    void* m_callee;
    // src: GUESS (confidence: low) [0x007d3080]
    void Send(NetSlotMessage_007d0720* message);
};

// src: GUESS (confidence: low) [0x02c712e4]
extern Host_005e88c0* g_netHost_02c712e4;
// src: GUESS (confidence: low) [0x02c712d5]
extern bool g_bFlag_02de0445;

// src: GUESS (confidence: low) [0x007d1740]
void SendSlotNotice_007d1740(int slot)
{
    if (g_bFlag_02de0445)
        return;
    if (slot != -1)
    {
        NetSlotMessage_007d0720 message(slot, 0);
        g_netHost_02c712e4->Send(&message);
    }
    g_bFlag_02de0445 = true;
}
