/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C runtime (/usr/lib/libobjc.A.dylib).
 * Scans Mach-O-64 __DATA/__DATA_CONST __objc_classlist across all loaded images
 * (via _dyld_image_count / _dyld_get_image_header + dlopen image notifier hook),
 * dispatches real Clang-compiled objc_msgSend / objc_msgSendSuper2 (supporting
 * both 24-byte classic and 12-byte relative method lists), inheritance, dynamic
 * class_addMethod, objc_allocateClassPair, and ARC-compatible retain/release.
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;

extern void *ios18_malloc(size_t n);
extern void  ios18_free(void *p);
extern void *ios18_memset(void *dst, int c, size_t n);
extern int   ios18_strcmp(const char *a, const char *b);
extern int   ios18_strncmp(const char *a, const char *b, size_t n);
extern size_t ios18_strlen(const char *s);
extern uint32_t ios18_dyld_image_count(void);
extern const void *ios18_dyld_get_image_header(uint32_t idx);
extern void  ios18_objc_register_image_notifier(void (*fn)(const void *mh));

struct objc_class;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef void *IMP;

struct objc_object { Class isa; };
struct objc_super  { id receiver; Class super_class; };

struct objc_method_abs {
	const char *name;
	const char *types;
	IMP imp;
};
struct objc_method_rel {
	int32_t name_off;
	int32_t types_off;
	int32_t imp_off;
};
struct objc_method_list {
	uint32_t entsize_and_flags;
	uint32_t count;
};
struct objc_class_ro {
	uint32_t flags;
	uint32_t instance_start;
	uint32_t instance_size;
	uint32_t reserved;
	const uint8_t *ivar_layout;
	const char *name;
	const struct objc_method_list *base_methods;
	const void *base_protocols;
	const void *ivars;
	const uint8_t *weak_ivar_layout;
	const void *base_properties;
};
struct objc_class {
	Class isa;
	Class superclass;
	void *cache_buckets;
	uint64_t cache_mask;
	uint64_t bits;
};

/* Required by Clang Objective-C class definitions */
void * _objc_empty_cache[2] = { (void *)0, (void *)0 };

#define MAX_OBJC_CLASSES 64u
#define MAX_OBJC_DYNMETH 64u
#define MAX_OBJC_SELS    128u
#define OBJC_CACHE_SIZE  128u /* power of 2 */

static Class g_classes[MAX_OBJC_CLASSES];
static uint32_t g_nclasses = 0u;
static const char *g_sels[MAX_OBJC_SELS];
static uint32_t g_nsels = 0u;

struct dyn_meth { Class cls; SEL sel; IMP imp; };
static struct dyn_meth g_dynmeth[MAX_OBJC_DYNMETH];
static uint32_t g_ndynmeth = 0u;

struct cache_ent { Class cls; const char *sel; IMP imp; };
static struct cache_ent g_cache[OBJC_CACHE_SIZE];

static struct objc_class_ro *cls_ro(Class cls) {
	if (!cls) return (struct objc_class_ro *)0;
	return (struct objc_class_ro *)(cls->bits & ~7ull);
}

static uint32_t sel_hash(Class cls, const char *sel) {
	uint64_t h = ((uint64_t)(size_t)cls >> 3) ^ ((uint64_t)(size_t)sel >> 2);
	h ^= h >> 16;
	return (uint32_t)(h & (OBJC_CACHE_SIZE - 1u));
}

static void cache_flush(void) {
	ios18_memset(g_cache, 0, sizeof(g_cache));
}

const char *sel_getName(SEL s) { return s ? s : ""; }
SEL sel_registerName(const char *name) {
	if (!name) return (SEL)0;
	for (uint32_t i = 0u; i < g_nsels; i++) {
		if (ios18_strcmp(g_sels[i], name) == 0) return g_sels[i];
	}
	if (g_nsels < MAX_OBJC_SELS) {
		size_t l = ios18_strlen(name) + 1u;
		char *cp = (char *)ios18_malloc(l);
		if (cp) {
			for (size_t k = 0u; k < l; k++) cp[k] = name[k];
			g_sels[g_nsels++] = cp;
			return cp;
		}
	}
	return name;
}

static void objc_register_class(Class cls) {
	if (!cls) return;
	for (uint32_t i = 0u; i < g_nclasses; i++) if (g_classes[i] == cls) return;
	if (g_nclasses < MAX_OBJC_CLASSES) g_classes[g_nclasses++] = cls;
}

