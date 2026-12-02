// src: GUESS (confidence: low)
struct Guid_004d4ce0
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: EXE [0x009c7d78]
extern const Guid_004d4ce0 g_iidConfigA_009c7d78;
// src: EXE [0x009c7d68]
extern const Guid_004d4ce0 g_iidConfigB_009c7d68;

// src: GUESS (confidence: low)
struct ComObject_004d4ce0
{
    virtual long __stdcall QueryInterface(const Guid_004d4ce0& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall Slot03() = 0; virtual void __stdcall Slot04() = 0;
    virtual void __stdcall Slot05() = 0; virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    // src: GUESS (confidence: low)
    virtual long __stdcall SetMode(unsigned int mode) = 0;
    // src: GUESS (confidence: low)
    virtual long __stdcall SetFlags(unsigned int flags) = 0;
    // src: GUESS (confidence: low)
    virtual long __stdcall SetValue(unsigned int value) = 0;
};

// Configures source through its A and B interfaces and hands back B.
// src: GUESS (confidence: low)
long __cdecl ConfigureSource_004d4ce0(ComObject_004d4ce0* source, unsigned int value, ComObject_004d4ce0** result)
{
    ComObject_004d4ce0* configA = 0;
    ComObject_004d4ce0* configB = 0;
    long hr = source->QueryInterface(g_iidConfigA_009c7d78, (void**)&configA);
    if (hr >= 0)
    {
        hr = configA->SetMode(2);
        if (hr >= 0)
        {
            hr = source->QueryInterface(g_iidConfigB_009c7d68, (void**)&configB);
            if (hr >= 0)
            {
                hr = configB->SetValue(value);
                if (hr >= 0)
                {
                    hr = configB->SetFlags(1);
                    if (hr >= 0)
                    {
                        *result = configB;
                        configB->AddRef();
                    }
                }
            }
        }
    }
    if (configA)
        configA->Release();
    ComObject_004d4ce0* releaseB = configB;
    configA = 0;
    if (releaseB)
        releaseB->Release();
    return hr;
}
