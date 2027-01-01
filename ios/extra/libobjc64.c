/*
 * Genuine 64-bit ARM64 iOS 18.0 Objective-C runtime (/usr/lib/libobjc.A.dylib).
 * Features:
 *   - Thread-safe (os_unfair_lock) class/selector/dynmeth/cache/refcount/weak tables
 *   - Scans Mach-O-64 __DATA/__DATA_CONST __objc_classlist & __objc_catlist
 *   - Merges Objective-C Categories (instance & class methods) and invokes +load
 *   - Real side-table ARC refcounting (objc_retain/release/autorelease/PoolPush/Pop)
 *     calling -[self dealloc] at refcount 0 while keeping static @"..." immortal
 *   - Zeroing __weak references (objc_initWeak/storeWeak/loadWeakRetained/destroyWeak)
 *   - @synchronized, atomic/nonatomic properties, and real ARM64 msgSend/msgSendSuper2
 */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef signed char int8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef struct { uint32_t _os_unfair_lock_opaque; } os_unfair_lock;

extern void *ios18_malloc(size_t n);
extern void  ios18_free(void *p);
extern void *ios18_memset(void *dst, int c, size_t n);
extern void *ios18_memcpy(void *dst, const void *src, size_t n);
extern int   ios18_strcmp(const char *a, const char *b);
extern int   ios18_strncmp(const char *a, const char *b, size_t n);
extern size_t ios18_strlen(const char *s);
extern uint32_t ios18_dyld_image_count(void);
extern const void *ios18_dyld_get_image_header(uint32_t idx);
extern long _dyld_get_image_vmaddr_slide(uint32_t idx);
extern void  ios18_objc_register_image_notifier(void (*fn)(const void *mh));
extern void  ios18_register_objc_retain_release(void *(*ret_fn)(void *), void (*rel_fn)(void *));
extern void  os_unfair_lock_lock(os_unfair_lock *lk);
extern void  os_unfair_lock_unlock(os_unfair_lock *lk);
extern void *_Block_copy(const void *b);
extern void  _Block_release(const void *b);
extern int   ios18_pthread_key_create(uint32_t *out_key, void (*dtor)(void *));
extern int   ios18_pthread_setspecific(uint32_t key, const void *val);
extern void *ios18_pthread_getspecific(uint32_t key);
extern uint64_t ios18_pthread_self(void);
extern int   ios18_sched_yield(void);

struct objc_class;
typedef struct objc_class *Class;
typedef struct objc_object *id;
typedef const char *SEL;
typedef void *IMP;

struct objc_object { Class isa; };
struct objc_super  { id receiver; Class super_class; };
struct objc_method_abs { const char *name; const char *types; IMP imp; };
struct objc_method_rel { int32_t name_off; int32_t types_off; int32_t imp_off; };
struct objc_method_list { uint32_t entsize_and_flags; uint32_t count; };
struct objc_class_ro {
	uint32_t flags, instance_start, instance_size, reserved;
	const uint8_t *ivar_layout;
	const char *name;
	const struct objc_method_list *base_methods;
	const void *base_protocols, *ivars;
	const uint8_t *weak_ivar_layout;
	const void *base_properties;
};
struct objc_class {
	Class isa, superclass;
	void *cache_buckets;
	uint64_t cache_mask, bits;
};
struct objc_category {
	const char *name;
	Class cls;
	const struct objc_method_list *instance_methods;
	const struct objc_method_list *class_methods;
	const void *protocols;
	const void *instance_properties;
};

void *_objc_empty_cache[2] = { (void *)0, (void *)0 };

#define MAX_OBJC_CLASSES 256u
#define MAX_OBJC_DYNMETH 512u
#define MAX_OBJC_SELS    512u
#define MAX_RC_ENTRIES   4096u
#define MAX_WEAK_ENTRIES 512u
#define MAX_POOL_ITEMS   512u
#define MAX_ASSOC_ENTS   512u
#define OBJC_CACHE_SIZE  512u

static os_unfair_lock g_objc_lock = { 0u };
static Class g_classes[MAX_OBJC_CLASSES];
static uint32_t g_nclasses = 0u;
static const char *g_sels[MAX_OBJC_SELS];
static uint32_t g_nsels = 0u;
struct dyn_meth { Class cls; SEL sel; IMP imp; };
static struct dyn_meth g_dynmeth[MAX_OBJC_DYNMETH];
static uint32_t g_ndynmeth = 0u;
struct cache_ent { Class cls; const char *sel; IMP imp; };
static struct cache_ent g_cache[OBJC_CACHE_SIZE];

/* Side-table refcount & zeroing weak table (keeps static @"..." immortal!) */
struct rc_ent { id obj; int32_t count; uint32_t deallocating; };
static struct rc_ent g_rc[MAX_RC_ENTRIES];
struct weak_ent { id *loc; id target; };
static struct weak_ent g_weak[MAX_WEAK_ENTRIES];
static uint32_t g_nweak_active = 0u;
struct pool_state { id items[MAX_POOL_ITEMS]; uint32_t top; };
static uint32_t g_pool_key = 0u;
static struct pool_state g_main_pool;
struct assoc_ent { id obj; const void *key; id val; uint32_t policy; };
static struct assoc_ent g_assoc[MAX_ASSOC_ENTS];
static uint32_t g_nassoc_active = 0u;
struct init_ent { Class cls; volatile uint32_t state; uint32_t _pad; volatile uint64_t owner_tid; };
static struct init_ent g_inited_cls[MAX_OBJC_CLASSES];
static uint32_t g_ninited_cls = 0u;
extern int ios18_sched_yield(void);
struct sync_stripe { os_unfair_lock guard; volatile uint64_t owner; volatile uint32_t depth; };
static struct sync_stripe g_sync_stripes[16];

void objc_release(id obj);
static void free_pool_state(void *p) {
	struct pool_state *ps = (struct pool_state *)p;
	if (!ps || ps == &g_main_pool) return;
	while (ps->top > 0u) {
		id o = ps->items[--ps->top];
		if (o) objc_release(o);
	}
	ios18_free(ps);
}

static struct pool_state *cur_pool(void) {
	if (g_pool_key == 0u) return &g_main_pool;
	struct pool_state *ps = (struct pool_state *)ios18_pthread_getspecific(g_pool_key);
	if (!ps) {
		ps = (struct pool_state *)ios18_malloc(sizeof(*ps));
		if (!ps) return &g_main_pool;
		ios18_memset(ps, 0, sizeof(*ps));
		(void)ios18_pthread_setspecific(g_pool_key, ps);
	}
	return ps;
}

struct objc_ivar_raw { int32_t *offset; const char *name; const char *type; uint32_t align_raw, size; };
struct objc_ivar_list_raw { uint32_t entsize, count; };
struct reconciled_ent { Class cls; size_t inst_size; uint32_t ivars_slid; };
static struct reconciled_ent g_reconciled[MAX_OBJC_CLASSES];
static uint32_t g_nreconciled = 0u;
static size_t reconcile_class_ivars_locked(Class cls, uint32_t depth);

static const void *g_loaded_imgs[32];
static uint32_t g_nloaded_imgs = 0u;

extern id objc_msgSend(id self, SEL sel);
static void cache_flush_locked(void) { ios18_memset(g_cache, 0, sizeof(g_cache)); }

static inline uint64_t objc_strip_u64(uint64_t v) { return v & 0x0000007fffffffffull; }
static inline Class objc_strip_cls(Class c) { return (Class)(size_t)objc_strip_u64((uint64_t)(size_t)c); }
static inline const void *objc_strip_ptr(const void *p) { return (const void *)(size_t)objc_strip_u64((uint64_t)(size_t)p); }

static struct objc_class_ro *cls_ro(Class cls) {
	cls = objc_strip_cls(cls);
	return cls ? (struct objc_class_ro *)(objc_strip_u64(cls->bits) & ~7ull) : (struct objc_class_ro *)0;
}
static uint32_t sel_hash(Class cls, const char *sel) {
	uint64_t h = ((uint64_t)(size_t)cls >> 3) ^ ((uint64_t)(size_t)sel >> 2);
	h ^= h >> 16; return (uint32_t)(h & (OBJC_CACHE_SIZE - 1u));
}

const char *sel_getName(SEL s) { return s ? s : ""; }
static SEL sel_register_locked(const char *name) {
	if (!name) return (SEL)0;
	for (uint32_t i = 0u; i < g_nsels; i++) if (ios18_strcmp(g_sels[i], name) == 0) return g_sels[i];
	if (g_nsels < MAX_OBJC_SELS) {
		size_t l = ios18_strlen(name) + 1u;
		char *cp = (char *)ios18_malloc(l);
		if (cp) { ios18_memcpy(cp, name, l); g_sels[g_nsels++] = cp; return cp; }
	}
	return name;
}
SEL sel_registerName(const char *name) {
	os_unfair_lock_lock(&g_objc_lock);
	SEL s = sel_register_locked(name);
	os_unfair_lock_unlock(&g_objc_lock);
	return s;
}

static void add_method_list_locked(Class cls, const struct objc_method_list *ml) {
	cls = objc_strip_cls(cls);
	ml = (const struct objc_method_list *)objc_strip_ptr(ml);
	if (!cls || !ml || ml->count == 0u || ml->count >= 1024u) return;
	uint32_t is_rel = (ml->entsize_and_flags & 0x80000000u) != 0u;
	uint32_t esz = ml->entsize_and_flags & 0x0000ffffu;
	const uint8_t *base = (const uint8_t *)(ml + 1);
	for (uint32_t i = 0u; i < ml->count && g_ndynmeth < MAX_OBJC_DYNMETH; i++) {
		const char *mname = (const char *)0; IMP mimp = (IMP)0;
		if (is_rel) {
			const struct objc_method_rel *mr = (const struct objc_method_rel *)(base + i * (esz ? esz : 12u));
			mname = (const char *)objc_strip_ptr(*(const char **)((const uint8_t *)&mr->name_off + mr->name_off));
			mimp = (IMP)objc_strip_ptr((const void *)((const uint8_t *)&mr->imp_off + mr->imp_off));
		} else {
			const struct objc_method_abs *ma = (const struct objc_method_abs *)(base + i * (esz ? esz : 24u));
			mname = (const char *)objc_strip_ptr(ma->name); mimp = (IMP)objc_strip_ptr(ma->imp);
		}
		if (mname && mimp) {
			g_dynmeth[g_ndynmeth].cls = cls;
			g_dynmeth[g_ndynmeth].sel = sel_register_locked(mname);
			g_dynmeth[g_ndynmeth].imp = mimp;
			g_ndynmeth++;
		}
	}
	cache_flush_locked();
}

