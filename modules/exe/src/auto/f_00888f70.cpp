// Miles Sound System imports (mss32.dll).
// src: SDK
typedef struct _SAMPLE* HSAMPLE;
// src: SDK
typedef struct _STREAM* HSTREAM;
extern "C" __declspec(dllimport) HSAMPLE __stdcall AIL_stream_sample_handle(HSTREAM stream);
extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_volume_pan(HSAMPLE sample, float volume, float pan);

// src: GUESS (confidence: medium) [0x00888f70]
void SetStreamVolume_00888f70(HSTREAM stream, float volume)
{
    AIL_set_sample_volume_pan(AIL_stream_sample_handle(stream), volume, 0.5f);
}
