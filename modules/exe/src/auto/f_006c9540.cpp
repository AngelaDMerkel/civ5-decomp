// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low)
struct Guid_006c9540 {
    unsigned int d0;
    unsigned int d1;
    unsigned int d2;
    unsigned int d3;
};

// src: GUESS (confidence: low)
struct Obj_006c9540 {
    virtual void* __stdcall Query(Guid_006c9540 guid) = 0;
};

// src: EXE [0x00985450]
extern const Guid_006c9540 g_guid_00985450 = { 0x19ee7781, 0x414ec484, 0x4eb7c997, 0x7e6e04bf };

// src: GUESS (confidence: low)
void* __stdcall GetInterface_006c9540(Obj_006c9540* obj) {
    return obj->Query(g_guid_00985450);
}
