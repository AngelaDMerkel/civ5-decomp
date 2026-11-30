// c5d-cflags: -/arch:SSE2
// Sets the Miles listener's orientation from game-space face and up vectors (y and z swapped).

extern "C" __declspec(dllimport) void __stdcall AIL_set_listener_3D_orientation(void* listener,
    float faceX, float faceY, float faceZ, float upX, float upY, float upZ);

// src: GUESS (confidence: low)
struct Vec3_00888a70
{
    float x;
    float y;
    float z;
};

// src: GUESS (confidence: medium) [0x00888a70]
void SetListenerOrientation_00888a70(void* listener, const Vec3_00888a70* face, const Vec3_00888a70* up)
{
    AIL_set_listener_3D_orientation(listener, face->x, face->z, face->y, up->x, up->z, up->y);
}
