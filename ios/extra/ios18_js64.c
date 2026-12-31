/*
 * Milestone #550:
 *   16-image dyld_shared_cache_arm64e serving 4 more unmodified upstream C libs
 *   with genuine 3-layer inter-dylib shared-cache linking:
 *     - /usr/lib/libucode.dylib      (ucode 2021-10-25 — JS-syntax bytecode compiler & VM;
 *                                     dynamically links libjson-c.dylib + libpcre.1.dylib!)
 *     - /usr/lib/libsodium.23.dylib  (libsodium 1.0.18 — XChaCha20-Poly1305, BLAKE2b, Ed25519)
 *     - /usr/lib/liblzma.5.dylib     (xz 5.2.5 — LZMA2 / .xz container + CRC64)
 *     - /usr/lib/libyaml-0.2.dylib   (yaml 0.2.5 — YAML 1.1 parser/scanner)
 *   Plus live MSHookFunction(sodium_version_string) inside shared cache.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ucode/compiler.h>
#include <ucode/source.h>
#include <ucode/types.h>
#include <ucode/vm.h>
#include <sodium.h>
#include <lzma.h>
#include <yaml.h>

extern int   sys_open(const char *path, int flags, int mode);
extern long  sys_write(int fd, const void *buf, size_t n);
extern int   sys_close(int fd);
extern int   sys_unlink(const char *path);
extern int   MSHookFunction(void *target, void *replacement, void **orig);
extern int   ios18_unhook_function(void *target);
extern uint32_t _dyld_image_count(void);
extern const char *_dyld_get_image_name(uint32_t idx);
extern const void *_dyld_get_image_header(uint32_t idx);
extern int regexec(const regex_t *preg, const char *string, size_t nmatch, regmatch_t pmatch[], int eflags);

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, strlen(s)); }

static int check_in_dsc(const char *canon_name) {
	uint32_t cnt = _dyld_image_count();
	uint64_t reg_sz = *(const uint64_t *)((unsigned long)0x1800001c8ull);
	for (uint32_t i = 0u; i < cnt; i++) {
		const char *nm = _dyld_get_image_name(i);
		if (nm && strcmp(nm, canon_name) == 0) {
			uint64_t base = (uint64_t)(unsigned long)_dyld_get_image_header(i);
			return (base >= 0x180000000ull && base < 0x180000000ull + reg_sz);
		}
	}
	return 0;
}

static int phase1_ucode(void) {
	if (!check_in_dsc("/extra/libucode.dylib") ||
	    !check_in_dsc("/extra/libjson-c.dylib") ||
	    !check_in_dsc("/extra/libpcre.1.dylib") ||
	    !check_in_dsc("/extra/libsodium.23.dylib") ||
	    !check_in_dsc("/extra/liblzma.5.dylib") ||
	    !check_in_dsc("/extra/libyaml-0.2.dylib"))
		return -1;

	/* Real JS-syntax bytecode program: recursion, closure, object, array, regex literal */
	static const char script[] =
		"{%"
		"  function fib(n) { return (n <= 1) ? n : fib(n - 1) + fib(n - 2); }"
		"  function make_adder(base) { return function(v) { return base + v; }; }"
		"  let add5 = make_adder(5);"
		"  let vals = [1, 2, 3, 4];"
		"  let sum = 0;"
		"  for (let i = 0; i < 4; i++) { sum = sum + vals[i]; }"
		"  return { os: 'iOS18', fib10: fib(10), closed: add5(37), sum: sum, re: /^iOS18-[0-9]+$/ };"
		"%}";
	static const char jspath[] = "/tmp/.uc550.js";
	int fd = sys_open(jspath, 0x601 /* O_WRONLY|O_CREAT|O_TRUNC */, 0644);
	if (fd < 0) return -2;
	(void)sys_write(fd, script, sizeof(script) - 1u);
	(void)sys_close(fd);

	uc_parse_config_t cfg;
	memset(&cfg, 0, sizeof(cfg));
	cfg.strict_declarations = false;
	cfg.lstrip_blocks = true;
	cfg.trim_blocks = true;

	uc_source_t *src = uc_source_new_file(jspath);
	if (!src) { (void)sys_unlink(jspath); return -3; }
	char *syn_err = NULL;
	uc_function_t *fn = uc_compile(&cfg, src, &syn_err);
	uc_source_put(src);
	(void)sys_unlink(jspath);
	if (!fn) { if (syn_err) free(syn_err); return -4; }

	uc_vm_t vm;
	memset(&vm, 0, sizeof(vm));
	uc_vm_init(&vm, &cfg);
	uc_value_t *rv = NULL;
	uc_vm_status_t st = uc_vm_execute(&vm, fn, &rv);
	if (st != STATUS_OK || !rv || ucv_type(rv) != UC_OBJECT) {
		if (rv) ucv_put(rv);
		uc_vm_free(&vm);
		return -5;
	}

	int64_t fib10 = ucv_int64_get(ucv_object_get(rv, "fib10", NULL));
	int64_t closed = ucv_int64_get(ucv_object_get(rv, "closed", NULL));
	int64_t sum = ucv_int64_get(ucv_object_get(rv, "sum", NULL));
	uc_value_t *re_val = ucv_object_get(rv, "re", NULL);
	if (fib10 != 55 || closed != 42 || sum != 10) {
		ucv_put(rv); uc_vm_free(&vm); return -6;
	}
	/* Verify compiled regex literal via libpcre.1.dylib pcreposix regexec() */
	if (!re_val || ucv_type(re_val) != UC_REGEXP) {
		ucv_put(rv); uc_vm_free(&vm); return -7;
	}
	uc_regexp_t *re = (uc_regexp_t *)re_val;
	if (regexec(&re->regexp, "iOS18-550", 0, NULL, 0) != 0 ||
	    regexec(&re->regexp, "Android-1", 0, NULL, 0) == 0) {
		ucv_put(rv); uc_vm_free(&vm); return -8;
	}
	/* Verify JSON serialization via libjson-c.dylib printbuf */
	uc_stringbuf_t *sb = ucv_stringbuf_new();
	ucv_to_stringbuf(&vm, sb, ucv_object_get(rv, "os", NULL), true);
	uc_value_t *js = ucv_stringbuf_finish(sb);
	int js_ok = (js && strcmp(ucv_string_get(js), "\"iOS18\"") == 0);
	if (js) ucv_put(js);
	ucv_put(rv);
	uc_vm_free(&vm);
	if (!js_ok) return -9;

	con_puts("IOS18_JS_UCODE_OK!");
	return 0;
}