static IMP lookup_method_exact_locked(Class cls, const char *sel_name) {
	cls = objc_strip_cls(cls);
	for (int i = (int)g_ndynmeth - 1; i >= 0; i--) {
		if (g_dynmeth[i].cls == cls && ios18_strcmp(g_dynmeth[i].sel, sel_name) == 0) return g_dynmeth[i].imp;
	}
	struct objc_class_ro *ro = cls_ro(cls);
	const struct objc_method_list *ml = ro ? (const struct objc_method_list *)objc_strip_ptr(ro->base_methods) : (const struct objc_method_list *)0;
	if (ml && ml->count > 0u && ml->count < 1024u) {
		uint32_t is_rel = (ml->entsize_and_flags & 0x80000000u) != 0u;
		uint32_t esz = ml->entsize_and_flags & 0x0000ffffu;
		const uint8_t *base = (const uint8_t *)(ml + 1);
		for (uint32_t i = 0u; i < ml->count; i++) {
			const char *mname = (const char *)0; IMP mimp = (IMP)0;
			if (is_rel) {
				const struct objc_method_rel *mr = (const struct objc_method_rel *)(base + i * (esz ? esz : 12u));
				mname = (const char *)objc_strip_ptr(*(const char **)((const uint8_t *)&mr->name_off + mr->name_off));
				mimp = (IMP)objc_strip_ptr((const void *)((const uint8_t *)&mr->imp_off + mr->imp_off));
			} else {
				const struct objc_method_abs *ma = (const struct objc_method_abs *)(base + i * (esz ? esz : 24u));
				mname = (const char *)objc_strip_ptr(ma->name); mimp = (IMP)objc_strip_ptr(ma->imp);
			}
			if (mname && (mname == sel_name || ios18_strcmp(mname, sel_name) == 0)) return mimp;
		}
	}
	return (IMP)0;
}

static void objc_register_class_locked(Class cls) {
	cls = objc_strip_cls(cls);
	if (!cls) return;
	for (uint32_t i = 0u; i < g_nclasses; i++) if (g_classes[i] == cls) return;
	if (g_nclasses < MAX_OBJC_CLASSES) g_classes[g_nclasses++] = cls;
}

struct mh64 { uint32_t magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, reserved; };
struct lc_hdr { uint32_t cmd, cmdsize; };
struct seg64_hdr { uint32_t cmd, cmdsize; char segname[16]; uint64_t vmaddr, vmsize, fileoff, filesize; uint32_t maxprot, initprot, nsects, flags; };
struct sect64_hdr { char sectname[16], segname[16]; uint64_t addr, size; uint32_t offset, align, reloff, nreloc, flags, r1, r2, r3; };

static void objc_scan_image_header(const void *mh_ptr) {
	const struct mh64 *mh = (const struct mh64 *)mh_ptr;
	if (!mh || mh->magic != 0xfeedfacfu || mh->ncmds > 256u) return;

	Class pending_loads[32];
	IMP pending_imps[32];
	uint32_t n_loads = 0u;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_nloaded_imgs; i++) {
		if (g_loaded_imgs[i] == mh_ptr) { os_unfair_lock_unlock(&g_objc_lock); return; }
	}
	if (g_nloaded_imgs < 32u) g_loaded_imgs[g_nloaded_imgs++] = mh_ptr;

	uint64_t slide = 0ull;
	const uint8_t *p = (const uint8_t *)(mh + 1);
	for (uint32_t c = 0u; c < mh->ncmds; c++) {
		const struct lc_hdr *lc = (const struct lc_hdr *)p;
		if (lc->cmdsize < 8u) break;
		if (lc->cmd == 0x19u && lc->cmdsize >= sizeof(struct seg64_hdr)) {
			const struct seg64_hdr *sg = (const struct seg64_hdr *)p;
			if (sg->fileoff == 0ull && sg->filesize > 0ull) { slide = (uint64_t)(size_t)mh - sg->vmaddr; break; }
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
				if (ios18_strncmp(sc[s].segname, "__DATA", 6) == 0 && ios18_strncmp(sc[s].sectname, "__objc_classlist", 16) == 0) {
					const Class *list = (const Class *)(size_t)(sc[s].addr + slide);
					uint32_t cnt = (uint32_t)(sc[s].size / 8u);
					for (uint32_t i = 0u; i < cnt; i++) {
						Class c = objc_strip_cls(list[i]);
						if (!c) continue;
						objc_register_class_locked(c);
						(void)reconcile_class_ivars_locked(c, 0u);
						IMP limp = lookup_method_exact_locked(objc_strip_cls(c->isa), "load");
						if (limp && n_loads < 32u) { pending_loads[n_loads] = c; pending_imps[n_loads] = limp; n_loads++; }
					}
				}
			}
		}
		p += lc->cmdsize;
	}
	/* Merge __objc_catlist categories after classes are registered */
	p = (const uint8_t *)(mh + 1);
	for (uint32_t c = 0u; c < mh->ncmds; c++) {
		const struct lc_hdr *lc = (const struct lc_hdr *)p;
		if (lc->cmdsize < 8u) break;
		if (lc->cmd == 0x19u && lc->cmdsize >= sizeof(struct seg64_hdr)) {
			const struct seg64_hdr *sg = (const struct seg64_hdr *)p;
			const struct sect64_hdr *sc = (const struct sect64_hdr *)(sg + 1);
			for (uint32_t s = 0u; s < sg->nsects; s++) {
				if (ios18_strncmp(sc[s].segname, "__DATA", 6) == 0 && ios18_strncmp(sc[s].sectname, "__objc_catlist", 14) == 0) {
					struct objc_category *const *list = (struct objc_category *const *)(size_t)(sc[s].addr + slide);
					uint32_t cnt = (uint32_t)(sc[s].size / 8u);
					for (uint32_t i = 0u; i < cnt; i++) {
						struct objc_category *cat = list[i];
						if (!cat || !cat->cls) continue;
						add_method_list_locked(cat->cls, cat->instance_methods);
						add_method_list_locked(cat->cls->isa, cat->class_methods);
						if (cat->class_methods) {
							IMP climp = lookup_method_exact_locked(cat->cls->isa, "load");
							if (climp && n_loads < 32u) {
								int dup = 0;
								for (uint32_t k = 0u; k < n_loads; k++) if (pending_imps[k] == climp) { dup = 1; break; }
								if (!dup) { pending_loads[n_loads] = cat->cls; pending_imps[n_loads] = climp; n_loads++; }
							}
						}
					}
				}
			}
		}
		p += lc->cmdsize;
	}
	cache_flush_locked();
	os_unfair_lock_unlock(&g_objc_lock);

	for (uint32_t i = 0u; i < n_loads; i++) {
		SEL lsel = sel_registerName("load");
		void (*lfn)(Class, SEL) = (void (*)(Class, SEL))pending_imps[i];
		if (lfn) lfn(pending_loads[i], lsel);
	}
}

static void objc_scan_all_images(void) {
	uint32_t n = ios18_dyld_image_count();
	for (uint32_t i = 0u; i < n; i++) objc_scan_image_header(ios18_dyld_get_image_header(i));
}

