// c5d-cflags: -/GL -/arch:SSE2
// src: LIB
struct lua_State;
// src: LIB
extern "C" void lua_pushnumber(lua_State* L, double n);
// src: LIB
extern "C" void lua_pushstring(lua_State* L, const char* s);

// The record pushed to Lua (fields named by offset).
// src: GUESS (confidence: low)
struct Record_006dc840 {
    int m_field00;
    int m_field04;
    int m_pad08[3];
    int m_field14;
    char m_szText[1];   // +0x18
};

// Pushes three of the record's numbers and its text onto the Lua stack.
// src: GUESS 0x006dc840 (confidence: low)
void PushRecord_006dc840(lua_State* L, const Record_006dc840* r)
{
    lua_pushnumber(L, r->m_field04);
    lua_pushnumber(L, r->m_field00);
    lua_pushnumber(L, r->m_field14);
    lua_pushstring(L, r->m_szText);
}
