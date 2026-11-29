// Miles Sound System imports (mss32.dll).
// src: SDK
typedef struct _SAMPLE* HSAMPLE;
// src: SDK
typedef struct _STREAM* HSTREAM;
extern "C" __declspec(dllimport) HSAMPLE __stdcall AIL_stream_sample_handle(HSTREAM stream);
extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_3D_distances(HSAMPLE sample, float maxDistance, float minDistance, int autoWetAttenuation);

// src: GUESS (confidence: medium) [0x00889140]
void SetStream3DDistances_00889140(HSTREAM stream, float minDistance, float maxDistance)
{
    HSAMPLE sample = AIL_stream_sample_handle(stream);
    AIL_set_sample_3D_distances(sample, maxDistance, minDistance, 1);
}
