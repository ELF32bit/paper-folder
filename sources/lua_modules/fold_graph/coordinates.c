#include "lua_modules/fold/graph.h"

#include "fold_graph/coordinates.h"

int l_fold_graph_get_aabb2_meta(lua_State* L) {
	LuaFoldGraph* wrapper = luaL_checkudata(L, 1, FOLD_GRAPH_METATABLE);
	AABB2 aabb = fold_graph_get_aabb2(wrapper->graph);
	lua_pushnumber(L, aabb.min.x);
	lua_pushnumber(L, aabb.min.y);
	lua_pushnumber(L, aabb.max.x);
	lua_pushnumber(L, aabb.max.y);
	return 4;
}

int l_fold_graph_get_aabb3_meta(lua_State* L) {
	LuaFoldGraph* wrapper = luaL_checkudata(L, 1, FOLD_GRAPH_METATABLE);
	AABB3 aabb = fold_graph_get_aabb3(wrapper->graph);
	lua_pushnumber(L, aabb.min.x);
	lua_pushnumber(L, aabb.min.y);
	lua_pushnumber(L, aabb.min.z);
	lua_pushnumber(L, aabb.max.x);
	lua_pushnumber(L, aabb.max.y);
	lua_pushnumber(L, aabb.max.z);
	return 6;
}