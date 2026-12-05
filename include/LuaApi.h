#pragma once

// The Lua 5.1 C API the exe imports from lua51_Win32.dll. The exe calls each one
// through a `jmp [IAT]` stub, so their symbols map to those stubs (e.g.
// `0x0092391c _lua_pushstring`). Add functions here as tasks need them.

struct lua_State;
typedef int (*lua_CFunction)(lua_State* L);

#define LUA_REGISTRYINDEX (-10000)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))
#define LUA_TNIL 0
#define LUA_TFUNCTION 6
#define LUA_NOREF (-2)
#define LUA_TTABLE 5

extern "C" {
int lua_gettop(lua_State* L);
void lua_settop(lua_State* L, int idx);
void lua_pushvalue(lua_State* L, int idx);
int lua_isstring(lua_State* L, int idx);
int lua_toboolean(lua_State* L, int idx);
void lua_pushstring(lua_State* L, const char* s);
void lua_pushlstring(lua_State* L, const char* s, unsigned int len);
void lua_pushboolean(lua_State* L, int b);
void lua_pushcclosure(lua_State* L, lua_CFunction fn, int n);
void lua_createtable(lua_State* L, int narr, int nrec);
void lua_getfield(lua_State* L, int idx, const char* k);
void lua_setfield(lua_State* L, int idx, const char* k);
void lua_rawset(lua_State* L, int idx);
void lua_settable(lua_State* L, int idx);
int lua_setmetatable(lua_State* L, int objindex);
void lua_pushnil(lua_State* L);
void lua_concat(lua_State* L, int n);
void lua_pushinteger(lua_State* L, int n);
void lua_pushnumber(lua_State* L, double n);
void lua_pushlightuserdata(lua_State* L, void* p);
int luaL_error(lua_State* L, const char* fmt, ...);
int luaL_ref(lua_State* L, int t);
void luaL_unref(lua_State* L, int t, int ref);
void lua_rawgeti(lua_State* L, int idx, int n);
int lua_tointeger(lua_State* L, int idx);
double lua_tonumber(lua_State* L, int idx);
void lua_insert(lua_State* L, int idx);
void lua_call(lua_State* L, int nargs, int nresults);
const char* lua_tolstring(lua_State* L, int idx, unsigned int* len);
const char* luaL_checklstring(lua_State* L, int numArg, unsigned int* l);
lua_State* lua_newthread(lua_State* L);
int lua_setfenv(lua_State* L, int idx);
void* lua_newuserdata(lua_State* L, unsigned int sz);
int lua_type(lua_State* L, int idx);
int lua_checkstack(lua_State* L, int sz);
int lua_cpcall(lua_State* L, lua_CFunction func, void* ud);
void lua_rawseti(lua_State* L, int idx, int n);
void lua_remove(lua_State* L, int idx);
int lua_equal(lua_State* L, int idx1, int idx2);
const char* lua_typename(lua_State* L, int tp);
int luaL_optinteger(lua_State* L, int numArg, int def);
void luaL_where(lua_State* L, int lvl);
unsigned int lua_objlen(lua_State* L, int idx);
int luaL_checkinteger(lua_State* L, int numArg);
void luaL_checktype(lua_State* L, int narg, int t);
int luaL_checkoption(lua_State* L, int narg, const char* def, const char* const lst[]);
const char* lua_pushfstring(lua_State* L, const char* fmt, ...);
void* lua_touserdata(lua_State* L, int idx);
int lua_next(lua_State* L, int idx);
lua_State* lua_tothread(lua_State* L, int idx);
void lua_rawget(lua_State* L, int idx);
int luaL_argerror(lua_State* L, int narg, const char* extramsg);
}
