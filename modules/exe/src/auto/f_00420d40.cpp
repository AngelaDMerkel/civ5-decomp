// src: GUESS (confidence: low)
class Updatable_00420d40
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void OnUpdated();
};

// src: GUESS (confidence: low)
struct ItemRef_00420d40
{
    bool IsValid() const { return m_p != 0; }
    Updatable_00420d40* operator->() const { return m_p; }

    Updatable_00420d40* m_p;
};

// src: GUESS (confidence: low)
class Driver_00420d40
{
public:
    virtual void v0();
    virtual bool Advance(float fDelta, void* pState, class Scene_00420d40* pOwner);
};

// src: GUESS (confidence: low) [0x009a79d4]
class Scene_00420d40
{
public:
    virtual void v0();
    virtual void v1();
    // src: GUESS (confidence: low) [0x00420d40]
    virtual void Update(float fDelta);

    char m_pad04[0x2c];
    ItemRef_00420d40* m_pItems;
    unsigned int m_uItems;
    int m_pad38;
    char m_kState[0x1f818];
    Driver_00420d40* m_pDriver;
};

void Scene_00420d40::Update(float fDelta)
{
    if (m_pDriver && m_pDriver->Advance(fDelta, m_kState, this)) {
        for (unsigned int i = 0; i < m_uItems; i++) {
            if (m_pItems[i].IsValid())
                m_pItems[i]->OnUpdated();
        }
    }
}
