// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low)
struct Guid_006c9500 {
    unsigned int d0;
    unsigned int d1;
    unsigned int d2;
    unsigned int d3;
};

// src: GUESS (confidence: low)
struct Obj_006c9500 {
    virtual void* __stdcall Query(Guid_006c9500 guid) = 0;
};

// src: EXE [0x00985470]
extern const Guid_006c9500 g_guid_00985470 = { 0x03c93cec, 0x43de650a, 0x15fe1b9e, 0x92ba5ed7 };

// src: GUESS (confidence: low)
void* __stdcall GetInterface_006c9500(Obj_006c9500* obj) {
    return obj->Query(g_guid_00985470);
}
