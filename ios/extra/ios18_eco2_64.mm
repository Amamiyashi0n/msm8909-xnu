/*
 * Milestone #548:
 *   1. Real /extra/Info.plist parsed by NSBundle.mainBundle (zero hardcoded fallback)
 *   2. 9-image dyld_shared_cache_arm64e dynamically serving 3 additional unmodified
 *      upstream Apple/POSIX system libraries:
 *        - /usr/lib/libbz2.1.0.dylib  (bzip2 1.0.8)
 *        - /usr/lib/libexpat.1.dylib  (expat 2.4.7)
 *        - /usr/lib/libjson-c.dylib   (json-c 0.15)
 *   3. Live MSHookFunction interception of unmodified DSC BZ2_bzlibVersion()
 *      + live Library Validation (dlopen rejects 1-bit tampered signed .dylib)
 */
#include <stddef.h>
#include <stdint.h>

extern "C" {
extern int   sys_open(const char *path, int flags, int mode);
extern long  sys_read(int fd, void *buf, size_t n);
extern long  sys_write(int fd, const void *buf, size_t n);
extern int   sys_close(int fd);
extern int   sys_unlink(const char *path);
extern int   ios18_strcmp(const char *a, const char *b);
extern int   ios18_memcmp(const void *a, const void *b, size_t n);
extern size_t ios18_strlen(const char *s);
extern const char *ios18_strstr(const char *h, const char *n);
extern void *ios18_memset(void *d, int c, size_t n);
extern void *dlopen(const char *path, int mode);
extern void *dlsym(void *handle, const char *sym);
extern int   dlclose(void *handle);
extern int   MSHookFunction(void *target, void *replacement, void **orig);
extern int   ios18_unhook_function(void *target);
extern uint32_t _dyld_image_count(void);
extern const char *_dyld_get_image_name(uint32_t idx);
extern const void *_dyld_get_image_header(uint32_t idx);
extern const char *BZ2_bzlibVersion(void);
extern int BZ2_bzBuffToBuffCompress(char *dest, unsigned int *destLen, char *source, unsigned int sourceLen, int blockSize100k, int verbosity, int workFactor);
extern int BZ2_bzBuffToBuffDecompress(char *dest, unsigned int *destLen, char *source, unsigned int sourceLen, int small, int verbosity);
extern const char *XML_ExpatVersion(void);
extern void *XML_ParserCreateNS(const char *encoding, char nsSep);
extern void XML_SetElementHandler(void *p, void (*s)(void *, const char *, const char **), void (*e)(void *, const char *));
extern void XML_SetCharacterDataHandler(void *p, void (*h)(void *, const char *, int));
extern void XML_SetUserData(void *p, void *ud);
extern int  XML_Parse(void *p, const char *s, int len, int isFinal);
extern void XML_ParserFree(void *p);
extern const char *json_c_version(void);
extern void *json_tokener_parse(const char *str);
extern int   json_pointer_get(void *obj, const char *path, void **res);
extern const char *json_object_get_string(void *obj);
extern int32_t json_object_get_int(void *obj);
extern const char *json_object_to_json_string_ext(void *obj, int flags);
extern int   json_object_put(void *obj);
}

@interface NSObject
@end
@interface NSString : NSObject
- (const char *)UTF8String;
@end
@interface NSBundle : NSObject
+ (NSBundle *)mainBundle;
- (id)objectForInfoDictionaryKey:(NSString *)key;
@end

static int g_con = -1;
static void con_puts(const char *s) { if (g_con >= 0) (void)sys_write(g_con, s, ios18_strlen(s)); }

static int check_in_dsc(const char *canon_name) {
	uint32_t cnt = _dyld_image_count();
	uint64_t reg_sz = *(const uint64_t *)((unsigned long)0x1800001c8ull);
	for (uint32_t i = 0u; i < cnt; i++) {
		const char *nm = _dyld_get_image_name(i);
		if (nm && ios18_strcmp(nm, canon_name) == 0) {
			uint64_t base = (uint64_t)(unsigned long)_dyld_get_image_header(i);
			return (base >= 0x180000000ull && base < 0x180000000ull + reg_sz);
		}
	}
	return 0;
}

