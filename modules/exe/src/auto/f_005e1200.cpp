// c5d-cflags: -/arch:SSE2
// Each call site has its own copy of the "MiniMap" literal, so the strings are declared at
// their addresses.

// src: GUESS (confidence: low)
class TunableRegistry_005e1200
{
public:
    virtual void v00();
    // src: GUESS (confidence: low)
    virtual void RegisterFloat(const char* group, const char* name, float* var, const char* desc, float def);
    // src: GUESS (confidence: low)
    virtual void RegisterInt(const char* group, const char* name, int* var, const char* desc, int def);
};

// src: EXE [0x009652e8]
extern const char g_szGroup_009652e8[];
// src: EXE [0x009652e0]
extern const char g_szWidth_009652e0[];
// src: EXE [0x009652d0]
extern const char g_szWidthDesc_009652d0[];
// src: EXE [0x0096530c]
extern const char g_szGroup_0096530c[];
// src: EXE [0x00965304]
extern const char g_szHeight_00965304[];
// src: EXE [0x009652f0]
extern const char g_szHeightDesc_009652f0[];
// src: EXE [0x00965354]
extern const char g_szGroup_00965354[];
// src: EXE [0x00965340]
extern const char g_szCameraRectThickness_00965340[];
// src: EXE [0x00965314]
extern const char g_szCameraRectThicknessDesc_00965314[];
// src: EXE [0x009653e0]
extern const char g_szGroup_009653e0[];
// src: EXE [0x009653cc]
extern const char g_szCameraRectThreshold_009653cc[];
// src: EXE [0x00965360]
extern const char g_szCameraRectThresholdDesc_00965360[];
// src: EXE [0x0096543c]
extern const char g_szGroup_0096543c[];
// src: EXE [0x00965424]
extern const char g_szExploredRegionGutter_00965424[];
// src: EXE [0x009653e8]
extern const char g_szExploredRegionGutterDesc_009653e8[];
// src: EXE [0x00965464]
extern const char g_szGroup_00965464[];
// src: EXE [0x00965458]
extern const char g_szFogAlpha_00965458[];
// src: EXE [0x00965444]
extern const char g_szFogAlphaDesc_00965444[];

// src: GUESS (confidence: low) [0x00a2e124]
extern int g_iMiniMapWidth_00a2e124;
// src: GUESS (confidence: low) [0x00a2e128]
extern int g_iMiniMapHeight_00a2e128;
// src: GUESS (confidence: low) [0x00a2e12c]
extern float g_fMiniMapCameraRectThickness_00a2e12c;
// src: GUESS (confidence: low) [0x00a2e130]
extern float g_fMiniMapCameraRectThreshold_00a2e130;
// src: GUESS (confidence: low) [0x00a2e134]
extern float g_fMiniMapExploredRegionGutter_00a2e134;
// src: GUESS (confidence: low) [0x00a2e138]
extern float g_fMiniMapFogAlpha_00a2e138;

// src: GUESS (confidence: low) [0x005e1200]
void RegisterMiniMapTunables_005e1200(TunableRegistry_005e1200* pRegistry)
{
    pRegistry->RegisterInt(g_szGroup_009652e8, g_szWidth_009652e0,
                           &g_iMiniMapWidth_00a2e124, g_szWidthDesc_009652d0, g_iMiniMapWidth_00a2e124);
    pRegistry->RegisterInt(g_szGroup_0096530c, g_szHeight_00965304,
                           &g_iMiniMapHeight_00a2e128, g_szHeightDesc_009652f0, g_iMiniMapHeight_00a2e128);
    pRegistry->RegisterFloat(g_szGroup_00965354, g_szCameraRectThickness_00965340,
                             &g_fMiniMapCameraRectThickness_00a2e12c, g_szCameraRectThicknessDesc_00965314, g_fMiniMapCameraRectThickness_00a2e12c);
    pRegistry->RegisterFloat(g_szGroup_009653e0, g_szCameraRectThreshold_009653cc,
                             &g_fMiniMapCameraRectThreshold_00a2e130, g_szCameraRectThresholdDesc_00965360, g_fMiniMapCameraRectThreshold_00a2e130);
    pRegistry->RegisterFloat(g_szGroup_0096543c, g_szExploredRegionGutter_00965424,
                             &g_fMiniMapExploredRegionGutter_00a2e134, g_szExploredRegionGutterDesc_009653e8, g_fMiniMapExploredRegionGutter_00a2e134);
    pRegistry->RegisterFloat(g_szGroup_00965464, g_szFogAlpha_00965458,
                             &g_fMiniMapFogAlpha_00a2e138, g_szFogAlphaDesc_00965444, g_fMiniMapFogAlpha_00a2e138);
}
