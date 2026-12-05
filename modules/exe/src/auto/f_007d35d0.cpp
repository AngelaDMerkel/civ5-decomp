// src: GUESS (confidence: low) [0x0046b580]
class IniFile_0046b580
{
public:
    // src: GUESS (confidence: low) [0x0046b580]
    void SetSection(const char* section);
    // src: GUESS (confidence: low) [0x0046b8d0]
    void GetBool(const char* key, bool* value, int defaultValue, const char* comment);
};

// src: GUESS (confidence: low) [0x007d35d0]
class UserConfig_007d35d0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    // src: GUESS (confidence: low)
    virtual void Save();

    bool m_dirty;
    char m_pad05[3];
    IniFile_0046b580 m_ini;
    char m_pad09[0x38 - 0x09];
    bool m_loaded;
};

// src: GUESS (confidence: low) [0x00492d00]
struct EngineOwner_0076c1c0
{
    // src: GUESS (confidence: low) [0x00492d00]
    UserConfig_007d35d0* GetUserConfig() const;
};

// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;

// src: GUESS (confidence: low) [0x00823060]
void SetAssertDialogEnabled_00823060(char enabled);
// src: GUESS (confidence: low) [0x00823070]
void SetAssertHook_00823070(void (*hook)());
// src: GUESS (confidence: low) [0x0085b020]
void DefaultFunc_0085b020();

// src: GUESS (confidence: low) [0x007d35d0]
void LoadMultiplayerAssertConfig_007d35d0()
{
    bool enabled = false;
    UserConfig_007d35d0* config = g_pEngineOwner_0076c1c0->GetUserConfig();
    config->m_ini.SetSection("Debugging");
    config->m_ini.GetBool("EnableAssertDialogInMultiplayer", &enabled, 0,
        "Set to 1 to enable the dialog popup for asserts in multiplayer");
    if (config->m_loaded && config->m_dirty)
        config->Save();
    SetAssertDialogEnabled_00823060(enabled);
    SetAssertHook_00823070(DefaultFunc_0085b020);
}