static int phase1_bundle_plist(void) {
	NSBundle *b = [NSBundle mainBundle];
	if (!b) return -1;
	NSString *bid = (NSString *)[b objectForInfoDictionaryKey:@"CFBundleIdentifier"];
	NSString *dn  = (NSString *)[b objectForInfoDictionaryKey:@"CFBundleDisplayName"];
	NSString *ver = (NSString *)[b objectForInfoDictionaryKey:@"CFBundleShortVersionString"];
	NSString *cnt = (NSString *)[b objectForInfoDictionaryKey:@"MSM8909SharedCacheCount"];
	if (!bid || ios18_strcmp([bid UTF8String], "com.msm8909.ios18.runtime") != 0) return -2;
	if (!dn  || ios18_strcmp([dn UTF8String], "MSM8909 iOS 18") != 0) return -3;
	if (!ver || ios18_strcmp([ver UTF8String], "18.0") != 0) return -4;
	if (!cnt || ios18_strcmp([cnt UTF8String], "24") != 0) return -5;
	con_puts("IOS18_ECO2_BUNDLE_OK!");
	return 0;
}

struct xml_st { int tags; int saw_ns; char txt[32]; int tlen; };
static void x_start(void *ud, const char *name, const char **attrs) {
	struct xml_st *st = (struct xml_st *)ud;
	st->tags++;
	if (ios18_strstr(name, "urn:ios18|item") != NULL) {
		for (int i = 0; attrs && attrs[i]; i += 2)
			if (ios18_strcmp(attrs[i], "arch") == 0 && ios18_strcmp(attrs[i + 1], "arm64") == 0) st->saw_ns = 1;
	}
}
static void x_end(void *ud, const char *name) { (void)ud; (void)name; }
static void x_txt(void *ud, const char *s, int len) {
	struct xml_st *st = (struct xml_st *)ud;
	for (int i = 0; i < len && st->tlen < 30; i++) {
		if (s[i] != ' ' && s[i] != '\n') st->txt[st->tlen++] = s[i];
	}
	st->txt[st->tlen] = '\0';
}

static int phase2_dsc_upstream_libs(void) {
	if (!check_in_dsc("/extra/libbz2.1.0.dylib")) return -1;
	if (!check_in_dsc("/extra/libexpat.1.dylib")) return -2;
	if (!check_in_dsc("/extra/libjson-c.dylib")) return -3;

	/* 1. Unmodified upstream bzip2 1.0.8 */
	const char *bv = BZ2_bzlibVersion();
	if (!bv || !ios18_strstr(bv, "1.0.8")) return -4;
	static const char msg[] =
		"MSM8909_IOS18_BZIP2_1_0_8_SHARED_CACHE_TEST!"
		"MSM8909_IOS18_BZIP2_1_0_8_SHARED_CACHE_TEST!"
		"MSM8909_IOS18_BZIP2_1_0_8_SHARED_CACHE_TEST!";
	char cbuf[256], dbuf[256];
	unsigned int clen = sizeof(cbuf), dlen = sizeof(dbuf);
	if (BZ2_bzBuffToBuffCompress(cbuf, &clen, (char *)msg, (unsigned int)(sizeof(msg) - 1u), 1, 0, 0) != 0) return -5;
	if (clen < 16u || cbuf[0] != 'B' || cbuf[1] != 'Z' || cbuf[2] != 'h') return -6;
	if (BZ2_bzBuffToBuffDecompress(dbuf, &dlen, cbuf, clen, 0, 0) != 0) return -7;
	if (dlen != sizeof(msg) - 1u || ios18_memcmp(dbuf, msg, dlen) != 0) return -8;
	cbuf[clen - 2u] ^= 0x01u;
	dlen = sizeof(dbuf);
	if (BZ2_bzBuffToBuffDecompress(dbuf, &dlen, cbuf, clen, 0, 0) == 0) return -9;

	/* 2. Unmodified upstream expat 2.4.7 (namespace-aware XML + malformed reject) */
	const char *ev = XML_ExpatVersion();
	if (!ev || !ios18_strstr(ev, "2.4.7")) return -10;
	static const char xml[] = "<root xmlns:i=\"urn:ios18\"><i:item arch=\"arm64\">EXPAT_OK</i:item></root>";
	struct xml_st st; ios18_memset(&st, 0, sizeof(st));
	void *xp = XML_ParserCreateNS(NULL, '|');
	if (!xp) return -11;
	XML_SetUserData(xp, &st);
	XML_SetElementHandler(xp, x_start, x_end);
	XML_SetCharacterDataHandler(xp, x_txt);
	int xrc = XML_Parse(xp, xml, (int)(sizeof(xml) - 1u), 1);
	XML_ParserFree(xp);
	if (xrc != 1 || st.tags != 2 || !st.saw_ns || ios18_strcmp(st.txt, "EXPAT_OK") != 0) return -12;
	void *bp = XML_ParserCreateNS(NULL, '|');
	int bad_rc = XML_Parse(bp, "<bad></oops>", 12, 1);
	XML_ParserFree(bp);
	if (bad_rc != 0) return -13;

	/* 3. Unmodified upstream json-c 0.15 (parse + JSON Pointer + serialize + malformed reject) */
	const char *jv = json_c_version();
	if (!jv || ios18_strcmp(jv, "0.15") != 0) return -14;
	static const char jtxt[] = "{\"os\":\"iOS\",\"ver\":18,\"dsc\":{\"imgs\":9,\"tag\":\"ECO2\"}}";
	void *root = json_tokener_parse(jtxt);
	if (!root) return -15;
	void *v_ver = NULL, *v_tag = NULL, *v_imgs = NULL;
	if (json_pointer_get(root, "/ver", &v_ver) != 0 || json_object_get_int(v_ver) != 18) { json_object_put(root); return -16; }
	if (json_pointer_get(root, "/dsc/imgs", &v_imgs) != 0 || json_object_get_int(v_imgs) != 9) { json_object_put(root); return -17; }
	if (json_pointer_get(root, "/dsc/tag", &v_tag) != 0 || ios18_strcmp(json_object_get_string(v_tag), "ECO2") != 0) { json_object_put(root); return -18; }
	const char *ser = json_object_to_json_string_ext(root, 0);
	if (!ser || !ios18_strstr(ser, "\"ECO2\"")) { json_object_put(root); return -19; }
	json_object_put(root);
	if (json_tokener_parse("{bad") != NULL) return -20;

	con_puts("IOS18_ECO2_LIBS_OK!");
	return 0;
}