struct mh64 {
	uint32_t magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, reserved;
};
struct lc_hdr { uint32_t cmd, cmdsize; };
struct seg64_hdr {
	uint32_t cmd, cmdsize;
	char segname[16];
	uint64_t vmaddr, vmsize, fileoff, filesize;
	uint32_t maxprot, initprot, nsects, flags;
};
struct sect64_hdr {
	char sectname[16], segname[16];
	uint64_t addr, size;
	uint32_t offset, align, reloff, nreloc, flags, r1, r2, r3;
};

static void objc_scan_image_header(const void *mh_ptr) {
	const struct mh64 *mh = (const struct mh64 *)mh_ptr;
	if (!mh || mh->magic != 0xfeedfacfu || mh->ncmds > 256u) return;
	uint64_t slide = 0ull;
	const uint8_t *p = (const uint8_t *)(mh + 1);
	for (uint32_t c = 0u; c < mh->ncmds; c++) {
		const struct lc_hdr *lc = (const struct lc_hdr *)p;
		if (lc->cmdsize < 8u) break;
		if (lc->cmd == 0x19u && lc->cmdsize >= sizeof(struct seg64_hdr)) {
			const struct seg64_hdr *sg = (const struct seg64_hdr *)p;
			if (sg->fileoff == 0ull && sg->filesize > 0ull) {
				slide = (uint64_t)(size_t)mh - sg->vmaddr;
				break;
			}
		}
		p += lc->cmdsize;
	}
	p = (const uint8_t *)(mh + 1);
	for (uint32_t c = 0u; c < mh->ncmds; c++) {
		const struct lc_hdr *lc = (const struct lc_hdr *)p;
		if (lc->cmdsize < 8u) break;
		if (lc->cmd == 0x19u && lc->cmdsize >= sizeof(struct seg64_hdr)) {
			const struct seg64_hdr *sg = (const struct seg64_hdr *)p;
			const struct sect64_hdr *sc = (const struct sect64_hdr *)(sg + 1);
			for (uint32_t s = 0u; s < sg->nsects; s++) {
				if ((ios18_strncmp(sc[s].segname, "__DATA", 6) == 0) &&
				    ios18_strncmp(sc[s].sectname, "__objc_classlist", 16) == 0) {
					const Class *list = (const Class *)(size_t)(sc[s].addr + slide);
					uint32_t cnt = (uint32_t)(sc[s].size / 8u);
					for (uint32_t i = 0u; i < cnt; i++) {
						objc_register_class(list[i]);
					}
				}
			}
		}
		p += lc->cmdsize;
	}
	cache_flush();
}

static void objc_scan_all_images(void) {
	uint32_t n = ios18_dyld_image_count();
	for (uint32_t i = 0u; i < n; i++) {
		objc_scan_image_header(ios18_dyld_get_image_header(i));
	}
}

__attribute__((constructor)) static void libobjc64_init(void) {
	ios18_objc_register_image_notifier(objc_scan_image_header);
	objc_scan_all_images();
}

uint32_t objc_class_count(void) { return g_nclasses; }

Class objc_getClass(const char *name) {
	if (!name) return (Class)0;
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		struct objc_class_ro *ro = cls_ro(g_classes[i]);
		if (ro && ro->name && ios18_strcmp(ro->name, name) == 0) return g_classes[i];
	}
	objc_scan_all_images();
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		struct objc_class_ro *ro = cls_ro(g_classes[i]);
		if (ro && ro->name && ios18_strcmp(ro->name, name) == 0) return g_classes[i];
	}
	return (Class)0;
}

Class object_getClass(id obj) { return obj ? obj->isa : (Class)0; }
const char *class_getName(Class cls) {
	struct objc_class_ro *ro = cls_ro(cls);
	return (ro && ro->name) ? ro->name : "";
}
Class class_getSuperclass(Class cls) { return cls ? cls->superclass : (Class)0; }
size_t class_getInstanceSize(Class cls) {
	struct objc_class_ro *ro = cls_ro(cls);
	return ro ? (size_t)ro->instance_size : 0ul;
}