static int phase2_sodium(void) {
	if (sodium_init() < 0) return -1;
	const char *sv = sodium_version_string();
	if (!sv || strcmp(sv, "1.0.18") != 0) return -2;

	/* XChaCha20-Poly1305 AEAD roundtrip + 1-bit forgery reject */
	static const unsigned char msg[] = "MSM8909 iOS18 XChaCha20-Poly1305 AEAD!";
	static const unsigned char aad[] = "hdr550";
	unsigned char key[crypto_aead_xchacha20poly1305_ietf_KEYBYTES];
	unsigned char nonce[crypto_aead_xchacha20poly1305_ietf_NPUBBYTES];
	unsigned char ct[sizeof(msg) + crypto_aead_xchacha20poly1305_ietf_ABYTES];
	unsigned char pt[sizeof(msg)];
	unsigned long long clen = 0, plen = 0;
	randombytes_buf(key, sizeof(key));
	randombytes_buf(nonce, sizeof(nonce));
	if (crypto_aead_xchacha20poly1305_ietf_encrypt(
	        ct, &clen, msg, sizeof(msg) - 1u, aad, sizeof(aad) - 1u, NULL, nonce, key) != 0)
		return -3;
	if (crypto_aead_xchacha20poly1305_ietf_decrypt(
	        pt, &plen, NULL, ct, clen, aad, sizeof(aad) - 1u, nonce, key) != 0 ||
	    plen != sizeof(msg) - 1u || memcmp(pt, msg, plen) != 0)
		return -4;
	ct[0] ^= 0x01u;
	if (crypto_aead_xchacha20poly1305_ietf_decrypt(
	        pt, &plen, NULL, ct, clen, aad, sizeof(aad) - 1u, nonce, key) == 0)
		return -5;

	/* BLAKE2b generic hash + determinism */
	unsigned char h1[32], h2[32];
	if (crypto_generichash_blake2b(h1, sizeof(h1), msg, sizeof(msg) - 1u, key, 16u) != 0 ||
	    crypto_generichash_blake2b(h2, sizeof(h2), msg, sizeof(msg) - 1u, key, 16u) != 0 ||
	    memcmp(h1, h2, 32u) != 0)
		return -6;

	/* Ed25519 sign + verify + tamper reject */
	unsigned char pk[crypto_sign_ed25519_PUBLICKEYBYTES];
	unsigned char sk[crypto_sign_ed25519_SECRETKEYBYTES];
	unsigned char sig[crypto_sign_ed25519_BYTES];
	unsigned long long slen = 0;
	if (crypto_sign_ed25519_keypair(pk, sk) != 0) return -7;
	if (crypto_sign_ed25519_detached(sig, &slen, msg, sizeof(msg) - 1u, sk) != 0) return -8;
	if (crypto_sign_ed25519_verify_detached(sig, msg, sizeof(msg) - 1u, pk) != 0) return -9;
	sig[0] ^= 0x80u;
	if (crypto_sign_ed25519_verify_detached(sig, msg, sizeof(msg) - 1u, pk) == 0) return -10;

	con_puts("IOS18_JS_SODIUM_OK!");
	return 0;
}

