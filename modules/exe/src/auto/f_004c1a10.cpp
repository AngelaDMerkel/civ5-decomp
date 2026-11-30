// Appends a record to a fixed-size function-local log (1024 entries; further
// records are dropped) and returns the object for chaining.

// src: GUESS (confidence: low)
struct LogEntry_004c1a10 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
};

// src: GUESS (confidence: low)
struct EventLog_004c1a10 {
    LogEntry_004c1a10 m_entries[0x400];
    unsigned int m_count;
    char m_pad4004[0x1000];
    int m_5004;

    EventLog_004c1a10() : m_count(0), m_5004(0) {}

    inline void Add(int a, int b, int c, int d)
    {
        if (m_count < 0x400)
        {
            LogEntry_004c1a10& entry = m_entries[m_count++];
            entry.m_00 = a;
            entry.m_08 = b;
            entry.m_0c = c;
            entry.m_04 = d;
        }
    }
};

// src: GUESS (confidence: low)
class EventRecorder_004c1a10 {
public:
    EventRecorder_004c1a10& Record(int a, int b, int c, int d);
};

// src: GUESS (confidence: low) [0x004c1a10]
EventRecorder_004c1a10& EventRecorder_004c1a10::Record(int a, int b, int c, int d)
{
    static EventLog_004c1a10 s_log;
    s_log.Add(a, b, c, d);
    return *this;
}