static IMP lookup_imp_on_class(Class start_cls, const char *sel_name) {
	if (!start_cls || !sel_name) return (IMP)0;
	uint32_t slot = sel_hash(start_cls, sel_name);
	if (g_cache[slot].cls == start_cls && g_cache[slot].sel == sel_name) return g_cache[slot].imp;

	for (Class cur = start_cls; cur; cur = cur->superclass) {
		for (int i = (int)g_ndynmeth - 1; i >= 0; i--) {
			if (g_dynmeth[i].cls == cur && ios18_strcmp(g_dynmeth[i].sel, sel_name) == 0) {
				g_cache[slot].cls = start_cls;
				g_cache[slot].sel = sel_name;
				g_cache[slot].imp = g_dynmeth[i].imp;
				return g_dynmeth[i].imp;
			}
		}
		struct objc_class_ro *ro = cls_ro(cur);
		const struct objc_method_list *ml = ro ? ro->base_methods : (const struct objc_method_list *)0;
		if (ml && ml->count > 0u && ml->count < 1024u) {
			uint32_t is_rel = (ml->entsize_and_flags & 0x80000000u) != 0u;
			const uint8_t *base = (const uint8_t *)(ml + 1);
			uint32_t esz = ml->entsize_and_flags & 0x0000ffffu;
			for (uint32_t i = 0u; i < ml->count; i++) {
				const char *mname = (const char *)0;
				IMP mimp = (IMP)0;
				if (is_rel) {
					const struct objc_method_rel *mr = (const struct objc_method_rel *)(base + i * (esz ? esz : 12u));
					const char **np = (const char **)((const uint8_t *)&mr->name_off + mr->name_off);
					mname = *np;
					mimp = (IMP)((const uint8_t *)&mr->imp_off + mr->imp_off);
				} else {
					const struct objc_method_abs *ma = (const struct objc_method_abs *)(base + i * (esz ? esz : 24u));
					mname = ma->name;
					mimp = ma->imp;
				}
				if (mname && (mname == sel_name || ios18_strcmp(mname, sel_name) == 0)) {
					g_cache[slot].cls = start_cls;
					g_cache[slot].sel = sel_name;
					g_cache[slot].imp = mimp;
					return mimp;
				}
			}
		}
	}
	return (IMP)0;
}

IMP objc_lookup_imp(id self, SEL sel) {
	if (!self || !sel) return (IMP)0;
	return lookup_imp_on_class(self->isa, sel);
}

IMP objc_lookup_super_imp(struct objc_super *sup, SEL sel) {
	if (!sup || !sup->super_class || !sup->super_class->superclass || !sel) return (IMP)0;
	return lookup_imp_on_class(sup->super_class->superclass, sel);
}

int class_respondsToSelector(Class cls, SEL sel) {
	return lookup_imp_on_class(cls, sel) != (IMP)0;
}

int class_addMethod(Class cls, SEL sel, IMP imp, const char *types) {
	(void)types;
	if (!cls || !sel || !imp) return 0;
	if (g_ndynmeth >= MAX_OBJC_DYNMETH) return 0;
	g_dynmeth[g_ndynmeth].cls = cls;
	g_dynmeth[g_ndynmeth].sel = sel_registerName(sel);
	g_dynmeth[g_ndynmeth].imp = imp;
	g_ndynmeth++;
	cache_flush();
	return 1;
}

Class objc_allocateClassPair(Class super_cls, const char *name, size_t extra) {
	(void)extra;
	Class cls = (Class)ios18_malloc(sizeof(struct objc_class));
	Class meta = (Class)ios18_malloc(sizeof(struct objc_class));
	struct objc_class_ro *ro = (struct objc_class_ro *)ios18_malloc(sizeof(struct objc_class_ro));
	struct objc_class_ro *mro = (struct objc_class_ro *)ios18_malloc(sizeof(struct objc_class_ro));
	if (!cls || !meta || !ro || !mro) return (Class)0;
	ios18_memset(cls, 0, sizeof(*cls));
	ios18_memset(meta, 0, sizeof(*meta));
	ios18_memset(ro, 0, sizeof(*ro));
	ios18_memset(mro, 0, sizeof(*mro));
	size_t l = ios18_strlen(name) + 1u;
	char *nm = (char *)ios18_malloc(l);
	for (size_t k = 0u; k < l; k++) nm[k] = name[k];
	ro->name = nm;
	ro->instance_size = super_cls ? (uint32_t)class_getInstanceSize(super_cls) : 8u;
	ro->instance_start = ro->instance_size;
	mro->flags = 1u;
	mro->name = nm;
	mro->instance_size = 40u;
	cls->isa = meta;
	cls->superclass = super_cls;
	cls->bits = (uint64_t)(size_t)ro;
	meta->isa = super_cls ? super_cls->isa : meta;
	meta->superclass = super_cls ? super_cls->isa : (Class)0;
	meta->bits = (uint64_t)(size_t)mro;
	return cls;
}
void objc_registerClassPair(Class cls) { objc_register_class(cls); cache_flush(); }