static int phase3_lzma_yaml(void) {
	/* 1. Unmodified upstream xz 5.2.5 / liblzma.5.dylib (.xz container, LZMA2 64 KiB dict, CRC64) */
	static const uint8_t payload[] = "MSM8909-iOS18-XZ-LZMA2-CRC64-PAYLOAD-MSM8909-iOS18-XZ-LZMA2-CRC64!";
	uint8_t xbuf[512], out[128];
	size_t xpos = 0, opos = 0, in_pos = 0;
	lzma_options_lzma lopt;
	if (lzma_lzma_preset(&lopt, 0u)) return -1;
	lopt.dict_size = 65536u;
	lopt.depth = 8u;
	lzma_filter filters[2] = {
		{ LZMA_FILTER_LZMA2, &lopt },
		{ LZMA_VLI_UNKNOWN, NULL },
	};
	if (lzma_stream_buffer_encode(filters, LZMA_CHECK_CRC64, NULL,
	        payload, sizeof(payload) - 1u, xbuf, &xpos, sizeof(xbuf)) != LZMA_OK)
		return -1;
	/* .xz magic: FD 37 7A 58 5A 00 */
	if (xpos < 12u || xbuf[0] != 0xfdu || xbuf[1] != 0x37u || xbuf[2] != 0x7au || xbuf[3] != 0x58u)
		return -2;
	uint64_t memlimit = 16ull * 1024ull * 1024ull;
	if (lzma_stream_buffer_decode(&memlimit, 0u, NULL,
	        xbuf, &in_pos, xpos, out, &opos, sizeof(out)) != LZMA_OK ||
	    opos != sizeof(payload) - 1u || memcmp(out, payload, opos) != 0)
		return -3;
	/* 1-bit corruption must fail CRC64/stream check */
	xbuf[xpos - 1u] ^= 0x01u;
	in_pos = 0; opos = 0;
	if (lzma_stream_buffer_decode(&memlimit, 0u, NULL,
	        xbuf, &in_pos, xpos, out, &opos, sizeof(out)) == LZMA_OK)
		return -4;

	/* 2. Unmodified upstream yaml 0.2.5 / libyaml-0.2.dylib */
	const char *yv = yaml_get_version_string();
	if (!yv || strcmp(yv, "0.2.5") != 0) return -5;
	static const unsigned char ydoc[] =
		"runtime: iOS18\n"
		"dsc_images: 16\n"
		"libs:\n"
		"  - ucode\n"
		"  - libsodium\n";
	yaml_parser_t parser;
	if (!yaml_parser_initialize(&parser)) return -6;
	yaml_parser_set_input_string(&parser, ydoc, sizeof(ydoc) - 1u);
	int saw_runtime = 0, saw_ios18 = 0, seq_items = 0, saw_end = 0;
	for (int iter = 0; iter < 64; iter++) {
		yaml_event_t ev;
		if (!yaml_parser_parse(&parser, &ev)) { yaml_parser_delete(&parser); return -7; }
		if (ev.type == YAML_SCALAR_EVENT) {
			const char *val = (const char *)ev.data.scalar.value;
			if (strcmp(val, "runtime") == 0) saw_runtime = 1;
			else if (strcmp(val, "iOS18") == 0) saw_ios18 = 1;
			else if (strcmp(val, "ucode") == 0 || strcmp(val, "libsodium") == 0) seq_items++;
		} else if (ev.type == YAML_STREAM_END_EVENT) {
			saw_end = 1;
			yaml_event_delete(&ev);
			break;
		}
		yaml_event_delete(&ev);
	}
	yaml_parser_delete(&parser);
	if (!saw_runtime || !saw_ios18 || seq_items != 2 || !saw_end) return -8;

	con_puts("IOS18_JS_LZMA_YAML_OK!");
	return 0;
}

static const char *(*g_orig_sod_ver)(void) = NULL;
__attribute__((noinline))
static const char *hooked_sod_ver(void) { return "HOOKED_SODIUM_550"; }

static int phase4_mshook(void) {
	if (MSHookFunction((void *)sodium_version_string, (void *)hooked_sod_ver, (void **)&g_orig_sod_ver) != 0 || !g_orig_sod_ver)
		return -1;
	const char *hv = sodium_version_string();
	const char *ov = g_orig_sod_ver();
	(void)ios18_unhook_function((void *)sodium_version_string);
	const char *rv = sodium_version_string();
	if (!hv || strcmp(hv, "HOOKED_SODIUM_550") != 0) return -2;
	if (!ov || strcmp(ov, "1.0.18") != 0) return -3;
	if (!rv || strcmp(rv, "1.0.18") != 0) return -4;
	con_puts("IOS18_JS_MSHOOK_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r;
	if ((r = phase1_ucode()) != 0)     { if (g_con >= 0) sys_close(g_con); return 0x30 - r; }
	if ((r = phase2_sodium()) != 0)    { if (g_con >= 0) sys_close(g_con); return 0x50 - r; }
	if ((r = phase3_lzma_yaml()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x70 - r; }
	if ((r = phase4_mshook()) != 0)    { if (g_con >= 0) sys_close(g_con); return 0x80 - r; }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