/* Side-table ARC + zeroing weak references (O(1) open-addressing hash + backward-shift delete) */
static uint32_t rc_hash(id obj) {
	uint64_t x = (uint64_t)(size_t)obj >> 4;
	x ^= x >> 16;
	x *= 0x9e3779b1ull;
	return (uint32_t)(x & (MAX_RC_ENTRIES - 1u));
}
static int rc_find_locked(id obj) {
	uint32_t h = rc_hash(obj);
	for (uint32_t p = 0u; p < MAX_RC_ENTRIES; p++) {
		uint32_t idx = (h + p) & (MAX_RC_ENTRIES - 1u);
		id cur = g_rc[idx].obj;
		if (cur == obj) return (int)idx;
		if (cur == (id)0) return -1;
	}
	return -1;
}
static void rc_erase_locked(uint32_t idx) {
	g_rc[idx].obj = (id)0; g_rc[idx].count = 0; g_rc[idx].deallocating = 0u;
	uint32_t hole = idx;
	for (uint32_t step = 1u; step < MAX_RC_ENTRIES; step++) {
		uint32_t cur = (idx + step) & (MAX_RC_ENTRIES - 1u);
		if (g_rc[cur].obj == (id)0) break;
		uint32_t want = rc_hash(g_rc[cur].obj);
		if (((hole - want) & (MAX_RC_ENTRIES - 1u)) < ((cur - want) & (MAX_RC_ENTRIES - 1u))) {
			g_rc[hole] = g_rc[cur];
			g_rc[cur].obj = (id)0; g_rc[cur].count = 0; g_rc[cur].deallocating = 0u;
			hole = cur;
		}
	}
}
void objc_track_alloc(id obj) {
	if (!obj) return;
	os_unfair_lock_lock(&g_objc_lock);
	uint32_t h = rc_hash(obj);
	for (uint32_t p = 0u; p < MAX_RC_ENTRIES; p++) {
		uint32_t idx = (h + p) & (MAX_RC_ENTRIES - 1u);
		if (g_rc[idx].obj == (id)0 || g_rc[idx].obj == obj) {
			g_rc[idx].obj = obj; g_rc[idx].count = 1; g_rc[idx].deallocating = 0u; break;
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
}
id objc_retain(id obj) {
	if (!obj) return (id)0;
	os_unfair_lock_lock(&g_objc_lock);
	int idx = rc_find_locked(obj);
	if (idx >= 0 && !g_rc[idx].deallocating) g_rc[idx].count++;
	os_unfair_lock_unlock(&g_objc_lock);
	return obj;
}
size_t objc_get_retain_count(id obj) {
	if (!obj) return 0ul;
	size_t rc = 1ul;
	os_unfair_lock_lock(&g_objc_lock);
	int idx = rc_find_locked(obj);
	if (idx >= 0) rc = (g_rc[idx].count > 0) ? (size_t)g_rc[idx].count : 0ul;
	os_unfair_lock_unlock(&g_objc_lock);
	return rc;
}
void objc_release(id obj) {
	if (!obj) return;
	int do_dealloc = 0;
	os_unfair_lock_lock(&g_objc_lock);
	int idx = rc_find_locked(obj);
	if (idx >= 0 && !g_rc[idx].deallocating) {
		if (--g_rc[idx].count <= 0) {
			g_rc[idx].deallocating = 1u;
			if (g_nweak_active > 0u) {
				for (uint32_t w = 0u; w < MAX_WEAK_ENTRIES; w++) {
					if (g_weak[w].target == obj) {
						if (g_weak[w].loc) *g_weak[w].loc = (id)0;
						g_weak[w].loc = (id *)0; g_weak[w].target = (id)0;
						if (g_nweak_active > 0u) g_nweak_active--;
					}
				}
			}
			do_dealloc = 1;
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	if (do_dealloc) {
		SEL dsel = sel_registerName("dealloc");
		(void)objc_msgSend(obj, dsel);
		id assoc_rel[32]; uint32_t nrel = 0u;
		os_unfair_lock_lock(&g_objc_lock);
		int idx2 = rc_find_locked(obj);
		if (idx2 >= 0) rc_erase_locked((uint32_t)idx2);
		if (g_nassoc_active > 0u) {
			for (uint32_t a = 0u; a < MAX_ASSOC_ENTS; a++) {
				if (g_assoc[a].obj == obj) {
					uint32_t pol = g_assoc[a].policy;
					id av = g_assoc[a].val;
					g_assoc[a].obj = (id)0; g_assoc[a].key = (const void *)0; g_assoc[a].val = (id)0; g_assoc[a].policy = 0u;
					if (g_nassoc_active > 0u) g_nassoc_active--;
					if (av && (pol == 1u || pol == 769u || pol == 3u || pol == 771u) && nrel < 32u) assoc_rel[nrel++] = av;
				}
			}
		}
		os_unfair_lock_unlock(&g_objc_lock);
		for (uint32_t r = 0u; r < nrel; r++) objc_release(assoc_rel[r]);
		/* Free only after clearing side-table slots so another core cannot reuse obj mid-teardown. */
		ios18_free(obj);
	}
}
void *objc_autoreleasePoolPush(void) { return (void *)(size_t)cur_pool()->top; }
void objc_autoreleasePoolPop(void *token) {
	struct pool_state *ps = cur_pool();
	uint32_t mark = (uint32_t)(size_t)token;
	while (ps->top > mark) {
		id o = ps->items[--ps->top];
		ps->items[ps->top] = (id)0;
		objc_release(o);
	}
}
id objc_autorelease(id obj) {
	if (!obj) return (id)0;
	struct pool_state *ps = cur_pool();
	if (ps->top < MAX_POOL_ITEMS) ps->items[ps->top++] = obj;
	return obj;
}
id objc_retainAutorelease(id obj) { return objc_autorelease(objc_retain(obj)); }
id objc_retainAutoreleaseReturnValue(id obj) { return objc_autorelease(objc_retain(obj)); }
id objc_retainAutoreleasedReturnValue(id obj) { return objc_retain(obj); }
id objc_autoreleaseReturnValue(id obj) { return objc_autorelease(obj); }
id objc_claimAutoreleasedReturnValue(id obj) { return objc_retain(obj); }
id objc_unsafeClaimAutoreleasedReturnValue(id obj) { return obj; }
id objc_retainBlock(id blk) { return (id)_Block_copy(blk); }
void objc_storeStrong(id *loc, id obj) {
	id old = *loc;
	if (old == obj) return;
	*loc = objc_retain(obj);
	objc_release(old);
}
id objc_storeWeak(id *loc, id obj) {
	if (!loc) return (id)0;
	os_unfair_lock_lock(&g_objc_lock);
	if (g_nweak_active > 0u) {
		for (uint32_t w = 0u; w < MAX_WEAK_ENTRIES; w++) {
			if (g_weak[w].loc == loc) {
				g_weak[w].loc = (id *)0; g_weak[w].target = (id)0;
				if (g_nweak_active > 0u) g_nweak_active--;
			}
		}
	}
	if (obj) {
		for (uint32_t w = 0u; w < MAX_WEAK_ENTRIES; w++) {
			if (!g_weak[w].loc) { g_weak[w].loc = loc; g_weak[w].target = obj; g_nweak_active++; break; }
		}
	}
	*loc = obj;
	os_unfair_lock_unlock(&g_objc_lock);
	return obj;
}
id objc_initWeak(id *loc, id obj) { *loc = (id)0; return objc_storeWeak(loc, obj); }
id objc_loadWeakRetained(id *loc) {
	if (!loc) return (id)0;
	os_unfair_lock_lock(&g_objc_lock);
	id o = *loc;
	if (o) {
		int idx = rc_find_locked(o);
		if (idx >= 0) { if (g_rc[idx].deallocating) o = (id)0; else g_rc[idx].count++; }
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return o;
}
void objc_destroyWeak(id *loc) { (void)objc_storeWeak(loc, (id)0); }
void objc_copyWeak(id *dst, id *src) {
	id o = objc_loadWeakRetained(src);
	(void)objc_initWeak(dst, o);
	objc_release(o);
}
void objc_moveWeak(id *dst, id *src) { (void)objc_initWeak(dst, *src); objc_destroyWeak(src); }
int objc_sync_enter(id obj) {
	uint32_t s = (uint32_t)(((uint64_t)(size_t)obj >> 4) & 15u);
	struct sync_stripe *st = &g_sync_stripes[s];
	uint64_t tid = ios18_pthread_self(); if (!tid) tid = 1ull;
	for (;;) {
		os_unfair_lock_lock(&st->guard);
		if (st->depth == 0u || st->owner == tid) {
			st->owner = tid; st->depth++;
			os_unfair_lock_unlock(&st->guard);
			return 0;
		}
		os_unfair_lock_unlock(&st->guard);
		(void)ios18_sched_yield();
	}
}
int objc_sync_exit(id obj) {
	uint32_t s = (uint32_t)(((uint64_t)(size_t)obj >> 4) & 15u);
	struct sync_stripe *st = &g_sync_stripes[s];
	os_unfair_lock_lock(&st->guard);
	if (st->depth > 0u) { st->depth--; if (st->depth == 0u) st->owner = 0ull; }
	os_unfair_lock_unlock(&st->guard);
	return 0;
}
static os_unfair_lock g_prop_lock = { 0u };
static IMP lookup_imp_on_class(Class start_cls, const char *sel_name);
id objc_loadWeak(id *loc) { return objc_autorelease(objc_loadWeakRetained(loc)); }
id objc_getProperty(id self, SEL cmd, long offset, signed char atomic) {
	(void)cmd;
	id *slot = (id *)((uint8_t *)self + offset);
	if (!atomic) return objc_retainAutorelease(*slot);
	os_unfair_lock_lock(&g_prop_lock);
	id val = objc_retain(*slot);
	os_unfair_lock_unlock(&g_prop_lock);
	return objc_autorelease(val);
}
void objc_setProperty_nonatomic(id self, SEL cmd, id val, long offset) {
	(void)cmd; objc_storeStrong((id *)((uint8_t *)self + offset), val);
}
void objc_setProperty_nonatomic_copy(id self, SEL cmd, id val, long offset) {
	(void)cmd;
	if (val && lookup_imp_on_class(val->isa, sel_registerName("copy"))) {
		id cp = objc_msgSend(val, sel_registerName("copy"));
		objc_storeStrong((id *)((uint8_t *)self + offset), cp);
		objc_release(cp);
	} else {
		objc_storeStrong((id *)((uint8_t *)self + offset), val);
	}
}
void objc_setProperty_atomic(id self, SEL cmd, id val, long offset) {
	(void)cmd;
	id *slot = (id *)((uint8_t *)self + offset);
	id nval = objc_retain(val);
	os_unfair_lock_lock(&g_prop_lock);
	id old = *slot; *slot = nval;
	os_unfair_lock_unlock(&g_prop_lock);
	objc_release(old);
}
void objc_setProperty_atomic_copy(id self, SEL cmd, id val, long offset) {
	(void)cmd;
	id cp = (val && lookup_imp_on_class(val->isa, sel_registerName("copy"))) ? objc_msgSend(val, sel_registerName("copy")) : objc_retain(val);
	id *slot = (id *)((uint8_t *)self + offset);
	os_unfair_lock_lock(&g_prop_lock);
	id old = *slot; *slot = cp;
	os_unfair_lock_unlock(&g_prop_lock);
	objc_release(old);
}
void objc_copyStruct(void *dst, const void *src, long size, signed char atomic, signed char has_strong) {
	(void)atomic; (void)has_strong; if (dst && src && size > 0) ios18_memcpy(dst, src, (size_t)size);
}

static void *blk_ret_wrap(void *o) { return (void *)objc_retain((id)o); }
static void  blk_rel_wrap(void *o) { objc_release((id)o); }

extern void  a64_eh_register_objc(int (*matcher)(void *exc, const void *ehtype_ptr), void (*uncaught)(void *exc));
static int   objc_eh_match_cb(void *exc, const void *ehtype_ptr);
static void  objc_eh_uncaught_cb(void *exc);

__attribute__((constructor)) static void libobjc64_init(void) {
	(void)ios18_pthread_key_create(&g_pool_key, free_pool_state);
	ios18_register_objc_retain_release(blk_ret_wrap, blk_rel_wrap);
	a64_eh_register_objc(objc_eh_match_cb, objc_eh_uncaught_cb);
	ios18_objc_register_image_notifier(objc_scan_image_header);
	objc_scan_all_images();
}

uint32_t objc_class_count(void) { return g_nclasses; }
Class objc_getClass(const char *name) {
	if (!name) return (Class)0;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		struct objc_class_ro *ro = cls_ro(g_classes[i]);
		if (ro && ro->name && ios18_strcmp(ro->name, name) == 0) { Class r = g_classes[i]; os_unfair_lock_unlock(&g_objc_lock); return r; }
	}
	os_unfair_lock_unlock(&g_objc_lock);
	objc_scan_all_images();
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		struct objc_class_ro *ro = cls_ro(g_classes[i]);
		if (ro && ro->name && ios18_strcmp(ro->name, name) == 0) { Class r = g_classes[i]; os_unfair_lock_unlock(&g_objc_lock); return r; }
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return (Class)0;
}
Class object_getClass(id obj) { return obj ? objc_strip_cls(obj->isa) : (Class)0; }
Class object_setClass(id obj, Class cls) { if (!obj) return (Class)0; Class old = objc_strip_cls(obj->isa); obj->isa = objc_strip_cls(cls); return old; }
Class objc_getMetaClass(const char *name) { Class c = objc_getClass(name); return c ? objc_strip_cls(c->isa) : (Class)0; }
const char *class_getName(Class cls) { struct objc_class_ro *ro = cls_ro(cls); return (ro && ro->name) ? (const char *)objc_strip_ptr(ro->name) : ""; }
Class class_getSuperclass(Class cls) { cls = objc_strip_cls(cls); return cls ? objc_strip_cls(cls->superclass) : (Class)0; }
static size_t reconcile_class_ivars_locked(Class cls, uint32_t depth) {
	cls = objc_strip_cls(cls);
	if (!cls || depth > 32u) return 0ul;
	struct objc_class_ro *ro = cls_ro(cls);
	if (!ro) return 8ul;
	if (ro->flags & 1u) return (size_t)ro->instance_size;
	for (uint32_t i = 0u; i < g_nreconciled; i++) {
		if (g_reconciled[i].cls == cls) return g_reconciled[i].inst_size;
	}
	size_t own_start = (size_t)ro->instance_start;
	size_t own_sz = (size_t)ro->instance_size;
	size_t real_sz = own_sz ? own_sz : 8ul;
	uint32_t slid = 0u;
	Class sup = objc_strip_cls(cls->superclass);
	if (sup) {
		size_t sup_sz = reconcile_class_ivars_locked(sup, depth + 1u);
		if (own_start < sup_sz) {
			size_t max_align = 1ul;
			const struct objc_ivar_list_raw *il = (const struct objc_ivar_list_raw *)objc_strip_ptr(ro->ivars);
			if (il && il->count > 0u && il->count <= 128u && il->entsize >= 24u) {
				const uint8_t *base = (const uint8_t *)(il + 1);
				for (uint32_t i = 0u; i < il->count; i++) {
					const struct objc_ivar_raw *iv = (const struct objc_ivar_raw *)(base + i * il->entsize);
					size_t al = 1ul << (iv->align_raw & 15u);
					if (al > max_align && al <= 16ul) max_align = al;
				}
			}
			size_t new_start = (sup_sz + max_align - 1ul) & ~(max_align - 1ul);
			size_t delta = new_start - own_start;
			if (il && il->count > 0u && il->count <= 128u && il->entsize >= 24u && delta > 0ul) {
				const uint8_t *base = (const uint8_t *)(il + 1);
				for (uint32_t i = 0u; i < il->count; i++) {
					const struct objc_ivar_raw *iv = (const struct objc_ivar_raw *)(base + i * il->entsize);
					int32_t *offp = (int32_t *)objc_strip_ptr(iv->offset);
					if (offp) *offp += (int32_t)delta;
				}
				slid = 1u;
			}
			size_t extra = (own_sz > own_start) ? (own_sz - own_start) : 0ul;
			real_sz = new_start + extra;
		}
	}
	if (g_nreconciled < MAX_OBJC_CLASSES) {
		g_reconciled[g_nreconciled].cls = cls;
		g_reconciled[g_nreconciled].inst_size = real_sz;
		g_reconciled[g_nreconciled].ivars_slid = slid;
		g_nreconciled++;
	}
	return real_sz;
}
size_t class_getInstanceSize(Class cls) {
	if (!cls) return 0ul;
	os_unfair_lock_lock(&g_objc_lock);
	size_t sz = reconcile_class_ivars_locked(cls, 0u);
	os_unfair_lock_unlock(&g_objc_lock);
	return sz;
}
void objc_enumerationMutation(id obj) { (void)obj; }

void objc_setAssociatedObject(id obj, const void *key, id val, uint32_t policy) {
	if (!obj || !key) return;
	int is_retain = (policy == 1u || policy == 769u);
	int is_copy = (policy == 3u || policy == 771u);
	id stored = val;
	if (val && is_copy) {
		SEL csel = sel_registerName("copy");
		if (lookup_imp_on_class(val->isa, csel)) stored = objc_msgSend(val, csel);
		else stored = objc_retain(val);
	} else if (val && is_retain) {
		stored = objc_retain(val);
	}
	id old = (id)0; uint32_t old_pol = 0u;
	os_unfair_lock_lock(&g_objc_lock);
	int slot = -1;
	for (uint32_t i = 0u; i < MAX_ASSOC_ENTS; i++) {
		if (g_assoc[i].obj == obj && g_assoc[i].key == key) { old = g_assoc[i].val; old_pol = g_assoc[i].policy; slot = (int)i; break; }
		if (!g_assoc[i].obj && slot < 0) slot = (int)i;
	}
	if (slot >= 0) {
		int was_used = (g_assoc[slot].obj != (id)0);
		if (val) {
			g_assoc[slot].obj = obj; g_assoc[slot].key = key; g_assoc[slot].val = stored; g_assoc[slot].policy = policy;
			if (!was_used) g_nassoc_active++;
		} else {
			g_assoc[slot].obj = (id)0; g_assoc[slot].key = (const void *)0; g_assoc[slot].val = (id)0; g_assoc[slot].policy = 0u;
			if (was_used && g_nassoc_active > 0u) g_nassoc_active--;
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	if (old && (old_pol == 1u || old_pol == 769u || old_pol == 3u || old_pol == 771u)) objc_release(old);
}
id objc_getAssociatedObject(id obj, const void *key) {
	if (!obj || !key) return (id)0;
	os_unfair_lock_lock(&g_objc_lock);
	if (g_nassoc_active > 0u) {
		for (uint32_t i = 0u; i < MAX_ASSOC_ENTS; i++) {
			if (g_assoc[i].obj == obj && g_assoc[i].key == key) { id v = g_assoc[i].val; os_unfair_lock_unlock(&g_objc_lock); return v; }
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return (id)0;
}
void objc_removeAssociatedObjects(id obj) {
	if (!obj) return;
	id rel[32]; uint32_t nrel = 0u;
	os_unfair_lock_lock(&g_objc_lock);
	if (g_nassoc_active > 0u) {
		for (uint32_t a = 0u; a < MAX_ASSOC_ENTS; a++) {
			if (g_assoc[a].obj == obj) {
				uint32_t pol = g_assoc[a].policy;
				id av = g_assoc[a].val;
				g_assoc[a].obj = (id)0; g_assoc[a].key = (const void *)0; g_assoc[a].val = (id)0; g_assoc[a].policy = 0u;
				if (g_nassoc_active > 0u) g_nassoc_active--;
				if (av && (pol == 1u || pol == 769u || pol == 3u || pol == 771u) && nrel < 32u) rel[nrel++] = av;
			}
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	for (uint32_t r = 0u; r < nrel; r++) objc_release(rel[r]);
}
static void maybe_call_initialize(Class cls) {
	cls = objc_strip_cls(cls);
	if (!cls) return;
	struct objc_class_ro *ro = cls_ro(cls);
	if (!ro || (ro->flags & 1u)) return; /* skip metaclass recursion */
	uint64_t me = ios18_pthread_self(); if (!me) me = 1ull;
	for (;;) {
		os_unfair_lock_lock(&g_objc_lock);
		int idx = -1;
		for (uint32_t i = 0u; i < g_ninited_cls; i++) {
			if (g_inited_cls[i].cls == cls) { idx = (int)i; break; }
		}
		if (idx >= 0) {
			uint32_t st = g_inited_cls[idx].state;
			uint64_t ow = g_inited_cls[idx].owner_tid;
			os_unfair_lock_unlock(&g_objc_lock);
			if (st == 2u || ow == me) return;
			(void)ios18_sched_yield();
			continue;
		}
		if (g_ninited_cls >= MAX_OBJC_CLASSES) { os_unfair_lock_unlock(&g_objc_lock); return; }
		uint32_t slot = g_ninited_cls++;
		g_inited_cls[slot].cls = cls;
		g_inited_cls[slot].state = 1u;
		g_inited_cls[slot].owner_tid = me;
		IMP iimp = lookup_method_exact_locked(cls->isa, "initialize");
		os_unfair_lock_unlock(&g_objc_lock);
		if (iimp) {
			SEL isel = sel_registerName("initialize");
			void (*ifn)(Class, SEL) = (void (*)(Class, SEL))iimp;
			ifn(cls, isel);
		}
		os_unfair_lock_lock(&g_objc_lock);
		g_inited_cls[slot].state = 2u;
		g_inited_cls[slot].owner_tid = 0ull;
		os_unfair_lock_unlock(&g_objc_lock);
		return;
	}
}

static IMP lookup_imp_on_class(Class start_cls, const char *sel_name) {
	start_cls = objc_strip_cls(start_cls);
	if (!start_cls || !sel_name) return (IMP)0;
	os_unfair_lock_lock(&g_objc_lock);
	uint32_t slot = sel_hash(start_cls, sel_name);
	if (g_cache[slot].cls == start_cls && g_cache[slot].sel == sel_name) {
		IMP hit = g_cache[slot].imp; os_unfair_lock_unlock(&g_objc_lock); return hit;
	}
	for (Class cur = start_cls; cur; cur = objc_strip_cls(cur->superclass)) {
		IMP found = lookup_method_exact_locked(cur, sel_name);
		if (found) {
			g_cache[slot].cls = start_cls; g_cache[slot].sel = sel_name; g_cache[slot].imp = found;
			os_unfair_lock_unlock(&g_objc_lock); return found;
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return (IMP)0;
}

static volatile uint32_t g_resolving_depth = 0u;
static IMP g_slow_fwd_tramp = (IMP)0;
void objc_set_slow_fwd_tramp(IMP tramp) { g_slow_fwd_tramp = tramp; }
struct objc_dispatch_res { IMP imp; id target; };

struct objc_dispatch_res objc_lookup_imp_ex(id self, SEL sel) {
	struct objc_dispatch_res out = { (IMP)0, self };
	if (!self || !sel) return out;
	Class s_isa = objc_strip_cls(self->isa);
	struct objc_class_ro *iro = cls_ro(s_isa);
	int is_meta = (iro && (iro->flags & 1u));
	if (is_meta && ios18_strcmp(sel, "load") != 0 && ios18_strcmp(sel, "initialize") != 0)
		maybe_call_initialize((Class)self);
	IMP found = lookup_imp_on_class(s_isa, sel);
	if (found) { out.imp = found; return out; }
	if (!is_meta && ios18_strcmp(sel, "resolveInstanceMethod:") != 0 &&
	    ios18_strcmp(sel, "resolveClassMethod:") != 0 &&
	    ios18_strcmp(sel, "forwardingTargetForSelector:") != 0 &&
	    __atomic_load_n(&g_resolving_depth, __ATOMIC_ACQUIRE) == 0u) {
		IMP res = lookup_imp_on_class(objc_strip_cls(s_isa->isa), "resolveInstanceMethod:");
		if (res) {
			__atomic_fetch_add(&g_resolving_depth, 1u, __ATOMIC_ACQ_REL);
			signed char (*rfn)(Class, SEL, SEL) = (signed char (*)(Class, SEL, SEL))res;
			(void)rfn(s_isa, sel_registerName("resolveInstanceMethod:"), sel);
			__atomic_fetch_sub(&g_resolving_depth, 1u, __ATOMIC_ACQ_REL);
			found = lookup_imp_on_class(s_isa, sel);
			if (found) { out.imp = found; return out; }
		}
		/* Fast forwarding: -[self forwardingTargetForSelector:sel] */
		IMP fwd_imp = lookup_imp_on_class(s_isa, "forwardingTargetForSelector:");
		if (fwd_imp) {
			__atomic_fetch_add(&g_resolving_depth, 1u, __ATOMIC_ACQ_REL);
			id (*ffn)(id, SEL, SEL) = (id (*)(id, SEL, SEL))fwd_imp;
			id target = ffn(self, sel_registerName("forwardingTargetForSelector:"), sel);
			__atomic_fetch_sub(&g_resolving_depth, 1u, __ATOMIC_ACQ_REL);
			if (target && target != self) {
				IMP timp = lookup_imp_on_class(objc_strip_cls(target->isa), sel);
				if (timp) { out.imp = timp; out.target = target; return out; }
			}
		}
		/* Slow forwarding: methodSignatureForSelector: + forwardInvocation: via NSInvocation */
		if (g_slow_fwd_tramp &&
		    ios18_strcmp(sel, "methodSignatureForSelector:") != 0 &&
		    ios18_strcmp(sel, "forwardInvocation:") != 0 &&
		    ios18_strcmp(sel, "doesNotRecognizeSelector:") != 0 &&
		    lookup_imp_on_class(s_isa, "methodSignatureForSelector:") &&
		    lookup_imp_on_class(s_isa, "forwardInvocation:")) {
			out.imp = g_slow_fwd_tramp;
			out.target = self;
			return out;
		}
	} else if (is_meta && ios18_strcmp(sel, "resolveClassMethod:") != 0 &&
	           ios18_strcmp(sel, "resolveInstanceMethod:") != 0 &&
	           __atomic_load_n(&g_resolving_depth, __ATOMIC_ACQUIRE) == 0u) {
		IMP res = lookup_imp_on_class(s_isa, "resolveClassMethod:");
		if (res) {
			__atomic_fetch_add(&g_resolving_depth, 1u, __ATOMIC_ACQ_REL);
			signed char (*rfn)(Class, SEL, SEL) = (signed char (*)(Class, SEL, SEL))res;
			(void)rfn((Class)self, sel_registerName("resolveClassMethod:"), sel);
			__atomic_fetch_sub(&g_resolving_depth, 1u, __ATOMIC_ACQ_REL);
			found = lookup_imp_on_class(s_isa, sel);
		}
	}
	out.imp = found;
	return out;
}
IMP objc_lookup_imp(id self, SEL sel) {
	return objc_lookup_imp_ex(self, sel).imp;
}
IMP class_getMethodImplementation(Class cls, SEL sel) { return lookup_imp_on_class(cls, sel); }
IMP objc_lookup_super_imp(struct objc_super *sup, SEL sel) {
	Class sc = sup ? objc_strip_cls(sup->super_class) : (Class)0;
	return (sc && objc_strip_cls(sc->superclass) && sel) ? lookup_imp_on_class(objc_strip_cls(sc->superclass), sel) : (IMP)0;
}
IMP objc_lookup_super1_imp(struct objc_super *sup, SEL sel) {
	Class sc = sup ? objc_strip_cls(sup->super_class) : (Class)0;
	return (sc && sel) ? lookup_imp_on_class(sc, sel) : (IMP)0;
}
int class_respondsToSelector(Class cls, SEL sel) { return lookup_imp_on_class(cls, sel) != (IMP)0; }
IMP class_replaceMethod(Class cls, SEL sel, IMP imp, const char *types) {
	(void)types; if (!cls || !sel || !imp) return (IMP)0;
	os_unfair_lock_lock(&g_objc_lock);
	IMP old = lookup_method_exact_locked(cls, sel);
	if (g_ndynmeth < MAX_OBJC_DYNMETH) {
		g_dynmeth[g_ndynmeth].cls = cls; g_dynmeth[g_ndynmeth].sel = sel_register_locked(sel);
		g_dynmeth[g_ndynmeth].imp = imp; g_ndynmeth++; cache_flush_locked();
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return old;
}
int class_addMethod(Class cls, SEL sel, IMP imp, const char *types) {
	(void)types; if (!cls || !sel || !imp) return 0;
	os_unfair_lock_lock(&g_objc_lock);
	if (lookup_method_exact_locked(cls, sel) != (IMP)0) {
		os_unfair_lock_unlock(&g_objc_lock);
		return 0;
	}
	if (g_ndynmeth >= MAX_OBJC_DYNMETH) { os_unfair_lock_unlock(&g_objc_lock); return 0; }
	g_dynmeth[g_ndynmeth].cls = cls; g_dynmeth[g_ndynmeth].sel = sel_register_locked(sel);
	g_dynmeth[g_ndynmeth].imp = imp; g_ndynmeth++;
	cache_flush_locked();
	os_unfair_lock_unlock(&g_objc_lock);
	return 1;
}
void MSHookMessageEx(Class cls, SEL sel, IMP imp, IMP *result) {
	if (!cls || !sel || !imp) { if (result) *result = (IMP)0; return; }
	os_unfair_lock_lock(&g_objc_lock);
	IMP orig = (IMP)0;
	for (Class c = cls; c && !orig; c = c->superclass) orig = lookup_method_exact_locked(c, sel);
	if (result) *result = orig;
	if (g_ndynmeth < MAX_OBJC_DYNMETH) {
		g_dynmeth[g_ndynmeth].cls = cls;
		g_dynmeth[g_ndynmeth].sel = sel_register_locked(sel);
		g_dynmeth[g_ndynmeth].imp = imp;
		g_ndynmeth++;
		cache_flush_locked();
	}
	os_unfair_lock_unlock(&g_objc_lock);
}
Class objc_allocateClassPair(Class super_cls, const char *name, size_t extra) {
	(void)extra;
	Class cls = (Class)ios18_malloc(sizeof(struct objc_class));
	Class meta = (Class)ios18_malloc(sizeof(struct objc_class));
	struct objc_class_ro *ro = (struct objc_class_ro *)ios18_malloc(sizeof(struct objc_class_ro));
	struct objc_class_ro *mro = (struct objc_class_ro *)ios18_malloc(sizeof(struct objc_class_ro));
	if (!cls || !meta || !ro || !mro) return (Class)0;
	ios18_memset(cls, 0, sizeof(*cls)); ios18_memset(meta, 0, sizeof(*meta));
	ios18_memset(ro, 0, sizeof(*ro)); ios18_memset(mro, 0, sizeof(*mro));
	size_t l = ios18_strlen(name) + 1u; char *nm = (char *)ios18_malloc(l);
	ios18_memcpy(nm, name, l);
	ro->name = nm; ro->instance_size = super_cls ? (uint32_t)class_getInstanceSize(super_cls) : 8u; ro->instance_start = ro->instance_size;
	mro->flags = 1u; mro->name = nm; mro->instance_size = 40u;
	cls->isa = meta; cls->superclass = super_cls; cls->bits = (uint64_t)(size_t)ro;
	meta->isa = super_cls ? super_cls->isa : meta; meta->superclass = super_cls ? super_cls->isa : (Class)0; meta->bits = (uint64_t)(size_t)mro;
	return cls;
}
void objc_registerClassPair(Class cls) {
	os_unfair_lock_lock(&g_objc_lock); objc_register_class_locked(cls); cache_flush_locked(); os_unfair_lock_unlock(&g_objc_lock);
}
void objc_disposeClassPair(Class cls) {
	if (!cls) return;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		if (g_classes[i] == cls) { g_classes[i] = g_classes[--g_nclasses]; break; }
	}
	cache_flush_locked();
	os_unfair_lock_unlock(&g_objc_lock);
}
int class_addIvar(Class cls, const char *name, size_t size, uint8_t alignment, const char *types) {
	if (!cls || !name || !name[0]) return 0;
	struct objc_class_ro *ro = cls_ro(cls);
	if (!ro) return 0;
	uint32_t align = (alignment < 8u) ? (1u << alignment) : 16u;
	uint32_t off = (ro->instance_size + align - 1u) & ~(align - 1u);
	struct objc_ivar_list_raw *old = (struct objc_ivar_list_raw *)ro->ivars;
	uint32_t cnt = old ? old->count : 0u;
	size_t esz = sizeof(struct objc_ivar_raw);
	size_t alloc_sz = sizeof(struct objc_ivar_list_raw) + (size_t)(cnt + 1u) * esz;
	struct objc_ivar_list_raw *nl = (struct objc_ivar_list_raw *)ios18_malloc(alloc_sz);
	if (!nl) return 0;
	nl->entsize = (uint32_t)esz; nl->count = cnt + 1u;
	if (old && cnt > 0u) ios18_memcpy((uint8_t *)(nl + 1), (const uint8_t *)(old + 1), (size_t)cnt * esz);
	int32_t *off_slot = (int32_t *)ios18_malloc(sizeof(int32_t));
	if (!off_slot) { ios18_free(nl); return 0; }
	*off_slot = (int32_t)off;
	size_t nlen = ios18_strlen(name) + 1ul; char *nm = (char *)ios18_malloc(nlen);
	if (nm) ios18_memcpy(nm, name, nlen);
	const char *ty = types ? types : "@"; size_t tlen = ios18_strlen(ty) + 1ul; char *tc = (char *)ios18_malloc(tlen);
	if (tc) ios18_memcpy(tc, ty, tlen);
	struct objc_ivar_raw *dst = (struct objc_ivar_raw *)((uint8_t *)(nl + 1) + (size_t)cnt * esz);
	dst->offset = off_slot; dst->name = nm; dst->type = tc; dst->align_raw = alignment; dst->size = (uint32_t)size;
	ro->ivars = nl;
	ro->instance_size = off + (uint32_t)size;
	return 1;
}
struct objc_protocol_raw { id isa; const char *mangledName; const void *protocols; };
struct objc_protocol_list_raw { uint64_t count; const struct objc_protocol_raw *list[1]; };

int class_addProtocol(Class cls, const void *proto) {
	if (!cls || !proto) return 0;
	struct objc_class_ro *ro = cls_ro(cls);
	if (!ro) return 0;
	const struct objc_protocol_list_raw *old = (const struct objc_protocol_list_raw *)ro->base_protocols;
	uint64_t cnt = (old && old->count <= 32ull) ? old->count : 0ull;
	struct objc_protocol_list_raw *nl = (struct objc_protocol_list_raw *)ios18_malloc(sizeof(uint64_t) + (size_t)(cnt + 1ull) * sizeof(void *));
	if (!nl) return 0;
	nl->count = cnt + 1ull;
	for (uint64_t i = 0ull; i < cnt; i++) nl->list[i] = old->list[i];
	nl->list[cnt] = (const struct objc_protocol_raw *)proto;
	ro->base_protocols = nl;
	return 1;
}

/* Block-backed IMP trampolines (16 slots, zero-frame AArch64 tail call) (#534) */
#define MAX_BLK_IMPS 16u
void *g_blk_imps[MAX_BLK_IMPS] = { (void *)0 };
extern void blk_imp_0(void);  extern void blk_imp_1(void);  extern void blk_imp_2(void);  extern void blk_imp_3(void);
extern void blk_imp_4(void);  extern void blk_imp_5(void);  extern void blk_imp_6(void);  extern void blk_imp_7(void);
extern void blk_imp_8(void);  extern void blk_imp_9(void);  extern void blk_imp_10(void); extern void blk_imp_11(void);
extern void blk_imp_12(void); extern void blk_imp_13(void); extern void blk_imp_14(void); extern void blk_imp_15(void);
static const IMP g_blk_imp_fns[MAX_BLK_IMPS] = {
	(IMP)blk_imp_0,  (IMP)blk_imp_1,  (IMP)blk_imp_2,  (IMP)blk_imp_3,
	(IMP)blk_imp_4,  (IMP)blk_imp_5,  (IMP)blk_imp_6,  (IMP)blk_imp_7,
	(IMP)blk_imp_8,  (IMP)blk_imp_9,  (IMP)blk_imp_10, (IMP)blk_imp_11,
	(IMP)blk_imp_12, (IMP)blk_imp_13, (IMP)blk_imp_14, (IMP)blk_imp_15
};
__asm__(
	".text\n"
	".macro DEF_BLK_IMP idx, off\n"
	".align 4\n"
	".globl _blk_imp_\\idx\n"
	"_blk_imp_\\idx:\n"
	"    adrp x16, _g_blk_imps@PAGE\n"
	"    add  x16, x16, _g_blk_imps@PAGEOFF\n"
	"    ldr  x16, [x16, #\\off]\n"
	"    mov  x1, x0\n"
	"    mov  x0, x16\n"
	"    ldr  x17, [x16, #16]\n"
	"    br   x17\n"
	".endm\n"
	"DEF_BLK_IMP 0, 0\n"   "DEF_BLK_IMP 1, 8\n"   "DEF_BLK_IMP 2, 16\n"  "DEF_BLK_IMP 3, 24\n"
	"DEF_BLK_IMP 4, 32\n"  "DEF_BLK_IMP 5, 40\n"  "DEF_BLK_IMP 6, 48\n"  "DEF_BLK_IMP 7, 56\n"
	"DEF_BLK_IMP 8, 64\n"  "DEF_BLK_IMP 9, 72\n"  "DEF_BLK_IMP 10, 80\n" "DEF_BLK_IMP 11, 88\n"
	"DEF_BLK_IMP 12, 96\n" "DEF_BLK_IMP 13, 104\n" "DEF_BLK_IMP 14, 112\n" "DEF_BLK_IMP 15, 120\n"
);
IMP imp_implementationWithBlock(id block) {
	if (!block) return (IMP)0;
	void *copied = _Block_copy((const void *)block);
	if (!copied) return (IMP)0;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < MAX_BLK_IMPS; i++) {
		if (!g_blk_imps[i]) { g_blk_imps[i] = copied; os_unfair_lock_unlock(&g_objc_lock); return g_blk_imp_fns[i]; }
	}
	os_unfair_lock_unlock(&g_objc_lock);
	_Block_release(copied);
	return (IMP)0;
}
id imp_getBlock(IMP anImp) {
	for (uint32_t i = 0u; i < MAX_BLK_IMPS; i++) if (g_blk_imp_fns[i] == anImp) return (id)g_blk_imps[i];
	return (id)0;
}
int imp_removeBlock(IMP anImp) {
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < MAX_BLK_IMPS; i++) {
		if (g_blk_imp_fns[i] == anImp && g_blk_imps[i]) {
			void *b = g_blk_imps[i]; g_blk_imps[i] = (void *)0;
			os_unfair_lock_unlock(&g_objc_lock);
			_Block_release(b); return 1;
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return 0;
}

/* Protocol, selector & class introspection (#528) */
const char *protocol_getName(const void *proto) {
	const struct objc_protocol_raw *p = (const struct objc_protocol_raw *)proto;
	return (p && p->mangledName) ? p->mangledName : "";
}
const void *objc_getProtocol(const char *name) {
	if (!name) return (const void *)0;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		for (Class c = g_classes[i]; c; c = c->superclass) {
			struct objc_class_ro *ro = cls_ro(c);
			const struct objc_protocol_list_raw *pl = ro ? (const struct objc_protocol_list_raw *)ro->base_protocols : (const struct objc_protocol_list_raw *)0;
			if (!pl || pl->count > 32ull) continue;
			for (uint64_t k = 0ull; k < pl->count; k++) {
				const struct objc_protocol_raw *pr = pl->list[k];
				if (pr && pr->mangledName && ios18_strcmp(pr->mangledName, name) == 0) { os_unfair_lock_unlock(&g_objc_lock); return pr; }
			}
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return (const void *)0;
}
int class_conformsToProtocol(Class cls, const void *proto) {
	const char *want = protocol_getName(proto);
	if (!cls || !want[0]) return 0;
	os_unfair_lock_lock(&g_objc_lock);
	for (Class c = cls; c; c = c->superclass) {
		struct objc_class_ro *ro = cls_ro(c);
		const struct objc_protocol_list_raw *pl = ro ? (const struct objc_protocol_list_raw *)ro->base_protocols : (const struct objc_protocol_list_raw *)0;
		if (!pl || pl->count > 32ull) continue;
		for (uint64_t k = 0ull; k < pl->count; k++) {
			const struct objc_protocol_raw *pr = pl->list[k];
			if (pr && pr->mangledName && ios18_strcmp(pr->mangledName, want) == 0) { os_unfair_lock_unlock(&g_objc_lock); return 1; }
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return 0;
}
int sel_isEqual(SEL lhs, SEL rhs) {
	if (lhs == rhs) return 1;
	if (!lhs || !rhs) return 0;
	return ios18_strcmp(lhs, rhs) == 0;
}
Class *objc_copyClassList(uint32_t *outCount) {
	os_unfair_lock_lock(&g_objc_lock);
	uint32_t n = g_nclasses;
	Class *arr = (Class *)ios18_malloc((size_t)(n + 1u) * sizeof(Class));
	if (arr) {
		for (uint32_t i = 0u; i < n; i++) arr[i] = g_classes[i];
		arr[n] = (Class)0;
	}
	if (outCount) *outCount = arr ? n : 0u;
	os_unfair_lock_unlock(&g_objc_lock);
	return arr;
}

/* Full runtime method/ivar/property/protocol introspection (#529/#530) */
struct objc_method_handle { SEL sel; const char *types; IMP imp; Class cls; };
static struct objc_method_handle g_mhandles[512];
static uint32_t g_nmhandles = 0u;
struct objc_prop_raw { const char *name; const char *attrs; };
struct objc_prop_list_raw { uint32_t entsize, count; };

static struct objc_method_handle *alloc_mhandle_locked(Class cls, SEL sel, const char *types, IMP imp) {
	for (uint32_t i = 0u; i < g_nmhandles; i++) {
		if (g_mhandles[i].cls == cls && ios18_strcmp(g_mhandles[i].sel, sel) == 0) {
			g_mhandles[i].imp = imp; if (types) g_mhandles[i].types = types; return &g_mhandles[i];
		}
	}
	if (g_nmhandles >= 512u) return (struct objc_method_handle *)0;
	struct objc_method_handle *mh = &g_mhandles[g_nmhandles++];
	mh->cls = cls; mh->sel = sel; mh->types = types ? types : ""; mh->imp = imp;
	return mh;
}
struct objc_method_handle **class_copyMethodList(Class cls, uint32_t *outCount) {
	if (outCount) *outCount = 0u;
	if (!cls) return (struct objc_method_handle **)0;
	os_unfair_lock_lock(&g_objc_lock);
	struct objc_class_ro *ro = cls_ro(cls);
	const struct objc_method_list *ml = ro ? ro->base_methods : (const struct objc_method_list *)0;
	uint32_t n = (ml && ml->count <= 128u) ? ml->count : 0u;
	uint32_t ndyn = 0u;
	for (uint32_t i = 0u; i < g_ndynmeth; i++) if (g_dynmeth[i].cls == cls) ndyn++;
	if (n == 0u && ndyn == 0u) { os_unfair_lock_unlock(&g_objc_lock); return (struct objc_method_handle **)0; }
	uint32_t cap = n + ndyn;
	if (cap > 192u) cap = 192u;
	struct objc_method_handle **arr = (struct objc_method_handle **)ios18_malloc((size_t)(cap + 1u) * sizeof(void *));
	if (!arr) { os_unfair_lock_unlock(&g_objc_lock); return arr; }
	uint32_t out = 0u;
	if (n > 0u) {
		uint32_t es = ml->entsize_and_flags & 0xffffu;
		int is_rel = (ml->entsize_and_flags & 0x80000000u) != 0u;
		const uint8_t *base = (const uint8_t *)(ml + 1);
		for (uint32_t i = 0u; i < n && out < cap; i++) {
			const uint8_t *ep = base + i * es;
			const char *nm = (const char *)0; const char *ty = ""; IMP imp = (IMP)0;
			if (is_rel && es >= 12u) {
				const struct objc_method_rel *rm = (const struct objc_method_rel *)ep;
				const char **selref = (const char **)(ep + rm->name_off);
				nm = selref ? *selref : (const char *)0;
				ty = (const char *)(ep + 4 + rm->types_off);
				imp = (IMP)(ep + 8 + rm->imp_off);
			} else if (!is_rel && es >= 24u) {
				const struct objc_method_abs *am = (const struct objc_method_abs *)ep;
				nm = am->name; ty = am->types ? am->types : ""; imp = am->imp;
			}
			if (nm) {
				IMP eff = lookup_method_exact_locked(cls, nm);
				struct objc_method_handle *mh = alloc_mhandle_locked(cls, sel_register_locked(nm), ty, eff ? eff : imp);
				if (mh) arr[out++] = mh;
			}
		}
	}
	/* Append unique dynamic/hooked methods added via class_addMethod or MSHookMessageEx (#541) */
	for (int i = (int)g_ndynmeth - 1; i >= 0 && out < cap; i--) {
		if (g_dynmeth[i].cls != cls || !g_dynmeth[i].sel) continue;
		int seen = 0;
		for (uint32_t k = 0u; k < out; k++) {
			if (ios18_strcmp(arr[k]->sel, g_dynmeth[i].sel) == 0) { seen = 1; break; }
		}
		if (!seen) {
			struct objc_method_handle *mh = alloc_mhandle_locked(cls, g_dynmeth[i].sel, "", g_dynmeth[i].imp);
			if (mh) arr[out++] = mh;
		}
	}
	arr[out] = (struct objc_method_handle *)0;
	if (outCount) *outCount = out;
	os_unfair_lock_unlock(&g_objc_lock);
	return arr;
}
SEL method_getName(const struct objc_method_handle *m) { return m ? m->sel : (SEL)0; }
const char *method_getTypeEncoding(const struct objc_method_handle *m) { return (m && m->types) ? m->types : ""; }
IMP method_getImplementation(const struct objc_method_handle *m) { return m ? m->imp : (IMP)0; }
IMP method_setImplementation(struct objc_method_handle *m, IMP imp) {
	if (!m || !imp) return (IMP)0;
	IMP old = m->imp;
	(void)class_replaceMethod(m->cls, m->sel, imp, m->types);
	m->imp = imp;
	return old;
}
void method_exchangeImplementations(struct objc_method_handle *m1, struct objc_method_handle *m2) {
	if (!m1 || !m2 || m1 == m2) return;
	os_unfair_lock_lock(&g_objc_lock);
	IMP i1 = m1->imp, i2 = m2->imp;
	if (i1 && i2 && g_ndynmeth + 2u <= MAX_OBJC_DYNMETH) {
		g_dynmeth[g_ndynmeth].cls = m1->cls; g_dynmeth[g_ndynmeth].sel = sel_register_locked(m1->sel); g_dynmeth[g_ndynmeth].imp = i2; g_ndynmeth++;
		g_dynmeth[g_ndynmeth].cls = m2->cls; g_dynmeth[g_ndynmeth].sel = sel_register_locked(m2->sel); g_dynmeth[g_ndynmeth].imp = i1; g_ndynmeth++;
		m1->imp = i2;
		m2->imp = i1;
		cache_flush_locked();
	}
	os_unfair_lock_unlock(&g_objc_lock);
}
const struct objc_ivar_raw **class_copyIvarList(Class cls, uint32_t *outCount) {
	if (outCount) *outCount = 0u;
	if (!cls) return (const struct objc_ivar_raw **)0;
	struct objc_class_ro *ro = cls_ro(cls);
	const struct objc_ivar_list_raw *il = ro ? (const struct objc_ivar_list_raw *)ro->ivars : (const struct objc_ivar_list_raw *)0;
	uint32_t n = il ? il->count : 0u;
	if (n == 0u || n > 128u || il->entsize < 24u) return (const struct objc_ivar_raw **)0;
	const struct objc_ivar_raw **arr = (const struct objc_ivar_raw **)ios18_malloc((size_t)(n + 1u) * sizeof(void *));
	if (!arr) return arr;
	const uint8_t *base = (const uint8_t *)(il + 1);
	for (uint32_t i = 0u; i < n; i++) arr[i] = (const struct objc_ivar_raw *)(base + i * il->entsize);
	arr[n] = (const struct objc_ivar_raw *)0;
	if (outCount) *outCount = n;
	return arr;
}
const char *ivar_getName(const struct objc_ivar_raw *iv) { return (iv && iv->name) ? iv->name : ""; }
long ivar_getOffset(const struct objc_ivar_raw *iv) { return (iv && iv->offset) ? (long)(*iv->offset) : 0l; }
const struct objc_prop_raw **class_copyPropertyList(Class cls, uint32_t *outCount) {
	if (outCount) *outCount = 0u;
	if (!cls) return (const struct objc_prop_raw **)0;
	struct objc_class_ro *ro = cls_ro(cls);
	const struct objc_prop_list_raw *pl = ro ? (const struct objc_prop_list_raw *)ro->base_properties : (const struct objc_prop_list_raw *)0;
	uint32_t n = pl ? pl->count : 0u;
	if (n == 0u || n > 128u || pl->entsize < 16u) return (const struct objc_prop_raw **)0;
	const struct objc_prop_raw **arr = (const struct objc_prop_raw **)ios18_malloc((size_t)(n + 1u) * sizeof(void *));
	if (!arr) return arr;
	const uint8_t *base = (const uint8_t *)(pl + 1);
	for (uint32_t i = 0u; i < n; i++) arr[i] = (const struct objc_prop_raw *)(base + i * pl->entsize);
	arr[n] = (const struct objc_prop_raw *)0;
	if (outCount) *outCount = n;
	return arr;
}
const char *property_getName(const struct objc_prop_raw *pr) { return (pr && pr->name) ? pr->name : ""; }
const char *property_getAttributes(const struct objc_prop_raw *pr) { return (pr && pr->attrs) ? pr->attrs : ""; }
int class_isMetaClass(Class cls) { struct objc_class_ro *ro = cls_ro(cls); return (ro && (ro->flags & 1u)) ? 1 : 0; }
const char *object_getClassName(id obj) { return obj ? class_getName(obj->isa) : "nil"; }
Class objc_lookUpClass(const char *name) { return objc_getClass(name); }
struct objc_method_handle *class_getInstanceMethod(Class cls, SEL sel) {
	if (!cls || !sel) return (struct objc_method_handle *)0;
	for (Class c = cls; c; c = c->superclass) {
		uint32_t n = 0u;
		struct objc_method_handle **list = class_copyMethodList(c, &n);
		struct objc_method_handle *hit = (struct objc_method_handle *)0;
		for (uint32_t i = 0u; i < n; i++) {
			if (list[i] && ios18_strcmp(list[i]->sel, sel) == 0) { hit = list[i]; break; }
		}
		if (list) ios18_free(list);
		if (hit) return hit;
		os_unfair_lock_lock(&g_objc_lock);
		IMP dimp = lookup_method_exact_locked(c, sel);
		struct objc_method_handle *dh = dimp ? alloc_mhandle_locked(c, sel_register_locked(sel), "", dimp) : (struct objc_method_handle *)0;
		os_unfair_lock_unlock(&g_objc_lock);
		if (dh) return dh;
	}
	return (struct objc_method_handle *)0;
}
struct objc_method_handle *class_getClassMethod(Class cls, SEL sel) {
	return cls ? class_getInstanceMethod(cls->isa, sel) : (struct objc_method_handle *)0;
}
const struct objc_ivar_raw *class_getInstanceVariable(Class cls, const char *name) {
	if (!cls || !name) return (const struct objc_ivar_raw *)0;
	for (Class c = cls; c; c = c->superclass) {
		uint32_t n = 0u;
		const struct objc_ivar_raw **list = class_copyIvarList(c, &n);
		const struct objc_ivar_raw *hit = (const struct objc_ivar_raw *)0;
		for (uint32_t i = 0u; i < n; i++) {
			if (list[i] && list[i]->name && ios18_strcmp(list[i]->name, name) == 0) { hit = list[i]; break; }
		}
		if (list) ios18_free(list);
		if (hit) return hit;
	}
	return (const struct objc_ivar_raw *)0;
}
const struct objc_prop_raw *class_getProperty(Class cls, const char *name) {
	if (!cls || !name) return (const struct objc_prop_raw *)0;
	for (Class c = cls; c; c = c->superclass) {
		uint32_t n = 0u;
		const struct objc_prop_raw **list = class_copyPropertyList(c, &n);
		const struct objc_prop_raw *hit = (const struct objc_prop_raw *)0;
		for (uint32_t i = 0u; i < n; i++) {
			if (list[i] && list[i]->name && ios18_strcmp(list[i]->name, name) == 0) { hit = list[i]; break; }
		}
		if (list) ios18_free(list);
		if (hit) return hit;
	}
	return (const struct objc_prop_raw *)0;
}
uint32_t method_getNumberOfArguments(const struct objc_method_handle *m) {
	if (!m || !m->sel) return 0u;
	uint32_t colons = 0u;
	for (const char *s = m->sel; *s; s++) if (*s == ':') colons++;
	return 2u + colons;
}
const void **class_copyProtocolList(Class cls, uint32_t *outCount) {
	if (outCount) *outCount = 0u;
	if (!cls) return (const void **)0;
	struct objc_class_ro *ro = cls_ro(cls);
	const struct objc_protocol_list_raw *pl = ro ? (const struct objc_protocol_list_raw *)ro->base_protocols : (const struct objc_protocol_list_raw *)0;
	if (!pl || pl->count == 0ull || pl->count > 32ull) return (const void **)0;
	uint32_t n = (uint32_t)pl->count;
	const void **arr = (const void **)ios18_malloc((size_t)(n + 1u) * sizeof(void *));
	if (!arr) return arr;
	for (uint32_t i = 0u; i < n; i++) arr[i] = pl->list[i];
	arr[n] = (const void *)0;
	if (outCount) *outCount = n;
	return arr;
}

id objc_alloc(Class cls) { return cls ? objc_msgSend((id)cls, sel_registerName("alloc")) : (id)0; }
id objc_alloc_init(Class cls) { id o = objc_alloc(cls); return o ? objc_msgSend(o, sel_registerName("init")) : (id)0; }

/* Runtime class/instance/image introspection (#535) */
int object_isClass(id obj) {
	if (!obj) return 0;
	struct objc_class_ro *ro = cls_ro(objc_strip_cls(obj->isa));
	return (ro && (ro->flags & 1u)) ? 1 : 0;
}
id class_createInstance(Class cls, size_t extraBytes) {
	if (!cls) return (id)0;
	size_t sz = class_getInstanceSize(cls);
	if (sz < 8ul) sz = 8ul;
	size_t total = sz + extraBytes;
	id o = (id)ios18_malloc(total);
	if (!o) return (id)0;
	ios18_memset(o, 0, total);
	*(Class *)o = cls;
	objc_track_alloc(o);
	return o;
}
extern const char *_dyld_get_image_name(uint32_t idx);
const char **objc_copyImageNames(uint32_t *outCount) {
	uint32_t n = ios18_dyld_image_count();
	if (outCount) *outCount = n;
	if (n == 0u) return (const char **)0;
	const char **arr = (const char **)ios18_malloc((size_t)(n + 1u) * sizeof(char *));
	if (!arr) { if (outCount) *outCount = 0u; return arr; }
	for (uint32_t i = 0u; i < n; i++) arr[i] = _dyld_get_image_name(i);
	arr[n] = (const char *)0;
	return arr;
}

/* Method type encoding & per-image class reflection (#536) */
static void objc_copy_type_str(const char *src, char *dst, size_t cap) {
	if (!dst || cap == 0ul) return;
	if (!src || !src[0]) { dst[0] = '\0'; return; }
	size_t i = 0ul;
	while (src[i] && i + 1ul < cap) {
		char c = src[i];
		if (c >= '0' && c <= '9') { if (i > 0ul) break; i++; continue; }
		dst[i++] = c;
		if (c != '^' && c != 'r' && c != 'n' && c != 'N' && c != 'o' && c != 'O' && c != 'R' && c != 'V') break;
	}
	dst[i] = '\0';
}
void method_getReturnType(const struct objc_method_handle *m, char *dst, size_t dst_len) {
	objc_copy_type_str((m && m->types) ? m->types : "", dst, dst_len);
}
void method_getArgumentType(const struct objc_method_handle *m, uint32_t index, char *dst, size_t dst_len) {
	if (!dst || dst_len == 0ul) return;
	dst[0] = '\0';
	if (!m || !m->types) return;
	const char *p = m->types;
	uint32_t cur = 0u;
	while (*p) {
		const char *start = p;
		while (*p && (*p == 'r' || *p == 'n' || *p == 'N' || *p == 'o' || *p == 'O' || *p == 'R' || *p == 'V' || *p == '^')) p++;
		if (*p == '{') { int d = 1; p++; while (*p && d > 0) { if (*p == '{') d++; else if (*p == '}') d--; p++; } }
		else if (*p == '(') { int d = 1; p++; while (*p && d > 0) { if (*p == '(') d++; else if (*p == ')') d--; p++; } }
		else if (*p == '[') { int d = 1; p++; while (*p && d > 0) { if (*p == '[') d++; else if (*p == ']') d--; p++; } }
		else if (*p) p++;
		size_t tlen = (size_t)(p - start);
		while (*p >= '0' && *p <= '9') p++;
		if (cur == index + 1u) {
			if (tlen >= dst_len) tlen = dst_len - 1ul;
			ios18_memcpy(dst, start, tlen); dst[tlen] = '\0'; return;
		}
		cur++;
	}
}
const char *class_getImageName(Class cls) {
	if (!cls) return (const char *)0;
	uint32_t n = ios18_dyld_image_count();
	const char *best = (const char *)0;
	uint64_t best_base = 0ull, addr = (uint64_t)(size_t)cls;
	for (uint32_t i = 0u; i < n; i++) {
		uint64_t base = (uint64_t)(size_t)ios18_dyld_get_image_header(i);
		if (base && base <= addr && base >= best_base && (addr - base) < 0x1000000ull) {
			best_base = base; best = _dyld_get_image_name(i);
		}
	}
	return best;
}
const char **objc_copyClassNamesForImage(const char *image, uint32_t *outCount) {
	if (outCount) *outCount = 0u;
	if (!image) return (const char **)0;
	char want[160];
	size_t wi = 0ul;
	while (image[wi] && wi + 1ul < sizeof(want)) { want[wi] = image[wi]; wi++; }
	want[wi] = '\0';
	uint32_t nimg = ios18_dyld_image_count();
	if (nimg > 32u) nimg = 32u;
	uint64_t bases[32];
	uint8_t match[32];
	for (uint32_t k = 0u; k < nimg; k++) {
		bases[k] = (uint64_t)(size_t)ios18_dyld_get_image_header(k);
		const char *nm = _dyld_get_image_name(k);
		match[k] = (nm && ios18_strcmp(nm, want) == 0) ? 1u : 0u;
	}
	os_unfair_lock_lock(&g_objc_lock);
	uint32_t cnt = 0u;
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		uint64_t addr = (uint64_t)(size_t)g_classes[i], best_base = 0ull;
		uint8_t is_hit = 0u;
		for (uint32_t k = 0u; k < nimg; k++) {
			if (bases[k] && bases[k] <= addr && bases[k] >= best_base && (addr - bases[k]) < 0x1000000ull) {
				best_base = bases[k]; is_hit = match[k];
			}
		}
		if (is_hit) cnt++;
	}
	if (cnt == 0u) { os_unfair_lock_unlock(&g_objc_lock); return (const char **)0; }
	const char **arr = (const char **)ios18_malloc((size_t)(cnt + 1u) * sizeof(char *));
	uint32_t out = 0u;
	if (arr) {
		for (uint32_t i = 0u; i < g_nclasses && out < cnt; i++) {
			uint64_t addr = (uint64_t)(size_t)g_classes[i], best_base = 0ull;
			uint8_t is_hit = 0u;
			for (uint32_t k = 0u; k < nimg; k++) {
				if (bases[k] && bases[k] <= addr && bases[k] >= best_base && (addr - bases[k]) < 0x1000000ull) {
					best_base = bases[k]; is_hit = match[k];
				}
			}
			if (is_hit) arr[out++] = class_getName(g_classes[i]);
		}
		arr[out] = (const char *)0;
	}
	os_unfair_lock_unlock(&g_objc_lock);
	if (outCount) *outCount = out;
	return arr;
}

/* Class version, sel_getUid, object_getIndexedIvars, objc_getRequiredClass (#537) */
static struct { Class cls; int ver; } g_cls_ver[16];
static uint32_t g_ncls_ver = 0u;
void class_setVersion(Class cls, int version) {
	if (!cls) return;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_ncls_ver; i++) {
		if (g_cls_ver[i].cls == cls) { g_cls_ver[i].ver = version; os_unfair_lock_unlock(&g_objc_lock); return; }
	}
	if (g_ncls_ver < 16u) { g_cls_ver[g_ncls_ver].cls = cls; g_cls_ver[g_ncls_ver].ver = version; g_ncls_ver++; }
	os_unfair_lock_unlock(&g_objc_lock);
}
int class_getVersion(Class cls) {
	if (!cls) return 0;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_ncls_ver; i++) {
		if (g_cls_ver[i].cls == cls) { int v = g_cls_ver[i].ver; os_unfair_lock_unlock(&g_objc_lock); return v; }
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return 0;
}
SEL sel_getUid(const char *str) { return sel_registerName(str); }
int sel_isMapped(SEL sel) {
	if (!sel) return 0;
	os_unfair_lock_lock(&g_objc_lock);
	for (uint32_t i = 0u; i < g_nsels; i++) {
		if (g_sels[i] == sel || ios18_strcmp(g_sels[i], sel) == 0) {
			os_unfair_lock_unlock(&g_objc_lock);
			return 1;
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return 0;
}
typedef struct { const char *name; const char *value; } objc_property_attribute_t;
static char *objc_dup_slice(const char *s, size_t len) {
	char *p = (char *)ios18_malloc(len + 1ul);
	if (!p) return (char *)0;
	if (len) ios18_memcpy(p, s, len);
	p[len] = '\0';
	return p;
}
objc_property_attribute_t *property_copyAttributeList(const struct objc_prop_raw *pr, uint32_t *outCount) {
	if (outCount) *outCount = 0u;
	if (!pr || !pr->attrs || !pr->attrs[0]) return (objc_property_attribute_t *)0;
	const char *s = pr->attrs;
	uint32_t cap = 1u;
	for (const char *p = s; *p; p++) if (*p == ',') cap++;
	objc_property_attribute_t *arr = (objc_property_attribute_t *)ios18_malloc((size_t)(cap + 1u) * sizeof(*arr));
	if (!arr) return (objc_property_attribute_t *)0;
	uint32_t n = 0u;
	while (*s && n < cap) {
		const char *comma = s;
		while (*comma && *comma != ',') comma++;
		if (comma > s) {
			size_t len = (size_t)(comma - s);
			arr[n].name = objc_dup_slice(s, 1ul);
			arr[n].value = objc_dup_slice(s + 1, (len > 1ul) ? (len - 1ul) : 0ul);
			n++;
		}
		s = (*comma == ',') ? (comma + 1) : comma;
	}
	arr[n].name = (const char *)0; arr[n].value = (const char *)0;
	if (outCount) *outCount = n;
	return arr;
}
char *property_copyAttributeValue(const struct objc_prop_raw *pr, const char *attrName) {
	if (!pr || !pr->attrs || !attrName || !attrName[0]) return (char *)0;
	const char *s = pr->attrs;
	while (*s) {
		const char *comma = s;
		while (*comma && *comma != ',') comma++;
		if (comma > s && s[0] == attrName[0] && attrName[1] == '\0') {
			size_t len = (size_t)(comma - s);
			return objc_dup_slice(s + 1, (len > 1ul) ? (len - 1ul) : 0ul);
		}
		s = (*comma == ',') ? (comma + 1) : comma;
	}
	return (char *)0;
}
void *object_getIndexedIvars(id obj) {
	if (!obj) return (void *)0;
	return (void *)((uint8_t *)obj + class_getInstanceSize(obj->isa));
}
Class objc_getRequiredClass(const char *name) {
	Class c = objc_getClass(name);
	if (!c) { extern void abort(void); abort(); }
	return c;
}
id objc_opt_new(Class cls) { return objc_alloc_init(cls); }
Class objc_opt_class(id obj) { return obj ? obj->isa : (Class)0; }
int objc_opt_isKindOfClass(id obj, Class cls) {
	if (!obj || !cls) return 0;
	for (Class c = obj->isa; c; c = c->superclass) if (c == cls) return 1;
	return 0;
}
int objc_opt_respondsToSelector(id obj, SEL sel) {
	return (obj && sel && lookup_imp_on_class(obj->isa, sel)) ? 1 : 0;
}

/* ==== #533: Runtime Ivar & Protocol Reflection ==== */
id object_getIvar(id obj, const struct objc_ivar_raw *ivar) {
	if (!obj || !ivar || !ivar->offset) return (id)0;
	return *(id *)((uint8_t *)obj + *ivar->offset);
}
void object_setIvar(id obj, const struct objc_ivar_raw *ivar, id value) {
	if (!obj || !ivar || !ivar->offset) return;
	*(id *)((uint8_t *)obj + *ivar->offset) = value;
}
int protocol_conformsToProtocol(const void *proto, const void *other) {
	if (!proto || !other) return 0;
	const char *want = protocol_getName(other);
	if (!want[0]) return 0;
	const struct objc_protocol_raw *p = (const struct objc_protocol_raw *)proto;
	if (p->mangledName && ios18_strcmp(p->mangledName, want) == 0) return 1;
	const struct objc_protocol_list_raw *pl = (const struct objc_protocol_list_raw *)p->protocols;
	if (!pl || pl->count > 32ull) return 0;
	for (uint64_t i = 0ull; i < pl->count; i++) {
		if (pl->list[i] && protocol_conformsToProtocol(pl->list[i], other)) return 1;
	}
	return 0;
}
const void **objc_copyProtocolList(uint32_t *outCount) {
	if (outCount) *outCount = 0u;
	os_unfair_lock_lock(&g_objc_lock);
	const void *tmp[64]; uint32_t n = 0u;
	for (uint32_t i = 0u; i < g_nclasses; i++) {
		struct objc_class_ro *ro = cls_ro(g_classes[i]);
		const struct objc_protocol_list_raw *pl = ro ? (const struct objc_protocol_list_raw *)ro->base_protocols : (const struct objc_protocol_list_raw *)0;
		if (!pl || pl->count > 32ull) continue;
		for (uint64_t k = 0ull; k < pl->count && n < 64u; k++) {
			const struct objc_protocol_raw *pr = pl->list[k];
			if (!pr || !pr->mangledName) continue;
			int dup = 0;
			for (uint32_t j = 0u; j < n; j++) {
				if (ios18_strcmp(((const struct objc_protocol_raw *)tmp[j])->mangledName, pr->mangledName) == 0) { dup = 1; break; }
			}
			if (!dup) tmp[n++] = pr;
		}
	}
	os_unfair_lock_unlock(&g_objc_lock);
	if (n == 0u) return (const void **)0;
	const void **arr = (const void **)ios18_malloc((size_t)(n + 1u) * sizeof(void *));
	if (!arr) return arr;
	for (uint32_t i = 0u; i < n; i++) arr[i] = tmp[i];
	arr[n] = (const void *)0;
	if (outCount) *outCount = n;
	return arr;
}
int objc_getClassList(Class *buffer, int bufferCount) {
	os_unfair_lock_lock(&g_objc_lock);
	int total = (int)g_nclasses;
	if (buffer && bufferCount > 0) {
		int copy = (total < bufferCount) ? total : bufferCount;
		for (int i = 0; i < copy; i++) buffer[i] = g_classes[i];
	}
	os_unfair_lock_unlock(&g_objc_lock);
	return total;
}

/* ==== #534: Objective-C EH bridge to unified libSystem64 Apple ARM64 zero-cost unwinder ==== */
void *objc_ehtype_vtable[2] = { (void *)0, (void *)0 };
struct objc_ehtype_s { void **vtable; const char *name; Class cls; };
struct objc_eh_stack {
	id objs[16];
	uint8_t rethrown[16];
	uint32_t depth;
};
static uint32_t g_eh_key = 0u;
static struct objc_eh_stack g_main_eh;
static void (*g_uncaught_handler)(id exc) = (void (*)(id))0;
extern void sys_exit(int code);

static struct objc_eh_stack *cur_eh(void) {
	if (g_eh_key == 0u) return &g_main_eh;
	struct objc_eh_stack *st = (struct objc_eh_stack *)ios18_pthread_getspecific(g_eh_key);
	if (!st) {
		st = (struct objc_eh_stack *)ios18_malloc(sizeof(*st));
		if (!st) return &g_main_eh;
		ios18_memset(st, 0, sizeof(*st));
		(void)ios18_pthread_setspecific(g_eh_key, st);
	}
	return st;
}
static void ensure_eh_key(void) {
	if (g_eh_key == 0u) {
		uint32_t k = 0u;
		if (ios18_pthread_key_create(&k, ios18_free) == 0) g_eh_key = k;
	}
}
static int objc_eh_match_cb(void *exc, const void *ehtype_ptr) {
	const struct objc_ehtype_s *et = (const struct objc_ehtype_s *)ehtype_ptr;
	if (!et || !et->cls) return 1;
	return (exc && objc_opt_isKindOfClass((id)exc, et->cls)) ? 1 : 0;
}
static void objc_eh_uncaught_cb(void *exc) {
	if (g_uncaught_handler) g_uncaught_handler((id)exc);
}
void objc_setUncaughtExceptionHandler(void (*fn)(id exc)) { g_uncaught_handler = fn; }
void (*objc_getUncaughtExceptionHandler(void))(id exc) { return g_uncaught_handler; }

id objc_begin_catch(void *exc) {
	ensure_eh_key();
	struct objc_eh_stack *st = cur_eh();
	if (st->depth < 16u) {
		st->objs[st->depth] = (id)exc;
		st->rethrown[st->depth] = 0u;
		st->depth++;
	}
	return (id)exc;
}
void objc_end_catch(void) {
	struct objc_eh_stack *st = cur_eh();
	if (st->depth > 0u) {
		st->depth--;
		st->objs[st->depth] = (id)0;
		st->rethrown[st->depth] = 0u;
	}
}
void objc_terminate(void) {
	struct objc_eh_stack *st = cur_eh();
	id exc = (st->depth > 0u) ? st->objs[st->depth - 1u] : (id)0;
	if (g_uncaught_handler) g_uncaught_handler(exc);
	sys_exit(0xed);
}
int __objc_personality_v0(void) { return 0; }
id objc_eh_pop_for_rethrow(void) {
	struct objc_eh_stack *st = cur_eh();
	if (st->depth > 0u) {
		st->rethrown[st->depth - 1u] = 1u;
		return st->objs[st->depth - 1u];
	}
	return (id)0;
}

__asm__(
	".text\n"
	".align 4\n"
	".globl _objc_exception_throw\n"
	"_objc_exception_throw:\n"
	"    mov x2, #0\n"
	"    b _a64_eh_launch\n"
	"\n"
	".align 4\n"
	".globl _objc_exception_rethrow\n"
	"_objc_exception_rethrow:\n"
	"    stp x29, x30, [sp, #-16]!\n"
	"    bl _objc_eh_pop_for_rethrow\n"
	"    ldp x29, x30, [sp], #16\n"
	"    mov x2, #0\n"
	"    b _a64_eh_launch\n"
);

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
	"    bl _objc_lookup_imp_ex\n"
	"    mov x16, x0\n"
	"    mov x17, x1\n"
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
	"    mov x0, x17\n"
	"    br x16\n"
	"L_msg_nil:\n"
	"    mov x0, #0\n"
	"    mov x1, #0\n"
	"    mov x2, #0\n"
	"    mov x3, #0\n"
	"    movi v0.2d, #0\n"
	"    movi v1.2d, #0\n"
	"    movi v2.2d, #0\n"
	"    movi v3.2d, #0\n"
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
	"    mov x2, #0\n"
	"    mov x3, #0\n"
	"    movi v0.2d, #0\n"
	"    movi v1.2d, #0\n"
	"    movi v2.2d, #0\n"
	"    movi v3.2d, #0\n"
	"    ret\n"
	"\n"
	".align 4\n"
	".globl _objc_msgSendSuper\n"
	"_objc_msgSendSuper:\n"
	"    cbz x0, L_sup1_nil\n"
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
	"    bl _objc_lookup_super1_imp\n"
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
	"    cbz x16, L_sup1_nil\n"
	"    br x16\n"
	"L_sup1_nil:\n"
	"    mov x0, #0\n"
	"    mov x1, #0\n"
	"    mov x2, #0\n"
	"    mov x3, #0\n"
	"    movi v0.2d, #0\n"
	"    movi v1.2d, #0\n"
	"    movi v2.2d, #0\n"
	"    movi v3.2d, #0\n"
	"    ret\n"
);