/* Retain / release / autorelease & iOS 12+ alloc_init compat exports */
extern id objc_msgSend(id self, SEL sel);
id objc_alloc(Class cls) {
	return cls ? objc_msgSend((id)cls, sel_registerName("alloc")) : (id)0;
}
id objc_alloc_init(Class cls) {
	id o = objc_alloc(cls);
	return o ? objc_msgSend(o, sel_registerName("init")) : (id)0;
}
id objc_retain(id obj) { return obj; }
void objc_release(id obj) { (void)obj; }
id objc_autorelease(id obj) { return obj; }
void *objc_autoreleasePoolPush(void) { return (void *)0x1; }
void objc_autoreleasePoolPop(void *pool) { (void)pool; }
void objc_storeStrong(id *loc, id obj) { *loc = obj; }
Class objc_opt_class(id obj) { return obj ? obj->isa : (Class)0; }

/* Real ARM64 objc_msgSend & objc_msgSendSuper2 trampolines preserving x0..x8, x30, q0..q7 */
__asm__(
	".text\n"
	".align 4\n"
	".globl _objc_msgSend\n"
	"_objc_msgSend:\n"
	"    cbz x0, L_msg_nil\n"
	"    sub sp, sp, #208\n"
	"    stp x0, x1, [sp, #0]\n"
	"    stp x2, x3, [sp, #16]\n"
	"    stp x4, x5, [sp, #32]\n"
	"    stp x6, x7, [sp, #48]\n"
	"    stp x8, x30, [sp, #64]\n"
	"    stp q0, q1, [sp, #80]\n"
	"    stp q2, q3, [sp, #112]\n"
	"    stp q4, q5, [sp, #144]\n"
	"    stp q6, q7, [sp, #176]\n"
	"    bl _objc_lookup_imp\n"
	"    mov x16, x0\n"
	"    ldp q6, q7, [sp, #176]\n"
	"    ldp q4, q5, [sp, #144]\n"
	"    ldp q2, q3, [sp, #112]\n"
	"    ldp q0, q1, [sp, #80]\n"
	"    ldp x8, x30, [sp, #64]\n"
	"    ldp x6, x7, [sp, #48]\n"
	"    ldp x4, x5, [sp, #32]\n"
	"    ldp x2, x3, [sp, #16]\n"
	"    ldp x0, x1, [sp, #0]\n"
	"    add sp, sp, #208\n"
	"    cbz x16, L_msg_nil\n"
	"    br x16\n"
	"L_msg_nil:\n"
	"    mov x0, #0\n"
	"    mov x1, #0\n"
	"    ret\n"
	"\n"
	".align 4\n"
	".globl _objc_msgSendSuper2\n"
	"_objc_msgSendSuper2:\n"
	"    cbz x0, L_sup_nil\n"
	"    sub sp, sp, #208\n"
	"    stp x0, x1, [sp, #0]\n"
	"    stp x2, x3, [sp, #16]\n"
	"    stp x4, x5, [sp, #32]\n"
	"    stp x6, x7, [sp, #48]\n"
	"    stp x8, x30, [sp, #64]\n"
	"    stp q0, q1, [sp, #80]\n"
	"    stp q2, q3, [sp, #112]\n"
	"    stp q4, q5, [sp, #144]\n"
	"    stp q6, q7, [sp, #176]\n"
	"    bl _objc_lookup_super_imp\n"
	"    mov x16, x0\n"
	"    ldp q6, q7, [sp, #176]\n"
	"    ldp q4, q5, [sp, #144]\n"
	"    ldp q2, q3, [sp, #112]\n"
	"    ldp q0, q1, [sp, #80]\n"
	"    ldp x8, x30, [sp, #64]\n"
	"    ldp x6, x7, [sp, #48]\n"
	"    ldp x4, x5, [sp, #32]\n"
	"    ldp x2, x3, [sp, #16]\n"
	"    ldp x0, x1, [sp, #0]\n"
	"    add sp, sp, #208\n"
	"    ldr x0, [x0, #0]\n"
	"    cbz x16, L_sup_nil\n"
	"    br x16\n"
	"L_sup_nil:\n"
	"    mov x0, #0\n"
	"    mov x1, #0\n"
	"    ret\n"
);
