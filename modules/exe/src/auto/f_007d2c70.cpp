// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x006661b0]
struct Obj_006661b0;
// src: GUESS (confidence: low) [0x006661b0]
void* __stdcall GetInterface_006661b0(Obj_006661b0* obj);
// src: GUESS (confidence: low) [0x007bf020]
bool GetFlag_02dd2f5f();
// src: GUESS (confidence: low) [0x007bf2d0]
bool GetFlag_02dd2f5b();

// src: GUESS (confidence: low) [0x009c0e2c]
extern const Guid_007d2c70 g_guid_009c0e2c;

// src: GUESS (confidence: low) [0x007d2c70]
class NetStatus_007d2c70
{
public:
    virtual void __stdcall v00();
    // src: GUESS (confidence: low) [0x007d2c70]
    virtual void __stdcall Release();
    virtual void __stdcall v02();
    virtual void __stdcall v03();
    virtual void __stdcall v04();
    virtual void __stdcall v05();
    // src: GUESS (confidence: low) [0x007d2c70]
    virtual bool __stdcall IsActive();
    virtual void __stdcall v07();
    virtual void __stdcall v08();
    virtual void __stdcall v09();
    virtual void __stdcall v0a();
    virtual void __stdcall v0b();
    virtual void __stdcall v0c();
    virtual void __stdcall v0d();
    virtual void __stdcall v0e();
    virtual void __stdcall v0f();
    virtual void __stdcall v10();
    virtual void __stdcall v11();
    virtual void __stdcall v12();
    virtual void __stdcall v13();
    virtual void __stdcall v14();
    virtual void __stdcall v15();
    // src: GUESS (confidence: low) [0x007d2c70]
    virtual bool __stdcall IsConnected();
    virtual void __stdcall v17();
    // src: GUESS (confidence: low) [0x007d2c70]
    virtual int __stdcall GetSlot();
    virtual void __stdcall v19();
    virtual void __stdcall v1a();
    virtual void __stdcall v1b();
    virtual void __stdcall v1c();
    virtual void __stdcall v1d();
    virtual void __stdcall v1e();
    virtual void __stdcall v1f();
    virtual void __stdcall v20();
    virtual void __stdcall v21();
    virtual void __stdcall v22();
    virtual void __stdcall v23();
    virtual void __stdcall v24();
    virtual void __stdcall v25();
    virtual void __stdcall v26();
    virtual void __stdcall v27();
    virtual void __stdcall v28();
    virtual void __stdcall v29();
    virtual void __stdcall v2a();
    virtual void __stdcall v2b();
    virtual void __stdcall v2c();
    virtual void __stdcall v2d();
    virtual void __stdcall v2e();
    virtual void __stdcall v2f();
    virtual void __stdcall v30();
    virtual void __stdcall v31();
    virtual void __stdcall v32();
    virtual void __stdcall v33();
    virtual void __stdcall v34();
    virtual void __stdcall v35();
    virtual void __stdcall v36();
    virtual void __stdcall v37();
    virtual void __stdcall v38();
    virtual void __stdcall v39();
    virtual void __stdcall v3a();
    virtual void __stdcall v3b();
    virtual void __stdcall v3c();
    virtual void __stdcall v3d();
    virtual void __stdcall v3e();
    virtual void __stdcall v3f();
    // src: GUESS (confidence: low) [0x007d2c70]
    virtual bool __stdcall IsPending();
};

// src: GUESS (confidence: low) [0x007d2c70]
struct NetPlayerState_007d2c70
{
    int m_playerId;
    char m_pad04[0x0b];
    bool m_ready;

    void UpdateReady();
};

// src: GUESS (confidence: low) [0x007d2c70]
void NetPlayerState_007d2c70::UpdateReady()
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    bool flag = game->GetFlagB8();
    int id = m_playerId;
    PlayerObject_0040c140* player = CreateHandle_0040c140(id).Detach();
    NetStatus_007d2c70* status = (NetStatus_007d2c70*)player->Query(g_guid_009c0e2c);
    if (flag && status && status->IsActive() && (!GetFlag_02dd2f5f() || GetFlag_02dd2f5b()))
    {
        if (status->IsPending())
        {
            m_ready = !player->GetFlag58();
        }
        else
        {
            for (int i = 0; i < 64; ++i)
            {
                int otherId = m_playerId;
                PlayerObject_0040c140* other = CreateHandle_0040c140(otherId).Detach();
                NetStatus_007d2c70* s = (NetStatus_007d2c70*)GetInterface_006661b0((Obj_006661b0*)player);
                if (s->IsConnected() && !s->IsPending())
                {
                    int slot = s->GetSlot();
                    s->Release();
                    if (other)
                        other->Release();
                    if (slot != -1 && slot > m_playerId)
                        m_ready = true;
                    break;
                }
                s->Release();
                if (other)
                    other->Release();
            }
        }
    }
    if (status)
        status->Release();
    player->Release();
    game->Release();
}
