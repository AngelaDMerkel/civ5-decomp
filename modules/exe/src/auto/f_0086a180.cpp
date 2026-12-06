// c5d-cflags: +/GS-
#include <stdarg.h>
#include <stdio.h>
#include "LuaApi.h"

extern "C" {
// src: LIB
__declspec(dllimport) void __cdecl _wassert(const wchar_t* message, const wchar_t* file, unsigned line);

// src: LIB
struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int linedefined;
    int lastlinedefined;
    char short_src[60];
    int i_ci;
};

// src: LIB
int lua_getstack(lua_State* L, int level, lua_Debug* ar);
// src: LIB
int lua_getinfo(lua_State* L, const char* what, lua_Debug* ar);
}

// src: GUESS (confidence: medium) [0x00869cb0]
void PrintError_00903ef0(const char* message);

// src: GUESS (confidence: low) [0x009cccd9]
extern const char g_szEmpty_009cccd9[];

// src: GUESS (confidence: low)
class ErrorSink_0086a180
{
public:
    int m_dummy;
};

// src: GUESS (confidence: medium)
struct ErrorHandler_0086a180
{
    typedef void (*Fn)(const char*);
    typedef void (ErrorSink_0086a180::*MemFn)(const char*);

    ErrorHandler_0086a180(ErrorSink_0086a180* obj, Fn pfn)
        : m_obj(obj)
    {
        m_fn.m_fn = pfn;
        (void)((!!(pfn)) || (_wassert(L"pfn", L"g:\BuildAgent\work\a44d3f775c9d8d84\branches\Civ5Expansion2\FirePlace\FireWorks\FLua\Include\FLuaCommon.h", 0x4c), 0));
    }

    void operator()(const char* message) const
    {
        if (m_obj)
            (m_obj->*m_fn.m_memFn)(message);
        else
            m_fn.m_fn(message);
    }

    ErrorSink_0086a180* m_obj;
    union {
        Fn m_fn;
        MemFn m_memFn;
    } m_fn;
};


// src: GUESS (confidence: medium)
inline ErrorHandler_0086a180* GetErrorHandler_0086a180()
{
    static ErrorHandler_0086a180 s_handler(0, PrintError_00903ef0);
    return &s_handler;
}

// src: GUESS (confidence: medium) [0x0086a180]
void LuaError_0086a180(lua_State* L, const char* format, ...)
{
    lua_Debug ar;
    char message[0x400];
    char location[0x400];
    for (int level = 1; level < 20; ++level) {
        if (lua_getstack(L, level, &ar)) {
            lua_getinfo(L, "Sl", &ar);
            if (ar.currentline > 0)
                sprintf_s(location, sizeof(location), "%s:%d\n", ar.source ? ar.source : g_szEmpty_009cccd9, ar.currentline);
        }
    }
    va_list args;
    va_start(args, format);
    vsprintf_s(message, sizeof(message), format, args);
    (*GetErrorHandler_0086a180())(message);
}
