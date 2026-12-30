/*
 * Milestone #543: Unmodified upstream Lua 5.1.5 compiled straight from tarball
 * (sha256 2640fc56a795f29d28ef15e13c34a47e223960b0240e8cb0a82d9b0738695333)
 * into a genuine arm64-apple-ios18.0 Mach-O-64 PIE linked against /usr/lib/libSystem.B.dylib.
 * Tests full VM/parser/compiler/closures/metatables/coroutines/pcall (_setjmp/_longjmp)/
 * string.gsub/math/table.sort/weak-table GC/loadstring/POSIX io.open/os.remove,
 * live MSHookFunction hooking of BOTH host_calc and unmodified lua_pushinteger,
 * and emits deterministic LUA_BENCH_MS= via cntvct_el0 for #544 JIT comparisons.
 */
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

extern int    sys_open(const char *p, int f, int m);
extern long   sys_write(int fd, const void *b, size_t n);
extern int    sys_close(int fd);
extern size_t ios18_strlen(const char *s);
extern int    ios18_snprintf(char *out, size_t cap, const char *fmt, ...);
extern void   MSHookFunction(void *sym, void *rep, void **orig);
extern int    ios18_unhook_function(void *sym);

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s)); }

static unsigned long long rd_cntvct(void) {
	unsigned long long v = 0ull;
	__asm__ volatile("mrs %0, cntvct_el0" : "=r"(v));
	return v;
}
static unsigned long long rd_cntfrq(void) {
	unsigned long long f = 0ull;
	__asm__ volatile("mrs %0, cntfrq_el0" : "=r"(f));
	return f ? f : 19200000ull;
}

static int host_calc(int a, int b) __attribute__((noinline));
static int host_calc(int a, int b) {
	int t = a * 3 + b;
	__asm__ volatile("nop\n\tnop\n\tnop\n\tnop");
	return t;
}
static int l_host_calc(lua_State *L) {
	int a = (int)luaL_checkinteger(L, 1);
	int b = (int)luaL_checkinteger(L, 2);
	lua_pushinteger(L, host_calc(a, b));
	return 1;
}

static int (*g_orig_host_calc)(int, int) = (int (*)(int, int))0;
static int hooked_host_calc(int a, int b) { return g_orig_host_calc(a, b) + 1000; }

static void (*g_orig_pushint)(lua_State *, lua_Integer) = (void (*)(lua_State *, lua_Integer))0;
static void hooked_pushint(lua_State *L, lua_Integer n) { g_orig_pushint(L, n + 100); }