static const char *(*g_orig_bz_ver)(void) = NULL;
__attribute__((noinline))
static const char *hooked_bz_ver(void) {
	return "HOOKED_BZ2_548";
}

static uint8_t g_plug_buf[32768];
static int phase3_lv_and_hook(void) {
	/* 1. Live MSHookFunction on unmodified DSC BZ2_bzlibVersion() */
	if (MSHookFunction((void *)BZ2_bzlibVersion, (void *)hooked_bz_ver, (void **)&g_orig_bz_ver) != 0 || !g_orig_bz_ver)
		return -1;
	const char *hv = BZ2_bzlibVersion();
	const char *ov = g_orig_bz_ver();
	(void)ios18_unhook_function((void *)BZ2_bzlibVersion);
	const char *rv = BZ2_bzlibVersion();
	if (!hv || ios18_strcmp(hv, "HOOKED_BZ2_548") != 0) return -2;
	if (!ov || !ios18_strstr(ov, "1.0.8")) return -3;
	if (!rv || !ios18_strstr(rv, "1.0.8")) return -4;

	/* 2. Library Validation: 1-bit tampered signed .dylib must be rejected by dlopen() */
	const char *bad_p = "/tmp/lv_bad_plug.dylib";
	int rfd = sys_open("/extra/ios18_plug64.dylib", 0, 0);
	if (rfd < 0) return -5;
	long tot = 0, n;
	while (tot < (long)sizeof(g_plug_buf) && (n = sys_read(rfd, g_plug_buf + tot, sizeof(g_plug_buf) - (size_t)tot)) > 0) tot += n;
	sys_close(rfd);
	if (tot < 0x1000) return -6;
	g_plug_buf[0x0800] ^= 0x01u;
	(void)sys_unlink(bad_p);
	int wfd = sys_open(bad_p, 0x0601, 0755);
	if (wfd < 0) return -7;
	long wn = sys_write(wfd, g_plug_buf, (size_t)tot);
	sys_close(wfd);
	if (wn != tot) { (void)sys_unlink(bad_p); return -8; }
	void *bad_h = dlopen(bad_p, 1);
	(void)sys_unlink(bad_p);
	if (bad_h != NULL) { (void)dlclose(bad_h); return -9; }
	void *ok_h = dlopen("/extra/ios18_plug64.dylib", 1);
	if (!ok_h) return -10;
	(void)dlclose(ok_h);

	con_puts("IOS18_ECO2_LV_HOOK_OK!");
	return 0;
}

int main(void) {
	g_con = sys_open("/dev/console", 2, 0);
	int r;
	if ((r = phase1_bundle_plist()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x40 - r; }
	if ((r = phase2_dsc_upstream_libs()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x50 - r; }
	if ((r = phase3_lv_and_hook()) != 0) { if (g_con >= 0) sys_close(g_con); return 0x70 - r; }
	if (g_con >= 0) sys_close(g_con);
	return 0x18;
}
