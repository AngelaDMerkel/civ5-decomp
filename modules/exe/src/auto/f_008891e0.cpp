// c5d-cflags: -/arch:SSE2
// Sets a Miles sample's orientation from game-space face and up vectors (y and z swapped).

extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_3D_orientation(void* sample,
    float faceX, float faceY, float faceZ, float upX, float upY, float upZ);

// src: GUESS (confidence: low)
struct Vec3_008891e0
{
    float x;
    float y;
    float z;
};

// src: GUESS (confidence: medium) [0x008891e0]
void SetSampleOrientation_008891e0(void* sample, const Vec3_008891e0* face, const Vec3_008891e0* up)
{
    AIL_set_sample_3D_orientation(sample, face->x, face->z, face->y, up->x, up->z, up->y);
}