static const char *k_lua_script =
	"local function fib(n)\n"
	"  if n < 2 then return n end\n"
	"  return fib(n-1) + fib(n-2)\n"
	"end\n"
	"assert(fib(16) == 987)\n"
	"local function make_acc(x)\n"
	"  return function(d) x = x + d; return x end\n"
	"end\n"
	"local a = make_acc(10)\n"
	"assert(a(5) == 15 and a(27) == 42)\n"
	"local Vec = {}\n"
	"Vec.__index = Vec\n"
	"function Vec.new(x, y) return setmetatable({x=x, y=y}, Vec) end\n"
	"function Vec.__add(u, v) return Vec.new(u.x+v.x, u.y+v.y) end\n"
	"function Vec:mag() return math.sqrt(self.x*self.x + self.y*self.y) end\n"
	"local v = Vec.new(3, 0) + Vec.new(0, 4)\n"
	"assert(math.abs(v:mag() - 5.0) < 1e-9)\n"
	"local co = coroutine.create(function(n)\n"
	"  for i = 1, n do coroutine.yield(i * i) end\n"
	"  return 999\n"
	"end)\n"
	"local s = 0\n"
	"for i = 1, 5 do\n"
	"  local ok, val = coroutine.resume(co, 5)\n"
	"  assert(ok and val == i*i)\n"
	"  s = s + val\n"
	"end\n"
	"local ok, done = coroutine.resume(co)\n"
	"assert(ok and done == 999 and s == 55)\n"
	"local pok, perr = pcall(function() error('boom543') end)\n"
	"assert(not pok and string.find(perr, 'boom543') ~= nil)\n"
	"local gs, gn = string.gsub('hello iOS 18 on ARMv7k', '%d+', function(m) return tostring(tonumber(m)*2) end)\n"
	"assert(gn == 2 and gs == 'hello iOS 36 on ARMv14k')\n"
	"assert(math.abs(math.sin(0.5)^2 + math.cos(0.5)^2 - 1.0) < 1e-9)\n"
	"assert(math.floor(3.9) == 3 and math.ceil(3.1) == 4 and math.fmod(17, 5) == 2)\n"
	"local t = {5, 1, 4, 2, 8}\n"
	"table.sort(t)\n"
	"assert(table.concat(t, ',') == '1,2,4,5,8')\n"
	"local w = setmetatable({}, {__mode='v'})\n"
	"do local tmp = {tag='gc'}; w[1] = tmp end\n"
	"collectgarbage('collect')\n"
	"assert(w[1] == nil)\n"
	"local fn = assert(loadstring('return function(x) return x*x + 1 end'))()\n"
	"assert(fn(9) == 82)\n"
	"local f = assert(io.open('/tmp/lua543.txt', 'w'))\n"
	"f:write('LUA515_IO_OK 42.5\\n')\n"
	"f:close()\n"
	"local f2 = assert(io.open('/tmp/lua543.txt', 'r'))\n"
	"local tag = f2:read(12)\n"
	"local num = f2:read('*n')\n"
	"f2:close()\n"
	"os.remove('/tmp/lua543.txt')\n"
	"assert(tag == 'LUA515_IO_OK' and math.abs(num - 42.5) < 1e-9)\n"
	"assert(host_calc(7, 4) == 25)\n"
	"return 'OK:' .. _VERSION\n";

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	lua_State *L = luaL_newstate();
	if (!L) { if (g_con >= 0) sys_close(g_con); return 0x41; }
	luaL_openlibs(L);
	lua_pushcfunction(L, l_host_calc);
	lua_setglobal(L, "host_calc");

	unsigned long long t0 = rd_cntvct();
	if (luaL_dostring(L, k_lua_script) != 0) {
		con_puts("LUA_ERR:");
		con_puts(lua_tostring(L, -1));
		lua_close(L);
		if (g_con >= 0) sys_close(g_con);
		return 0x42;
	}
	unsigned long long dt = rd_cntvct() - t0;
	unsigned long long ms = (dt * 1000ull) / rd_cntfrq();
	char tbuf[64];
	ios18_snprintf(tbuf, sizeof(tbuf), "LUA_BENCH_MS=%llu!", ms);
	con_puts(tbuf);

	const char *res = lua_tostring(L, -1);
	if (!res || strcmp(res, "OK:Lua 5.1") != 0) {
		lua_close(L); if (g_con >= 0) sys_close(g_con); return 0x43;
	}
	lua_pop(L, 1);
	con_puts("IOS18_LUA515_VM_STDLIB_OK!");

	/* Live reverse-engineering hooks: both host_calc and unmodified upstream lua_pushinteger! */
	MSHookFunction((void *)host_calc, (void *)hooked_host_calc, (void **)&g_orig_host_calc);
	if (luaL_dostring(L, "return host_calc(7, 4)") != 0 || lua_tointeger(L, -1) != 1025) {
		lua_close(L); if (g_con >= 0) sys_close(g_con); return 0x44;
	}
	lua_pop(L, 1);
	if (ios18_unhook_function((void *)host_calc) != 0 ||
	    luaL_dostring(L, "return host_calc(7, 4)") != 0 || lua_tointeger(L, -1) != 25) {
		lua_close(L); if (g_con >= 0) sys_close(g_con); return 0x45;
	}
	lua_pop(L, 1);

	MSHookFunction((void *)lua_pushinteger, (void *)hooked_pushint, (void **)&g_orig_pushint);
	if (luaL_dostring(L, "return host_calc(7, 4)") != 0 || lua_tointeger(L, -1) != 125) {
		lua_close(L); if (g_con >= 0) sys_close(g_con); return 0x46;
	}
	lua_pop(L, 1);
	if (ios18_unhook_function((void *)lua_pushinteger) != 0 ||
	    luaL_dostring(L, "return host_calc(7, 4)") != 0 || lua_tointeger(L, -1) != 25) {
		lua_close(L); if (g_con >= 0) sys_close(g_con); return 0x47;
	}
	lua_pop(L, 1);
	lua_close(L);
	con_puts("IOS18_LUA515_MSHOOK_OK!");
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
