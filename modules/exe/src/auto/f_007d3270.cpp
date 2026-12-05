// c5d-cflags: -/GL
// c5d-pch: string
#include <string>

// src: GUESS (confidence: low)
class FILogFile
{
public:
    virtual void v00();
    // src: GUESS (confidence: low)
    virtual void Msg(const char* fmt, ...);
};

// src: GUESS (confidence: low) [0x00444930]
struct Logger444930 {
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual FILogFile* openLog(const char* name, int a2, int a3) = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual bool isEnabled() = 0;
};

// src: GUESS (confidence: low) [0x00444930]
extern Logger444930* g_netLogger;
// src: GUESS (confidence: low) [0x009c17b0]
extern const char g_netLogName_009c17b0[];

// src: GUESS (confidence: low) [0x007d3270]
class NetLog_007d3270
{
public:
    // src: GUESS (confidence: low) [0x007d3270]
    void Log(const std::string& msg);
};

void NetLog_007d3270::Log(const std::string& msg)
{
    Logger444930* logger = g_netLogger;
    if (logger && logger->isEnabled())
    {
        FILogFile* log = logger->openLog(g_netLogName_009c17b0, 0, 0);
        log->Msg(msg.c_str());
    }
}
