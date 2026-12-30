/*
 * Genuine 64-bit ARM64 iOS 18.0 UIKit.framework (/System/Library/Frameworks/UIKit.framework/UIKit).
 * Links Foundation.framework -> libobjc.A.dylib -> libSystem.B.dylib (4-layer transitive DAG).
 * Implements UIColor, CGContext (240x16 ST7789 RGB565 + shadow FNV-1a), UIView (tag/hidden),
 * UIControl (target-action), UITouch/UIEvent, UILabel, UIButton (hit-test + tap), UIWindow, UIApplication.
 */
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef long NSInteger;
typedef signed char BOOL;
typedef const char *SEL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)

extern void *ios18_malloc(size_t n);
extern void  ios18_free(void *p);
extern void *ios18_memset(void *dst, int c, size_t n);
extern void *ios18_memcpy(void *dst, const void *src, size_t n);
extern uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len);
extern int sys_open(const char *path, int flags, int mode);
extern int sys_close(int fd);
extern int sys_ioctl(int fd, unsigned long req, void *arg);
extern int sysctlbyname(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen);
extern void *_Block_copy(const void *b);
extern void _Block_release(const void *b);
extern id objc_retain(id obj);
extern void objc_release(id obj);
extern id objc_msgSend(id self, SEL sel);
static inline void uik_msg1(id target, SEL sel, id arg) {
	(void)((id (*)(id, SEL, id))objc_msgSend)(target, sel, arg);
}
static inline id uik_msg1_r(id target, SEL sel, id arg) {
	return ((id (*)(id, SEL, id))objc_msgSend)(target, sel, arg);
}
extern int class_respondsToSelector(Class cls, SEL sel);
extern Class object_getClass(id obj);
extern int ios18_strcmp(const char *a, const char *b);
extern void *ios18_memset(void *dst, int c, size_t n);
extern size_t ios18_strlen(const char *s);
extern double sin(double x);
extern double cos(double x);
extern double fabs(double x);
extern double sqrt(double x);

/* ==== #532: CoreGraphics Geometry, Affine Transforms & Offscreen CGBitmapContext C API ==== */
typedef struct { double x; double y; } CGPoint;
typedef struct { double width; double height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
typedef struct { double a, b, c, d, tx, ty; } CGAffineTransform;

const CGPoint CGPointZero = { 0.0, 0.0 };
const CGSize  CGSizeZero  = { 0.0, 0.0 };
const CGRect  CGRectZero  = { { 0.0, 0.0 }, { 0.0, 0.0 } };
const CGAffineTransform CGAffineTransformIdentity = { 1.0, 0.0, 0.0, 1.0, 0.0, 0.0 };

CGRect CGRectInset(CGRect r, double dx, double dy) {
	CGRect out = { { r.origin.x + dx, r.origin.y + dy }, { r.size.width - 2.0 * dx, r.size.height - 2.0 * dy } };
	if (out.size.width < 0.0) out.size.width = 0.0;
	if (out.size.height < 0.0) out.size.height = 0.0;
	return out;
}
CGRect CGRectOffset(CGRect r, double dx, double dy) {
	CGRect out = { { r.origin.x + dx, r.origin.y + dy }, r.size };
	return out;
}
BOOL CGRectContainsPoint(CGRect r, CGPoint p) {
	return (p.x >= r.origin.x && p.x < r.origin.x + r.size.width &&
	        p.y >= r.origin.y && p.y < r.origin.y + r.size.height) ? YES : NO;
}
BOOL CGRectIntersectsRect(CGRect a, CGRect b) {
	return (a.origin.x < b.origin.x + b.size.width && b.origin.x < a.origin.x + a.size.width &&
	        a.origin.y < b.origin.y + b.size.height && b.origin.y < a.origin.y + a.size.height) ? YES : NO;
}
CGRect CGRectIntersection(CGRect a, CGRect b) {
	if (!CGRectIntersectsRect(a, b)) return CGRectZero;
	double x0 = (a.origin.x > b.origin.x) ? a.origin.x : b.origin.x;
	double y0 = (a.origin.y > b.origin.y) ? a.origin.y : b.origin.y;
	double x1 = (a.origin.x + a.size.width < b.origin.x + b.size.width) ? (a.origin.x + a.size.width) : (b.origin.x + b.size.width);
	double y1 = (a.origin.y + a.size.height < b.origin.y + b.size.height) ? (a.origin.y + a.size.height) : (b.origin.y + b.size.height);
	CGRect out = { { x0, y0 }, { x1 - x0, y1 - y0 } };
	return out;
}
CGRect CGRectUnion(CGRect a, CGRect b) {
	double x0 = (a.origin.x < b.origin.x) ? a.origin.x : b.origin.x;
	double y0 = (a.origin.y < b.origin.y) ? a.origin.y : b.origin.y;
	double x1 = (a.origin.x + a.size.width > b.origin.x + b.size.width) ? (a.origin.x + a.size.width) : (b.origin.x + b.size.width);
	double y1 = (a.origin.y + a.size.height > b.origin.y + b.size.height) ? (a.origin.y + a.size.height) : (b.origin.y + b.size.height);
	CGRect out = { { x0, y0 }, { x1 - x0, y1 - y0 } };
	return out;
}
BOOL CGRectEqualToRect(CGRect a, CGRect b) {
	return (a.origin.x == b.origin.x && a.origin.y == b.origin.y &&
	        a.size.width == b.size.width && a.size.height == b.size.height) ? YES : NO;
}
CGAffineTransform CGAffineTransformMakeTranslation(double tx, double ty) {
	CGAffineTransform t = { 1.0, 0.0, 0.0, 1.0, tx, ty }; return t;
}
CGAffineTransform CGAffineTransformMakeScale(double sx, double sy) {
	CGAffineTransform t = { sx, 0.0, 0.0, sy, 0.0, 0.0 }; return t;
}
CGAffineTransform CGAffineTransformMakeRotation(double ang) {
	double c = cos(ang), s = sin(ang);
	CGAffineTransform t = { c, s, -s, c, 0.0, 0.0 }; return t;
}
CGAffineTransform CGAffineTransformConcat(CGAffineTransform t1, CGAffineTransform t2) {
	CGAffineTransform r = {
		t1.a * t2.a + t1.b * t2.c,
		t1.a * t2.b + t1.b * t2.d,
		t1.c * t2.a + t1.d * t2.c,
		t1.c * t2.b + t1.d * t2.d,
		t1.tx * t2.a + t1.ty * t2.c + t2.tx,
		t1.tx * t2.b + t1.ty * t2.d + t2.ty
	};
	return r;
}
CGAffineTransform CGAffineTransformInvert(CGAffineTransform t) {
	double det = t.a * t.d - t.b * t.c;
	if (fabs(det) < 1e-12) return t;
	double inv = 1.0 / det;
	CGAffineTransform r = {
		t.d * inv, -t.b * inv, -t.c * inv, t.a * inv,
		(t.c * t.ty - t.d * t.tx) * inv,
		(t.b * t.tx - t.a * t.ty) * inv
	};
	return r;
}
CGPoint CGPointApplyAffineTransform(CGPoint p, CGAffineTransform t) {
	CGPoint r = { t.a * p.x + t.c * p.y + t.tx, t.b * p.x + t.d * p.y + t.ty }; return r;
}
CGRect CGRectApplyAffineTransform(CGRect r, CGAffineTransform t) {
	CGPoint c[4] = {
		CGPointApplyAffineTransform((CGPoint){ r.origin.x, r.origin.y }, t),
		CGPointApplyAffineTransform((CGPoint){ r.origin.x + r.size.width, r.origin.y }, t),
		CGPointApplyAffineTransform((CGPoint){ r.origin.x, r.origin.y + r.size.height }, t),
		CGPointApplyAffineTransform((CGPoint){ r.origin.x + r.size.width, r.origin.y + r.size.height }, t)
	};
	double minx = c[0].x, maxx = c[0].x, miny = c[0].y, maxy = c[0].y;
	for (int i = 1; i < 4; i++) {
		if (c[i].x < minx) minx = c[i].x; if (c[i].x > maxx) maxx = c[i].x;
		if (c[i].y < miny) miny = c[i].y; if (c[i].y > maxy) maxy = c[i].y;
	}
	CGRect out = { { minx, miny }, { maxx - minx, maxy - miny } }; return out;
}

struct cg_color_space { uint32_t kind; };
struct cg_image { size_t w, h; uint8_t *rgba; };
struct cg_gstate {
	CGAffineTransform ctm; uint8_t fill[4], stroke[4]; double line_w;
	int has_clip, cx0, cy0, cx1, cy1;
	int line_cap, line_join;
	double dash_phase, dash[4];
	int dash_n;
	double alpha;
};
struct cg_bctx {
	uint8_t *data;
	int owns_data;
	size_t w, h, bpr;
	struct cg_gstate st;
	struct cg_gstate stack[8];
	uint32_t sp;
	CGPoint pts[32];
	uint32_t npts;
};
static struct cg_color_space g_cs_rgb = { 1u };
void *CGColorSpaceCreateDeviceRGB(void) { return &g_cs_rgb; }
void  CGColorSpaceRelease(void *cs) { (void)cs; }
static uint8_t cg_clamp_u8(double v) { if (v <= 0.0) return 0u; if (v >= 1.0) return 255u; return (uint8_t)(v * 255.0 + 0.5); }
static void cg_blend_px(struct cg_bctx *ctx, int x, int y, const uint8_t col[4]) {
	if (x < 0 || y < 0 || (size_t)x >= ctx->w || (size_t)y >= ctx->h) return;
	if (ctx->st.has_clip && (x < ctx->st.cx0 || y < ctx->st.cy0 || x >= ctx->st.cx1 || y >= ctx->st.cy1)) return;
	uint8_t *p = ctx->data + (size_t)y * ctx->bpr + (size_t)x * 4ul;
	uint32_t a = (uint32_t)((double)col[3] * ctx->st.alpha + 0.5);
	if (a > 255u) a = 255u;
	if (a == 255u) { p[0] = col[0]; p[1] = col[1]; p[2] = col[2]; p[3] = 255u; }
	else if (a > 0u) {
		uint32_t ia = 255u - a;
		p[0] = (uint8_t)((col[0] * a + p[0] * ia) / 255u);
		p[1] = (uint8_t)((col[1] * a + p[1] * ia) / 255u);
		p[2] = (uint8_t)((col[2] * a + p[2] * ia) / 255u);
		p[3] = (uint8_t)(a + (p[3] * ia) / 255u);
	}
}
void *CGBitmapContextCreate(void *data, size_t w, size_t h, size_t bpc, size_t bpr, void *cs, uint32_t info) {
	(void)bpc; (void)cs; (void)info;
	if (w == 0ul || h == 0ul || w > 512ul || h > 512ul) return (void *)0;
	if (bpr == 0ul) bpr = w * 4ul;
	struct cg_bctx *ctx = (struct cg_bctx *)ios18_malloc(sizeof(*ctx));
	if (!ctx) return (void *)0;
	ios18_memset(ctx, 0, sizeof(*ctx));
	if (data) { ctx->data = (uint8_t *)data; ctx->owns_data = 0; }
	else {
		ctx->data = (uint8_t *)ios18_malloc(bpr * h);
		if (!ctx->data) { ios18_free(ctx); return (void *)0; }
		ios18_memset(ctx->data, 0, bpr * h); ctx->owns_data = 1;
	}
	ctx->w = w; ctx->h = h; ctx->bpr = bpr;
	ctx->st.ctm = CGAffineTransformIdentity;
	ctx->st.fill[3] = 255u; ctx->st.stroke[3] = 255u; ctx->st.line_w = 1.0; ctx->st.alpha = 1.0;
	return ctx;
}
void *CGBitmapContextGetData(void *c) { return c ? ((struct cg_bctx *)c)->data : (void *)0; }
size_t CGBitmapContextGetWidth(void *c) { return c ? ((struct cg_bctx *)c)->w : 0ul; }
size_t CGBitmapContextGetHeight(void *c) { return c ? ((struct cg_bctx *)c)->h : 0ul; }
void CGContextRelease(void *c) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (!ctx) return;
	if (ctx->owns_data && ctx->data) ios18_free(ctx->data);
	ios18_free(ctx);
}
void CGContextSaveGState(void *c) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx && ctx->sp < 8u) ctx->stack[ctx->sp++] = ctx->st;
}
void CGContextRestoreGState(void *c) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx && ctx->sp > 0u) ctx->st = ctx->stack[--ctx->sp];
}
void CGContextTranslateCTM(void *c, double tx, double ty) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx) ctx->st.ctm = CGAffineTransformConcat(CGAffineTransformMakeTranslation(tx, ty), ctx->st.ctm);
}
void CGContextScaleCTM(void *c, double sx, double sy) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx) ctx->st.ctm = CGAffineTransformConcat(CGAffineTransformMakeScale(sx, sy), ctx->st.ctm);
}
void CGContextConcatCTM(void *c, CGAffineTransform t) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx) ctx->st.ctm = CGAffineTransformConcat(t, ctx->st.ctm);
}
CGAffineTransform CGContextGetCTM(void *c) {
	return c ? ((struct cg_bctx *)c)->st.ctm : CGAffineTransformIdentity;
}
void CGContextSetRGBFillColor(void *c, double r, double g, double b, double a) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx) { ctx->st.fill[0] = cg_clamp_u8(r); ctx->st.fill[1] = cg_clamp_u8(g); ctx->st.fill[2] = cg_clamp_u8(b); ctx->st.fill[3] = cg_clamp_u8(a); }
}
void CGContextSetRGBStrokeColor(void *c, double r, double g, double b, double a) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx) { ctx->st.stroke[0] = cg_clamp_u8(r); ctx->st.stroke[1] = cg_clamp_u8(g); ctx->st.stroke[2] = cg_clamp_u8(b); ctx->st.stroke[3] = cg_clamp_u8(a); }
}
void CGContextSetLineWidth(void *c, double w) { struct cg_bctx *ctx = (struct cg_bctx *)c; if (ctx && w > 0.0) ctx->st.line_w = w; }
void CGContextClearRect(void *c, CGRect r) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	CGRect tr = CGRectApplyAffineTransform(r, ctx->st.ctm);
	int x0 = (int)tr.origin.x, y0 = (int)tr.origin.y, x1 = (int)(tr.origin.x + tr.size.width), y1 = (int)(tr.origin.y + tr.size.height);
	for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) {
		if (x >= 0 && y >= 0 && (size_t)x < ctx->w && (size_t)y < ctx->h) ios18_memset(ctx->data + (size_t)y * ctx->bpr + (size_t)x * 4ul, 0, 4ul);
	}
}
void CGContextFillRect(void *c, CGRect r) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	CGRect tr = CGRectApplyAffineTransform(r, ctx->st.ctm);
	int x0 = (int)tr.origin.x, y0 = (int)tr.origin.y, x1 = (int)(tr.origin.x + tr.size.width), y1 = (int)(tr.origin.y + tr.size.height);
	for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) cg_blend_px(ctx, x, y, ctx->st.fill);
}
static void cg_draw_line(struct cg_bctx *ctx, int x0, int y0, int x1, int y1) {
	int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1), sx = (x0 < x1) ? 1 : -1;
	int dy = -((y1 > y0) ? (y1 - y0) : (y0 - y1)), sy = (y0 < y1) ? 1 : -1;
	int err = dx + dy, step = 0;
	for (int guard = 0; guard < 2048; guard++) {
		int draw = 1;
		if (ctx->st.dash_n >= 2) {
			double period = 0.0;
			for (int k = 0; k < ctx->st.dash_n; k++) period += ctx->st.dash[k];
			if (period > 0.0) {
				double pos = (double)step + ctx->st.dash_phase;
				while (pos >= period) pos -= period;
				while (pos < 0.0) pos += period;
				double acc = 0.0;
				for (int k = 0; k < ctx->st.dash_n; k++) {
					acc += ctx->st.dash[k];
					if (pos < acc) { draw = ((k & 1) == 0); break; }
				}
			}
		}
		if (draw) cg_blend_px(ctx, x0, y0, ctx->st.stroke);
		if (x0 == x1 && y0 == y1) break;
		int e2 = 2 * err;
		if (e2 >= dy) { err += dy; x0 += sx; }
		if (e2 <= dx) { err += dx; y0 += sy; }
		step++;
	}
}
void CGContextStrokeRect(void *c, CGRect r) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	CGRect tr = CGRectApplyAffineTransform(r, ctx->st.ctm);
	int x0 = (int)tr.origin.x, y0 = (int)tr.origin.y, x1 = (int)(tr.origin.x + tr.size.width) - 1, y1 = (int)(tr.origin.y + tr.size.height) - 1;
	if (x1 < x0 || y1 < y0) return;
	cg_draw_line(ctx, x0, y0, x1, y0); cg_draw_line(ctx, x0, y1, x1, y1);
	cg_draw_line(ctx, x0, y0, x0, y1); cg_draw_line(ctx, x1, y0, x1, y1);
}
void CGContextBeginPath(void *c) { struct cg_bctx *ctx = (struct cg_bctx *)c; if (ctx) ctx->npts = 0u; }
void CGContextMoveToPoint(void *c, double x, double y) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx) { ctx->pts[0] = CGPointApplyAffineTransform((CGPoint){ x, y }, ctx->st.ctm); ctx->npts = 1u; }
}
void CGContextAddLineToPoint(void *c, double x, double y) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx && ctx->npts < 32u) ctx->pts[ctx->npts++] = CGPointApplyAffineTransform((CGPoint){ x, y }, ctx->st.ctm);
}
void CGContextStrokePath(void *c) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (!ctx || ctx->npts < 2u) return;
	for (uint32_t i = 0u; i + 1u < ctx->npts; i++)
		cg_draw_line(ctx, (int)ctx->pts[i].x, (int)ctx->pts[i].y, (int)ctx->pts[i + 1u].x, (int)ctx->pts[i + 1u].y);
	ctx->npts = 0u;
}
void *CGBitmapContextCreateImage(void *c) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (!ctx || !ctx->data) return (void *)0;
	struct cg_image *im = (struct cg_image *)ios18_malloc(sizeof(*im));
	if (!im) return (void *)0;
	size_t nb = ctx->w * ctx->h * 4ul;
	im->rgba = (uint8_t *)ios18_malloc(nb);
	if (!im->rgba) { ios18_free(im); return (void *)0; }
	for (size_t y = 0; y < ctx->h; y++) ios18_memcpy(im->rgba + y * ctx->w * 4ul, ctx->data + y * ctx->bpr, ctx->w * 4ul);
	im->w = ctx->w; im->h = ctx->h;
	return im;
}
size_t CGImageGetWidth(void *im) { return im ? ((struct cg_image *)im)->w : 0ul; }
size_t CGImageGetHeight(void *im) { return im ? ((struct cg_image *)im)->h : 0ul; }
void CGImageRelease(void *im) {
	struct cg_image *ci = (struct cg_image *)im;
	if (!ci) return;
	if (ci->rgba) ios18_free(ci->rgba);
	ios18_free(ci);
}

/* ==== #533: CGPath, Alpha/Clip/Ellipse/Gradient/DrawImage ==== */
struct cg_path_cmd { uint32_t op; /* 0=move,1=line,2=close */ double x, y; };
struct cg_path { struct cg_path_cmd cmds[128]; uint32_t n; };
void *CGPathCreateMutable(void) {
	struct cg_path *p = (struct cg_path *)ios18_malloc(sizeof(*p));
	if (p) ios18_memset(p, 0, sizeof(*p));
	return p;
}
void CGPathRelease(void *p) { if (p) ios18_free(p); }
void CGPathMoveToPoint(void *p, const CGAffineTransform *m, double x, double y) {
	struct cg_path *cp = (struct cg_path *)p; if (!cp || cp->n >= 128u) return;
	CGPoint pt = m ? CGPointApplyAffineTransform((CGPoint){ x, y }, *m) : (CGPoint){ x, y };
	cp->cmds[cp->n].op = 0u; cp->cmds[cp->n].x = pt.x; cp->cmds[cp->n].y = pt.y; cp->n++;
}
void CGPathAddLineToPoint(void *p, const CGAffineTransform *m, double x, double y) {
	struct cg_path *cp = (struct cg_path *)p; if (!cp || cp->n >= 128u) return;
	CGPoint pt = m ? CGPointApplyAffineTransform((CGPoint){ x, y }, *m) : (CGPoint){ x, y };
	cp->cmds[cp->n].op = 1u; cp->cmds[cp->n].x = pt.x; cp->cmds[cp->n].y = pt.y; cp->n++;
}
void CGPathCloseSubpath(void *p) {
	struct cg_path *cp = (struct cg_path *)p; if (!cp || cp->n >= 128u) return;
	cp->cmds[cp->n++].op = 2u;
}
void CGPathAddRect(void *p, const CGAffineTransform *m, CGRect r) {
	CGPathMoveToPoint(p, m, r.origin.x, r.origin.y);
	CGPathAddLineToPoint(p, m, r.origin.x + r.size.width, r.origin.y);
	CGPathAddLineToPoint(p, m, r.origin.x + r.size.width, r.origin.y + r.size.height);
	CGPathAddLineToPoint(p, m, r.origin.x, r.origin.y + r.size.height);
	CGPathCloseSubpath(p);
}
void CGPathAddEllipseInRect(void *p, const CGAffineTransform *m, CGRect r) {
	double cx = r.origin.x + r.size.width * 0.5, cy = r.origin.y + r.size.height * 0.5;
	double rx = r.size.width * 0.5, ry = r.size.height * 0.5;
	for (int i = 0; i < 24; i++) {
		double ang = (double)i * (6.283185307179586 / 24.0);
		double x = cx + rx * cos(ang), y = cy + ry * sin(ang);
		if (i == 0) CGPathMoveToPoint(p, m, x, y);
		else CGPathAddLineToPoint(p, m, x, y);
	}
	CGPathCloseSubpath(p);
}
void CGPathAddQuadCurveToPoint(void *p, const CGAffineTransform *m, double cpx, double cpy, double x, double y) {
	struct cg_path *cp = (struct cg_path *)p; if (!cp || cp->n == 0u) return;
	double sx = cp->cmds[cp->n - 1u].x, sy = cp->cmds[cp->n - 1u].y;
	for (int i = 1; i <= 8; i++) {
		double t = (double)i / 8.0, mt = 1.0 - t;
		double px = mt * mt * sx + 2.0 * mt * t * cpx + t * t * x;
		double py = mt * mt * sy + 2.0 * mt * t * cpy + t * t * y;
		CGPathAddLineToPoint(p, m, px, py);
	}
}
void CGPathAddArc(void *p, const CGAffineTransform *m, double cx, double cy, double rad, double a0, double a1, BOOL cw) {
	if (cw && a1 > a0) a1 -= 6.283185307179586;
	if (!cw && a1 < a0) a1 += 6.283185307179586;
	struct cg_path *cp = (struct cg_path *)p;
	for (int i = 0; i <= 16; i++) {
		double t = (double)i / 16.0, ang = a0 + (a1 - a0) * t;
		double x = cx + rad * cos(ang), y = cy + rad * sin(ang);
		if (i == 0 && (!cp || cp->n == 0u)) CGPathMoveToPoint(p, m, x, y);
		else CGPathAddLineToPoint(p, m, x, y);
	}
}
CGRect CGPathGetBoundingBox(void *p) {
	struct cg_path *cp = (struct cg_path *)p;
	if (!cp || cp->n == 0u) return CGRectZero;
	double minx = 1e30, maxx = -1e30, miny = 1e30, maxy = -1e30; int any = 0;
	for (uint32_t i = 0u; i < cp->n; i++) {
		if (cp->cmds[i].op == 2u) continue;
		any = 1;
		if (cp->cmds[i].x < minx) minx = cp->cmds[i].x; if (cp->cmds[i].x > maxx) maxx = cp->cmds[i].x;
		if (cp->cmds[i].y < miny) miny = cp->cmds[i].y; if (cp->cmds[i].y > maxy) maxy = cp->cmds[i].y;
	}
	if (!any) return CGRectZero;
	return (CGRect){ { minx, miny }, { maxx - minx, maxy - miny } };
}
void CGContextAddPath(void *c, void *path) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; struct cg_path *cp = (struct cg_path *)path;
	if (!ctx || !cp) return;
	for (uint32_t i = 0u; i < cp->n && ctx->npts < 32u; i++) {
		if (cp->cmds[i].op == 0u) ctx->npts = 0u;
		if (cp->cmds[i].op == 0u || cp->cmds[i].op == 1u)
			ctx->pts[ctx->npts++] = CGPointApplyAffineTransform((CGPoint){ cp->cmds[i].x, cp->cmds[i].y }, ctx->st.ctm);
		else if (cp->cmds[i].op == 2u && ctx->npts > 0u && ctx->npts < 32u)
			ctx->pts[ctx->npts++] = ctx->pts[0];
	}
}
void CGContextFillEllipseInRect(void *c, CGRect r) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	CGRect tr = CGRectApplyAffineTransform(r, ctx->st.ctm);
	double cx = tr.origin.x + tr.size.width * 0.5, cy = tr.origin.y + tr.size.height * 0.5;
	double rx = tr.size.width * 0.5, ry = tr.size.height * 0.5;
	if (rx <= 0.0 || ry <= 0.0) return;
	for (int y = (int)tr.origin.y; y <= (int)(tr.origin.y + tr.size.height); y++) {
		for (int x = (int)tr.origin.x; x <= (int)(tr.origin.x + tr.size.width); x++) {
			double dx = ((double)x + 0.5 - cx) / rx, dy = ((double)y + 0.5 - cy) / ry;
			if (dx * dx + dy * dy <= 1.0) cg_blend_px(ctx, x, y, ctx->st.fill);
		}
	}
}
void CGContextFillPath(void *c) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx || ctx->npts < 3u) return;
	double miny = 1e30, maxy = -1e30;
	for (uint32_t i = 0u; i < ctx->npts; i++) { if (ctx->pts[i].y < miny) miny = ctx->pts[i].y; if (ctx->pts[i].y > maxy) maxy = ctx->pts[i].y; }
	for (int y = (int)miny; y <= (int)maxy; y++) {
		double sy = (double)y + 0.5;
		int xs[32], nx = 0;
		for (uint32_t i = 0u, j = ctx->npts - 1u; i < ctx->npts; j = i++) {
			double y0 = ctx->pts[j].y, y1 = ctx->pts[i].y;
			if ((y0 > sy) != (y1 > sy) && nx < 32) {
				double ix = ctx->pts[j].x + (sy - y0) * (ctx->pts[i].x - ctx->pts[j].x) / (y1 - y0);
				xs[nx++] = (int)ix;
			}
		}
		for (int i = 0; i < nx; i++) for (int j = i + 1; j < nx; j++) if (xs[j] < xs[i]) { int t = xs[i]; xs[i] = xs[j]; xs[j] = t; }
		for (int i = 0; i + 1 < nx; i += 2) for (int x = xs[i]; x <= xs[i + 1]; x++) cg_blend_px(ctx, x, y, ctx->st.fill);
	}
	ctx->npts = 0u;
}
void CGContextDrawImage(void *c, CGRect r, void *im) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; struct cg_image *ci = (struct cg_image *)im;
	if (!ctx || !ci || !ci->rgba || ci->w == 0ul || ci->h == 0ul) return;
	CGRect tr = CGRectApplyAffineTransform(r, ctx->st.ctm);
	int dw = (int)tr.size.width, dh = (int)tr.size.height;
	if (dw <= 0 || dh <= 0) return;
	for (int y = 0; y < dh; y++) {
		size_t sy = ((size_t)y * ci->h) / (size_t)dh;
		for (int x = 0; x < dw; x++) {
			size_t sx = ((size_t)x * ci->w) / (size_t)dw;
			cg_blend_px(ctx, (int)tr.origin.x + x, (int)tr.origin.y + y, ci->rgba + (sy * ci->w + sx) * 4ul);
		}
	}
}
void CGContextDrawLinearGradientH(void *c, CGRect r, const uint8_t c0[4], const uint8_t c1[4]) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	CGRect tr = CGRectApplyAffineTransform(r, ctx->st.ctm);
	int dw = (int)tr.size.width, dh = (int)tr.size.height;
	if (dw <= 0 || dh <= 0) return;
	for (int x = 0; x < dw; x++) {
		uint8_t col[4];
		for (int k = 0; k < 4; k++) col[k] = (uint8_t)(c0[k] + ((int)(c1[k] - c0[k]) * x) / (dw > 1 ? (dw - 1) : 1));
		for (int y = 0; y < dh; y++) cg_blend_px(ctx, (int)tr.origin.x + x, (int)tr.origin.y + y, col);
	}
}
void CGContextClipToRect(void *c, CGRect r) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	CGPoint p0 = CGPointApplyAffineTransform(r.origin, ctx->st.ctm);
	CGPoint p1 = CGPointApplyAffineTransform((CGPoint){ r.origin.x + r.size.width, r.origin.y + r.size.height }, ctx->st.ctm);
	int x0 = (int)((p0.x < p1.x) ? p0.x : p1.x), x1 = (int)((p0.x < p1.x) ? p1.x : p0.x);
	int y0 = (int)((p0.y < p1.y) ? p0.y : p1.y), y1 = (int)((p0.y < p1.y) ? p1.y : p0.y);
	if (ctx->st.has_clip) {
		if (x0 < ctx->st.cx0) x0 = ctx->st.cx0; if (y0 < ctx->st.cy0) y0 = ctx->st.cy0;
		if (x1 > ctx->st.cx1) x1 = ctx->st.cx1; if (y1 > ctx->st.cy1) y1 = ctx->st.cy1;
	}
	ctx->st.has_clip = 1; ctx->st.cx0 = x0; ctx->st.cy0 = y0; ctx->st.cx1 = x1; ctx->st.cy1 = y1;
}
void CGPathAddCurveToPoint(void *p, const CGAffineTransform *m, double cp1x, double cp1y, double cp2x, double cp2y, double x, double y) {
	struct cg_path *cp = (struct cg_path *)p; if (!cp || cp->n == 0u) return;
	double x0 = cp->cmds[cp->n - 1u].x, y0 = cp->cmds[cp->n - 1u].y;
	for (int i = 1; i <= 16; i++) {
		double t = (double)i / 16.0, u = 1.0 - t;
		double px = u*u*u*x0 + 3.0*u*u*t*cp1x + 3.0*u*t*t*cp2x + t*t*t*x;
		double py = u*u*u*y0 + 3.0*u*u*t*cp1y + 3.0*u*t*t*cp2y + t*t*t*y;
		CGPathAddLineToPoint(p, m, px, py);
	}
}
void CGContextAddCurveToPoint(void *c, double cp1x, double cp1y, double cp2x, double cp2y, double x, double y) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx || ctx->npts == 0u) return;
	double x0 = ctx->pts[ctx->npts - 1u].x, y0 = ctx->pts[ctx->npts - 1u].y;
	for (int i = 1; i <= 16; i++) {
		double t = (double)i / 16.0, u = 1.0 - t;
		double px = u*u*u*x0 + 3.0*u*u*t*cp1x + 3.0*u*t*t*cp2x + t*t*t*x;
		double py = u*u*u*y0 + 3.0*u*u*t*cp1y + 3.0*u*t*t*cp2y + t*t*t*y;
		CGContextAddLineToPoint(c, px, py);
	}
}
void CGContextDrawLinearGradient(void *c, CGRect r, CGPoint p0, CGPoint p1, const uint8_t c0[4], const uint8_t c1[4]) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	double vx = p1.x - p0.x, vy = p1.y - p0.y, len2 = vx * vx + vy * vy;
	if (len2 <= 1e-6) { CGContextDrawLinearGradientH(c, r, c0, c1); return; }
	int x0 = (int)r.origin.x, y0 = (int)r.origin.y, x1 = x0 + (int)r.size.width, y1 = y0 + (int)r.size.height;
	for (int y = y0; y < y1; y++) {
		for (int x = x0; x < x1; x++) {
			double t = (((double)x - p0.x) * vx + ((double)y - p0.y) * vy) / len2;
			if (t < 0.0) t = 0.0; else if (t > 1.0) t = 1.0;
			uint8_t col[4];
			for (int k = 0; k < 4; k++) col[k] = (uint8_t)((double)c0[k] * (1.0 - t) + (double)c1[k] * t + 0.5);
			cg_blend_px(ctx, x, y, col);
		}
	}
}

@interface NSObject { void *_isa; }
+ (id)alloc;
+ (Class)class;
- (id)init;
- (void)dealloc;
@end
@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
@end
@interface NSArray : NSObject
+ (NSArray *)array;
- (void)addObject:(id)obj;
- (id)objectAtIndex:(NSUInteger)idx;
- (NSUInteger)count;
- (NSUInteger)indexOfObject:(id)obj;
@end
@interface NSMutableArray : NSArray
- (void)removeObjectAtIndex:(NSUInteger)idx;
@end
@interface NSNumber : NSObject
+ (NSNumber *)numberWithInt:(int)v;
- (int)intValue;
@end

@interface UIResponder : NSObject { BOOL _firstResp; }
- (BOOL)becomeFirstResponder;
- (BOOL)resignFirstResponder;
- (BOOL)isFirstResponder;
@end
@implementation UIResponder
- (BOOL)becomeFirstResponder { _firstResp = YES; return YES; }
- (BOOL)resignFirstResponder { _firstResp = NO; return YES; }
- (BOOL)isFirstResponder { return _firstResp; }
@end

struct fb0_user_row {
	uint32_t magic, op, y, geom_wh, nonzero_pixels, row_fnv1a, fb0_writes_after, shadow_fnv1a;
	uint8_t  be_rgb565[480];
};
struct input_live_pkt {
	uint32_t magic, gpio, pon_rt, pon_rsn, rtc, clo, chi, cfrq, seq, evseq, dtb, mpm;
};

static void glyph_5x7(char c, uint8_t rows[7]) {
	ios18_memset(rows, 0, 7);
	if (c >= 'a' && c <= 'z') c = (char)(c - 32);
	switch (c) {
	case 'A': rows[0]=0x04;rows[1]=0x0a;rows[2]=0x11;rows[3]=0x1f;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11;break;
	case 'B': rows[0]=0x1e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1e;rows[4]=0x11;rows[5]=0x11;rows[6]=0x1e;break;
	case 'C': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x10;rows[3]=0x10;rows[4]=0x10;rows[5]=0x11;rows[6]=0x0e;break;
	case 'D': rows[0]=0x1c;rows[1]=0x12;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x12;rows[6]=0x1c;break;
	case 'E': rows[0]=0x1f;rows[1]=0x10;rows[2]=0x10;rows[3]=0x1e;rows[4]=0x10;rows[5]=0x10;rows[6]=0x1f;break;
	case 'F': rows[0]=0x1f;rows[1]=0x10;rows[2]=0x10;rows[3]=0x1e;rows[4]=0x10;rows[5]=0x10;rows[6]=0x10;break;
	case 'G': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x10;rows[3]=0x17;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0f;break;
	case 'H': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1f;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11;break;
	case 'I': rows[0]=0x0e;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x0e;break;
	case 'J': rows[0]=0x07;rows[1]=0x02;rows[2]=0x02;rows[3]=0x02;rows[4]=0x12;rows[5]=0x12;rows[6]=0x0c;break;
	case 'K': rows[0]=0x11;rows[1]=0x12;rows[2]=0x14;rows[3]=0x18;rows[4]=0x14;rows[5]=0x12;rows[6]=0x11;break;
	case 'L': rows[0]=0x10;rows[1]=0x10;rows[2]=0x10;rows[3]=0x10;rows[4]=0x10;rows[5]=0x10;rows[6]=0x1f;break;
	case 'M': rows[0]=0x11;rows[1]=0x1b;rows[2]=0x15;rows[3]=0x15;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11;break;
	case 'N': rows[0]=0x11;rows[1]=0x19;rows[2]=0x15;rows[3]=0x13;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11;break;
	case 'O': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0e;break;
	case 'P': rows[0]=0x1e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1e;rows[4]=0x10;rows[5]=0x10;rows[6]=0x10;break;
	case 'Q': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x15;rows[5]=0x12;rows[6]=0x0d;break;
	case 'R': rows[0]=0x1e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1e;rows[4]=0x14;rows[5]=0x12;rows[6]=0x11;break;
	case 'S': rows[0]=0x0f;rows[1]=0x10;rows[2]=0x10;rows[3]=0x0e;rows[4]=0x01;rows[5]=0x01;rows[6]=0x1e;break;
	case 'T': rows[0]=0x1f;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x04;break;
	case 'U': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0e;break;
	case 'V': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x0a;rows[6]=0x04;break;
	case 'W': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x15;rows[4]=0x15;rows[5]=0x1b;rows[6]=0x11;break;
	case 'X': rows[0]=0x11;rows[1]=0x11;rows[2]=0x0a;rows[3]=0x04;rows[4]=0x0a;rows[5]=0x11;rows[6]=0x11;break;
	case 'Y': rows[0]=0x11;rows[1]=0x11;rows[2]=0x0a;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x04;break;
	case 'Z': rows[0]=0x1f;rows[1]=0x01;rows[2]=0x02;rows[3]=0x04;rows[4]=0x08;rows[5]=0x10;rows[6]=0x1f;break;
	case '0': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x13;rows[3]=0x15;rows[4]=0x19;rows[5]=0x11;rows[6]=0x0e;break;
	case '1': rows[0]=0x04;rows[1]=0x0c;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x0e;break;
	case '2': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x01;rows[3]=0x06;rows[4]=0x08;rows[5]=0x10;rows[6]=0x1f;break;
	case '3': rows[0]=0x1f;rows[1]=0x02;rows[2]=0x04;rows[3]=0x06;rows[4]=0x01;rows[5]=0x11;rows[6]=0x0e;break;
	case '4': rows[0]=0x02;rows[1]=0x06;rows[2]=0x0a;rows[3]=0x12;rows[4]=0x1f;rows[5]=0x02;rows[6]=0x02;break;
	case '5': rows[0]=0x1f;rows[1]=0x10;rows[2]=0x1e;rows[3]=0x01;rows[4]=0x01;rows[5]=0x11;rows[6]=0x0e;break;
	case '6': rows[0]=0x06;rows[1]=0x08;rows[2]=0x10;rows[3]=0x1e;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0e;break;
	case '7': rows[0]=0x1f;rows[1]=0x01;rows[2]=0x02;rows[3]=0x04;rows[4]=0x08;rows[5]=0x08;rows[6]=0x08;break;
	case '8': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x0e;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0e;break;
	case '9': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x0f;rows[4]=0x01;rows[5]=0x02;rows[6]=0x0c;break;
	case '-': rows[3]=0x1f;break;
	case '+': rows[1]=0x04;rows[2]=0x04;rows[3]=0x1f;rows[4]=0x04;rows[5]=0x04;break;
	case ':': rows[2]=0x04;rows[5]=0x04;break;
	case '.': rows[6]=0x04;break;
	case '/': rows[0]=0x01;rows[1]=0x02;rows[2]=0x02;rows[3]=0x04;rows[4]=0x08;rows[5]=0x08;rows[6]=0x10;break;
	case '!': rows[0]=0x04;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[6]=0x04;break;
	case '_': rows[6]=0x1f;break;
	default: break;
	}
}

@interface UIColor : NSObject { uint16_t _rgb565; uint32_t _rgba; }
+ (UIColor *)colorWithRGB565:(uint16_t)c;
+ (UIColor *)colorWithRed:(double)r green:(double)g blue:(double)b alpha:(double)a;
+ (UIColor *)blackColor;
+ (UIColor *)whiteColor;
+ (UIColor *)redColor;
+ (UIColor *)greenColor;
+ (UIColor *)blueColor;
+ (UIColor *)grayColor;
+ (UIColor *)clearColor;
+ (UIColor *)systemBlueColor;
+ (UIColor *)systemGreenColor;
+ (UIColor *)systemRedColor;
+ (UIColor *)systemOrangeColor;
+ (UIColor *)systemGrayColor;
+ (UIColor *)systemBackgroundColor;
+ (UIColor *)labelColor;
+ (UIColor *)secondaryLabelColor;
- (BOOL)getRed:(double *)r green:(double *)g blue:(double *)b alpha:(double *)a;
- (uint16_t)rgb565;
@end
@implementation UIColor
static UIColor *mk_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
	UIColor *u = [[UIColor alloc] init];
	if (u) {
		u->_rgba = ((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
		u->_rgb565 = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
	}
	return u;
}
+ (UIColor *)colorWithRGB565:(uint16_t)c {
	uint8_t r = (uint8_t)(((c >> 11) & 31u) * 255u / 31u);
	uint8_t g = (uint8_t)(((c >> 5) & 63u) * 255u / 63u);
	uint8_t b = (uint8_t)((c & 31u) * 255u / 31u);
	UIColor *u = mk_rgba(r, g, b, 255u);
	if (u) u->_rgb565 = c;
	return u;
}
+ (UIColor *)colorWithRed:(double)r green:(double)g blue:(double)b alpha:(double)a {
	if (r < 0.0) r = 0.0; else if (r > 1.0) r = 1.0;
	if (g < 0.0) g = 0.0; else if (g > 1.0) g = 1.0;
	if (b < 0.0) b = 0.0; else if (b > 1.0) b = 1.0;
	if (a < 0.0) a = 0.0; else if (a > 1.0) a = 1.0;
	return mk_rgba((uint8_t)(r * 255.0), (uint8_t)(g * 255.0), (uint8_t)(b * 255.0), (uint8_t)(a * 255.0));
}
+ (UIColor *)blackColor { return mk_rgba(0, 0, 0, 255); }
+ (UIColor *)whiteColor { return mk_rgba(255, 255, 255, 255); }
+ (UIColor *)redColor { return mk_rgba(255, 0, 0, 255); }
+ (UIColor *)greenColor { return mk_rgba(0, 255, 0, 255); }
+ (UIColor *)blueColor { return mk_rgba(0, 0, 255, 255); }
+ (UIColor *)grayColor { return mk_rgba(132, 132, 132, 255); }
+ (UIColor *)clearColor { return mk_rgba(0, 0, 0, 0); }
+ (UIColor *)systemBlueColor { return mk_rgba(0, 122, 255, 255); }
+ (UIColor *)systemGreenColor { return mk_rgba(52, 199, 89, 255); }
+ (UIColor *)systemRedColor { return mk_rgba(255, 59, 48, 255); }
+ (UIColor *)systemOrangeColor { return mk_rgba(255, 149, 0, 255); }
+ (UIColor *)systemGrayColor { return mk_rgba(142, 142, 147, 255); }
+ (UIColor *)systemBackgroundColor { return mk_rgba(0, 0, 0, 255); }
+ (UIColor *)labelColor { return mk_rgba(255, 255, 255, 255); }
+ (UIColor *)secondaryLabelColor { return mk_rgba(174, 174, 178, 255); }
- (BOOL)getRed:(double *)r green:(double *)g blue:(double *)b alpha:(double *)a {
	if (r) *r = (double)((_rgba >> 16) & 255u) / 255.0;
	if (g) *g = (double)((_rgba >> 8) & 255u) / 255.0;
	if (b) *b = (double)(_rgba & 255u) / 255.0;
	if (a) *a = (double)((_rgba >> 24) & 255u) / 255.0;
	return YES;
}
- (uint16_t)rgb565 { return _rgb565; }
@end

@interface UIFont : NSObject { double _size; BOOL _bold; }
+ (UIFont *)systemFontOfSize:(double)sz;
+ (UIFont *)boldSystemFontOfSize:(double)sz;
- (double)pointSize;
- (NSString *)familyName;
- (BOOL)isBold;
@end
@implementation UIFont
+ (UIFont *)systemFontOfSize:(double)sz { UIFont *f = [[UIFont alloc] init]; if (f) { f->_size = sz; f->_bold = NO; } return f; }
+ (UIFont *)boldSystemFontOfSize:(double)sz { UIFont *f = [[UIFont alloc] init]; if (f) { f->_size = sz; f->_bold = YES; } return f; }
- (double)pointSize { return _size; }
- (NSString *)familyName { return @".AppleSystemUIFont"; }
- (BOOL)isBold { return _bold; }
@end

@interface UIScreen : NSObject
+ (UIScreen *)mainScreen;
- (int)width;
- (int)height;
- (double)scale;
@end
static UIScreen *g_screen = (UIScreen *)0;
@implementation UIScreen
+ (UIScreen *)mainScreen { if (!g_screen) g_screen = [[UIScreen alloc] init]; return g_screen; }
- (int)width { return 240; }
- (int)height { return 320; }
- (double)scale { return 1.0; }
@end

@interface UIDevice : NSObject
+ (UIDevice *)currentDevice;
- (NSString *)systemName;
- (NSString *)systemVersion;
- (NSString *)model;
- (NSString *)name;
@end
static UIDevice *g_dev = (UIDevice *)0;
@implementation UIDevice
+ (UIDevice *)currentDevice { if (!g_dev) g_dev = [[UIDevice alloc] init]; return g_dev; }
- (NSString *)systemName { return [NSString stringWithUTF8String:"iOS"]; }
- (NSString *)systemVersion {
	char pv[32]; size_t len = sizeof(pv); ios18_memset(pv, 0, sizeof(pv));
	if (sysctlbyname("kern.osproductversion", pv, &len, (void *)0, 0ul) != 0) return [NSString stringWithUTF8String:"18.0"];
	return [NSString stringWithUTF8String:pv];
}
- (NSString *)model { return [NSString stringWithUTF8String:"MSM8909"]; }
- (NSString *)name { return [NSString stringWithUTF8String:"Ctyon A3+"]; }
@end

@interface CALayer : NSObject {
	UIColor *_bgColor;
	UIColor *_borderColor;
	int _borderWidth;
	int _cornerRadius;
	BOOL _hidden;
	BOOL _masksToBounds;
	double _opacity;
	NSMutableArray *_sublayers;
	CGAffineTransform _transform;
}
- (void)setBackgroundColor:(UIColor *)c;
- (UIColor *)backgroundColor;
- (void)setBorderColor:(UIColor *)c;
- (void)setBorderWidth:(int)w;
- (int)borderWidth;
- (void)setCornerRadius:(int)r;
- (int)cornerRadius;
- (void)setHidden:(BOOL)h;
- (BOOL)hidden;
- (void)setOpacity:(double)o;
- (double)opacity;
- (void)setMasksToBounds:(BOOL)m;
- (BOOL)masksToBounds;
- (void)setAffineTransform:(CGAffineTransform)t;
- (CGAffineTransform)affineTransform;
- (void)addSublayer:(CALayer *)sub;
- (NSArray *)sublayers;
@end
@implementation CALayer
- (id)init {
	self = [super init];
	if (self) { _opacity = 1.0; _transform = CGAffineTransformIdentity; _sublayers = (NSMutableArray *)[NSMutableArray array]; }
	return self;
}
- (void)setBackgroundColor:(UIColor *)c { _bgColor = c; }
- (UIColor *)backgroundColor { return _bgColor; }
- (void)setBorderColor:(UIColor *)c { _borderColor = c; }
- (void)setBorderWidth:(int)w { _borderWidth = w; }
- (int)borderWidth { return _borderWidth; }
- (void)setCornerRadius:(int)r { _cornerRadius = r; }
- (int)cornerRadius { return _cornerRadius; }
- (void)setHidden:(BOOL)h { _hidden = h; }
- (BOOL)hidden { return _hidden; }
- (void)setOpacity:(double)o { _opacity = o; }
- (double)opacity { return _opacity; }
- (void)setMasksToBounds:(BOOL)m { _masksToBounds = m; }
- (BOOL)masksToBounds { return _masksToBounds; }
- (void)setAffineTransform:(CGAffineTransform)t { _transform = t; }
- (CGAffineTransform)affineTransform { return _transform; }
- (void)addSublayer:(CALayer *)sub { if (sub) [_sublayers addObject:sub]; }
- (NSArray *)sublayers { return _sublayers; }
@end

@interface UIGestureRecognizer : NSObject {
	id _target;
	SEL _action;
	BOOL _enabled;
}
- (id)initWithTarget:(id)target action:(SEL)action;
- (void)setEnabled:(BOOL)e;
- (BOOL)enabled;
- (int)fire;
@end
@implementation UIGestureRecognizer
- (id)initWithTarget:(id)target action:(SEL)action {
	self = [super init]; if (self) { _target = target; _action = action; _enabled = YES; } return self;
}
- (void)setEnabled:(BOOL)e { _enabled = e; }
- (BOOL)enabled { return _enabled; }
- (int)fire {
	if (_enabled && _target && _action) { uik_msg1(_target, _action, self); return 1; }
	return 0;
}
@end
@interface UITapGestureRecognizer : UIGestureRecognizer
@end
@implementation UITapGestureRecognizer
@end

@interface UITouch : NSObject { int _x, _y, _phase; }
+ (UITouch *)touchAtX:(int)x y:(int)y phase:(int)p;
- (int)locationX;
- (int)locationY;
- (int)phase;
@end
@implementation UITouch
+ (UITouch *)touchAtX:(int)x y:(int)y phase:(int)p {
	UITouch *t = [[UITouch alloc] init]; if (t) { t->_x = x; t->_y = y; t->_phase = p; } return t;
}
- (int)locationX { return _x; }
- (int)locationY { return _y; }
- (int)phase { return _phase; }
@end

@interface CGContext : NSObject { uint8_t _buf[16 * 480]; }
- (void)clear:(uint16_t)rgb565;
- (void)fillRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c;
- (void)strokeRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c;
- (void)drawText:(const char *)s x:(int)x y:(int)y color:(uint16_t)fg scale:(int)sc;
- (void)blitRGB565:(const uint16_t *)px x:(int)x y:(int)y w:(int)w h:(int)h maxW:(int)mw maxH:(int)mh;
- (int)presentAndVerify;
@end
@implementation CGContext
static void put_px(uint8_t *buf, int x, int y, uint16_t c) {
	if (x < 0 || x >= 240 || y < 0 || y >= 16) return;
	uint8_t *p = buf + y * 480 + x * 2;
	p[0] = (uint8_t)(c >> 8); p[1] = (uint8_t)(c & 0xffu);
}
- (void)clear:(uint16_t)rgb565 {
	for (int y = 0; y < 16; y++) for (int x = 0; x < 240; x++) put_px(_buf, x, y, rgb565);
}
- (void)fillRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c {
	for (int yy = y; yy < y + h; yy++) for (int xx = x; xx < x + w; xx++) put_px(_buf, xx, yy, c);
}
- (void)strokeRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c {
	for (int xx = x; xx < x + w; xx++) { put_px(_buf, xx, y, c); put_px(_buf, xx, y + h - 1, c); }
	for (int yy = y; yy < y + h; yy++) { put_px(_buf, x, yy, c); put_px(_buf, x + w - 1, yy, c); }
}
- (void)drawText:(const char *)s x:(int)x y:(int)y color:(uint16_t)fg scale:(int)sc {
	if (!s) return; if (sc < 1) sc = 1; int cx = x;
	for (size_t i = 0; s[i] && cx + 5 * sc < 240; i++) {
		uint8_t rows[7]; glyph_5x7(s[i], rows);
		for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++)
			if (rows[ry] & (1u << (4 - rx)))
				for (int sy = 0; sy < sc; sy++) for (int sx = 0; sx < sc; sx++)
					put_px(_buf, cx + rx * sc + sx, y + ry * sc + sy, fg);
		cx += 6 * sc;
	}
}
- (void)blitRGB565:(const uint16_t *)px x:(int)x y:(int)y w:(int)w h:(int)h maxW:(int)mw maxH:(int)mh {
	if (!px) return;
	for (int yy = 0; yy < h && yy < mh; yy++)
		for (int xx = 0; xx < w && xx < mw; xx++)
			put_px(_buf, x + xx, y + yy, px[yy * w + xx]);
}
- (int)presentAndVerify {
	extern int flock(int fd, int op);
	int lk = sys_open("/tmp/.fb0.lk", 0x0202 /* O_RDWR|O_CREAT */, 0644);
	if (lk >= 0) (void)flock(lk, 2 /* LOCK_EX */);
	int fb = sys_open("/dev/fb0", 2, 0);
	if (fb < 0) { if (lk >= 0) { (void)flock(lk, 8); sys_close(lk); } return -1; }
	struct fb0_user_row row;
	uint32_t expected_fnv = ios18_fnv1a(_buf, 16u * 480u);
	for (uint32_t y = 0u; y < 16u; y++) {
		ios18_memset(&row, 0, sizeof(row)); row.op = 1u; row.y = 240u + y;
		ios18_memcpy(row.be_rgb565, _buf + y * 480u, 480u);
		if (sys_ioctl(fb, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) { sys_close(fb); if (lk >= 0) { (void)flock(lk, 8); sys_close(lk); } return -2; }
	}
	uint8_t *rb = (uint8_t *)ios18_malloc(16u * 480u);
	if (!rb) { sys_close(fb); if (lk >= 0) { (void)flock(lk, 8); sys_close(lk); } return -3; }
	for (uint32_t y = 0u; y < 16u; y++) {
		ios18_memset(&row, 0, sizeof(row)); row.op = 2u; row.y = 240u + y;
		if (sys_ioctl(fb, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) { ios18_free(rb); sys_close(fb); if (lk >= 0) { (void)flock(lk, 8); sys_close(lk); } return -4; }
		ios18_memcpy(rb + y * 480u, row.be_rgb565, 480u);
	}
	uint32_t got_fnv = ios18_fnv1a(rb, 16u * 480u);
	ios18_free(rb); sys_close(fb);
	if (lk >= 0) { (void)flock(lk, 8 /* LOCK_UN */); sys_close(lk); }
	return (got_fnv == expected_fnv) ? 0 : -5;
}
@end

@interface UIView : UIResponder {
	int _x, _y, _w, _h;
	NSInteger _tag;
	BOOL _hidden;
	double _alpha;
	BOOL _needsLayout;
	UIColor *_bg;
	CALayer *_layer;
	UIView *_superview;
	NSMutableArray *_subviews;
	NSArray *_gestures;
}
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (void)setFrame:(CGRect)r;
- (CGRect)frame;
- (int)frameX;
- (int)frameY;
- (int)frameW;
- (int)frameH;
- (void)setAlpha:(double)a;
- (double)alpha;
- (CALayer *)layer;
- (void)addGestureRecognizer:(UIGestureRecognizer *)gr;
- (int)fireGestures;
- (void)setBackgroundColor:(UIColor *)c;
- (void)setTag:(NSInteger)t;
- (NSInteger)tag;
- (void)setHidden:(BOOL)h;
- (UIView *)superview;
- (NSArray *)subviews;
- (void)addSubview:(UIView *)v;
- (void)removeFromSuperview;
- (void)setNeedsLayout;
- (void)layoutIfNeeded;
- (void)layoutSubviews;
- (UIView *)viewWithTag:(NSInteger)t;
- (UIView *)hitTestX:(int)x y:(int)y;
- (void)drawInContext:(CGContext *)ctx;
+ (void)animateWithDuration:(double)dur animations:(void (^)(void))anim completion:(void (^)(BOOL finished))comp;
@end
@implementation UIView
- (id)init {
	self = [super init];
	if (self) { _subviews = (NSMutableArray *)[NSMutableArray array]; _gestures = [NSArray array]; _alpha = 1.0; }
	return self;
}
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h { _x = x; _y = y; _w = w; _h = h; }
- (void)setFrame:(CGRect)r { _x = (int)r.origin.x; _y = (int)r.origin.y; _w = (int)r.size.width; _h = (int)r.size.height; }
- (CGRect)frame { CGRect r = { { (double)_x, (double)_y }, { (double)_w, (double)_h } }; return r; }
- (int)frameX { return _x; }
- (int)frameY { return _y; }
- (int)frameW { return _w; }
- (int)frameH { return _h; }
- (void)setAlpha:(double)a { if (a < 0.0) a = 0.0; else if (a > 1.0) a = 1.0; _alpha = a; }
- (double)alpha { return _alpha; }
- (CALayer *)layer { if (!_layer) _layer = [[CALayer alloc] init]; return _layer; }
- (void)addGestureRecognizer:(UIGestureRecognizer *)gr { if (gr) [_gestures addObject:gr]; }
- (int)fireGestures {
	int fired = 0; NSUInteger n = [_gestures count];
	for (NSUInteger i = 0; i < n; i++) fired += [(UIGestureRecognizer *)[_gestures objectAtIndex:i] fire];
	return fired;
}
- (void)setBackgroundColor:(UIColor *)c { _bg = c; }
- (void)setTag:(NSInteger)t { _tag = t; }
- (NSInteger)tag { return _tag; }
- (void)setHidden:(BOOL)h { _hidden = h; }
- (UIView *)superview { return _superview; }
- (NSArray *)subviews { return _subviews; }
- (void)addSubview:(UIView *)v {
	if (!v) return;
	if (v->_superview && v->_superview != self) [v removeFromSuperview];
	v->_superview = self;
	[_subviews addObject:v];
}
- (void)removeFromSuperview {
	UIView *sup = _superview;
	if (!sup) return;
	_superview = (UIView *)0;
	NSUInteger n = [sup->_subviews count];
	for (NSUInteger i = 0; i < n; i++) {
		if ([sup->_subviews objectAtIndex:i] == self) { [sup->_subviews removeObjectAtIndex:i]; break; }
	}
}
- (void)setNeedsLayout { _needsLayout = YES; }
- (void)layoutIfNeeded { if (_needsLayout) { _needsLayout = NO; [self layoutSubviews]; } }
- (void)layoutSubviews {}
- (UIView *)viewWithTag:(NSInteger)t {
	if (_tag == t) return self;
	NSUInteger n = [_subviews count];
	for (NSUInteger i = 0; i < n; i++) {
		UIView *hit = [(UIView *)[_subviews objectAtIndex:i] viewWithTag:t];
		if (hit) return hit;
	}
	return (UIView *)0;
}
- (UIView *)hitTestX:(int)x y:(int)y {
	if (_hidden || _alpha <= 0.01 || (_layer && [_layer hidden]) || x < _x || x >= _x + _w || y < _y || y >= _y + _h) return (UIView *)0;
	NSUInteger n = [_subviews count];
	for (int i = (int)n - 1; i >= 0; i--) {
		UIView *hit = [(UIView *)[_subviews objectAtIndex:(NSUInteger)i] hitTestX:x y:y];
		if (hit) return hit;
	}
	return self;
}
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden || _alpha <= 0.01 || (_layer && [_layer hidden])) return;
	UIColor *bg = _bg ? _bg : (_layer ? [_layer backgroundColor] : (UIColor *)0);
	int cr = _layer ? [_layer cornerRadius] : 0;
	if (bg) {
		uint16_t col = [bg rgb565];
		if (cr > 0 && _w > 4 && _h > 4) {
			[ctx fillRectX:_x + 1 y:_y w:_w - 2 h:1 color:col];
			[ctx fillRectX:_x y:_y + 1 w:_w h:_h - 2 color:col];
			[ctx fillRectX:_x + 1 y:_y + _h - 1 w:_w - 2 h:1 color:col];
		} else {
			[ctx fillRectX:_x y:_y w:_w h:_h color:col];
		}
	}
	if (_layer && [_layer borderWidth] > 0) [ctx strokeRectX:_x y:_y w:_w h:_h color:0xffffu];
	NSUInteger n = [_subviews count];
	for (NSUInteger i = 0; i < n; i++) [(UIView *)[_subviews objectAtIndex:i] drawInContext:ctx];
}
+ (void)animateWithDuration:(double)dur animations:(void (^)(void))anim completion:(void (^)(BOOL finished))comp {
	(void)dur;
	if (anim) anim();
	if (comp) comp(YES);
}
@end

@interface UIControl : UIView {
	id _target;
	SEL _action;
	uint32_t _events;
}
- (void)addTarget:(id)target action:(SEL)action forControlEvents:(uint32_t)events;
- (int)sendActionsForControlEvents:(uint32_t)events;
@end
@implementation UIControl
- (void)addTarget:(id)target action:(SEL)action forControlEvents:(uint32_t)events {
	_target = target; _action = action; _events = events;
}
- (int)sendActionsForControlEvents:(uint32_t)events {
	if (_target && _action && (_events & events)) {
		(void)((id (*)(id, SEL, id))objc_msgSend)(_target, _action, self);
		return 1;
	}
	return 0;
}
@end

@interface UILabel : UIView { NSString *_text; UIColor *_textColor; }
- (void)setText:(NSString *)t;
- (void)setTextColor:(UIColor *)c;
- (NSString *)text;
@end
@implementation UILabel
- (void)setText:(NSString *)t { _text = t; }
- (void)setTextColor:(UIColor *)c { _textColor = c; }
- (NSString *)text { return _text; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	[super drawInContext:ctx];
	if (_text) [ctx drawText:[_text UTF8String] x:_x + 3 y:_y + 4 color:(_textColor ? [_textColor rgb565] : 0xffffu) scale:1];
}
@end

@interface UIButton : UIControl { NSString *_title; BOOL _selected; }
- (void)setTitle:(NSString *)t;
- (void)setSelected:(BOOL)s;
@end
@implementation UIButton
- (void)setTitle:(NSString *)t { _title = t; }
- (void)setSelected:(BOOL)s { _selected = s; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	[ctx fillRectX:_x y:_y w:_w h:_h color:(_selected ? 0x05ffu : 0x0015u)];
	[ctx strokeRectX:_x y:_y w:_w h:_h color:0xffffu];
	if (_title) [ctx drawText:[_title UTF8String] x:_x + 6 y:_y + 3 color:0xffffu scale:1];
}
@end

@interface UIImage : NSObject { uint16_t *_pixels; int _w, _h; }
+ (UIImage *)imageWithRGB565Pixels:(const uint16_t *)px width:(int)w height:(int)h;
+ (UIImage *)imageWithCGImage:(void *)cgImg;
- (int)width;
- (int)height;
- (const uint16_t *)pixels;
@end
@implementation UIImage
+ (UIImage *)imageWithRGB565Pixels:(const uint16_t *)px width:(int)w height:(int)h {
	if (!px || w <= 0 || h <= 0 || w > 240 || h > 16) return (UIImage *)0;
	UIImage *im = [[UIImage alloc] init]; if (!im) return im;
	size_t nb = (size_t)(w * h) * 2ul;
	im->_pixels = (uint16_t *)ios18_malloc(nb);
	if (!im->_pixels) return (UIImage *)0;
	ios18_memcpy(im->_pixels, px, nb); im->_w = w; im->_h = h;
	return im;
}
+ (UIImage *)imageWithCGImage:(void *)cgImg {
	struct cg_image *ci = (struct cg_image *)cgImg;
	if (!ci || !ci->rgba || ci->w == 0ul || ci->h == 0ul || ci->w > 240ul || ci->h > 16ul) return (UIImage *)0;
	UIImage *im = [[UIImage alloc] init]; if (!im) return im;
	size_t n = ci->w * ci->h;
	im->_pixels = (uint16_t *)ios18_malloc(n * 2ul);
	if (!im->_pixels) return (UIImage *)0;
	for (size_t i = 0; i < n; i++) {
		uint8_t r = ci->rgba[i * 4ul + 0ul], g = ci->rgba[i * 4ul + 1ul], b = ci->rgba[i * 4ul + 2ul];
		im->_pixels[i] = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
	}
	im->_w = (int)ci->w; im->_h = (int)ci->h;
	return im;
}
- (int)width { return _w; }
- (int)height { return _h; }
- (const uint16_t *)pixels { return _pixels; }
@end

@interface UIImageView : UIView { UIImage *_image; }
- (void)setImage:(UIImage *)img;
@end
@implementation UIImageView
- (void)setImage:(UIImage *)img { _image = img; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	[super drawInContext:ctx];
	if (_image && [_image pixels]) {
		[ctx blitRGB565:[_image pixels] x:_x y:_y w:[_image width] h:[_image height] maxW:_w maxH:_h];
	}
}
@end

@interface UISwitch : UIControl { BOOL _on; }
- (void)setOn:(BOOL)on;
- (BOOL)isOn;
@end
@implementation UISwitch
- (void)setOn:(BOOL)on { _on = on; }
- (BOOL)isOn { return _on; }
- (int)handleTapAtX:(int)x y:(int)y {
	(void)x; (void)y; _on = _on ? NO : YES;
	return [self sendActionsForControlEvents:0x1000u /* UIControlEventValueChanged */];
}
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	[ctx fillRectX:_x y:_y w:_w h:_h color:(_on ? 0x3666u : 0x4208u)];
	int kw = (_h > 4) ? (_h - 4) : 4, kx = _on ? (_x + _w - kw - 2) : (_x + 2);
	[ctx fillRectX:kx y:_y + 2 w:kw h:kw color:0xffffu];
}
@end

@interface UISlider : UIControl { double _value; }
- (void)setValue:(double)v;
- (double)value;
@end
@implementation UISlider
- (void)setValue:(double)v { if (v < 0.0) v = 0.0; else if (v > 1.0) v = 1.0; _value = v; }
- (double)value { return _value; }
- (int)handleTapAtX:(int)x y:(int)y {
	(void)y;
	if (_w > 0) [self setValue:(double)(x - _x) / (double)_w];
	return [self sendActionsForControlEvents:0x1000u];
}
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	int cy = _y + _h / 2;
	[ctx fillRectX:_x y:cy - 1 w:_w h:2 color:0x8410u];
	int fw = (int)(_value * (double)_w);
	[ctx fillRectX:_x y:cy - 1 w:fw h:2 color:0x03dfu];
	[ctx fillRectX:_x + fw - 2 y:_y + 1 w:5 h:(_h > 2 ? _h - 2 : 2) color:0xffffu];
}
@end

@interface UIProgressView : UIView { double _progress; }
- (void)setProgress:(double)p;
- (double)progress;
@end
@implementation UIProgressView
- (void)setProgress:(double)p { if (p < 0.0) p = 0.0; else if (p > 1.0) p = 1.0; _progress = p; }
- (double)progress { return _progress; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	[ctx fillRectX:_x y:_y w:_w h:_h color:0x2104u];
	[ctx fillRectX:_x y:_y w:(int)(_progress * (double)_w) h:_h color:0x07ffu];
}
@end

@interface UIBarButtonItem : NSObject { NSString *_title; id _target; SEL _action; }
- (id)initWithTitle:(NSString *)t style:(NSInteger)st target:(id)tgt action:(SEL)act;
- (NSString *)title;
- (int)performAction;
@end
@implementation UIBarButtonItem
- (id)initWithTitle:(NSString *)t style:(NSInteger)st target:(id)tgt action:(SEL)act {
	(void)st; self = [super init];
	if (self) { _title = t; _target = tgt; _action = act; }
	return self;
}
- (NSString *)title { return _title; }
- (int)performAction {
	if (_target && _action) { ((void (*)(id, SEL, id))objc_msgSend)(_target, _action, self); return 1; }
	return 0;
}
@end

@interface UINavigationItem : NSObject {
	NSString *_title;
	UIBarButtonItem *_left, *_right;
}
- (void)setTitle:(NSString *)t;
- (NSString *)title;
- (void)setLeftBarButtonItem:(UIBarButtonItem *)b;
- (UIBarButtonItem *)leftBarButtonItem;
- (void)setRightBarButtonItem:(UIBarButtonItem *)b;
- (UIBarButtonItem *)rightBarButtonItem;
@end
@implementation UINavigationItem
- (void)setTitle:(NSString *)t { _title = t; }
- (NSString *)title { return _title; }
- (void)setLeftBarButtonItem:(UIBarButtonItem *)b { _left = b; }
- (UIBarButtonItem *)leftBarButtonItem { return _left; }
- (void)setRightBarButtonItem:(UIBarButtonItem *)b { _right = b; }
- (UIBarButtonItem *)rightBarButtonItem { return _right; }
@end

@class UINavigationController;
@interface UIViewController : UIResponder {
	UIView *_view;
	NSString *_title;
	UINavigationController *_nav;
	UIViewController *_presented;
	UINavigationItem *_navItem;
	BOOL _loaded;
}
- (UIView *)view;
- (void)setTitle:(NSString *)t;
- (NSString *)title;
- (UINavigationItem *)navigationItem;
- (void)viewDidLoad;
- (void)viewWillAppear:(BOOL)animated;
- (void)viewDidAppear:(BOOL)animated;
- (void)viewWillDisappear:(BOOL)animated;
- (void)viewDidDisappear:(BOOL)animated;
- (void)setNavigationController:(UINavigationController *)nav;
- (UINavigationController *)navigationController;
- (void)presentViewController:(UIViewController *)vc animated:(BOOL)anim completion:(id)comp;
- (void)dismissViewControllerAnimated:(BOOL)anim completion:(id)comp;
- (UIViewController *)presentedViewController;
@end
@implementation UIViewController
- (UIView *)view {
	if (!_view) {
		_view = [[UIView alloc] init];
		[_view setFrameX:0 y:0 w:240 h:16];
		if (!_loaded) { _loaded = YES; [self viewDidLoad]; }
	}
	return _view;
}
- (void)setTitle:(NSString *)t { _title = t; if (_navItem && ![_navItem title]) [_navItem setTitle:t]; }
- (NSString *)title { return _title; }
- (UINavigationItem *)navigationItem {
	if (!_navItem) { _navItem = [[UINavigationItem alloc] init]; if (_title) [_navItem setTitle:_title]; }
	return _navItem;
}
- (void)viewDidLoad {}
- (void)viewWillAppear:(BOOL)animated { (void)animated; }
- (void)viewDidAppear:(BOOL)animated { (void)animated; }
- (void)viewWillDisappear:(BOOL)animated { (void)animated; }
- (void)viewDidDisappear:(BOOL)animated { (void)animated; }
- (void)setNavigationController:(UINavigationController *)nav { _nav = nav; }
- (UINavigationController *)navigationController { return _nav; }
- (void)presentViewController:(UIViewController *)vc animated:(BOOL)anim completion:(id)comp {
	if (!vc) return;
	[self viewWillDisappear:anim];
	_presented = vc;
	(void)[vc view]; [vc viewWillAppear:anim]; [vc viewDidAppear:anim];
	[self viewDidDisappear:anim];
	if (comp) ((void (^)(void))comp)();
}
- (void)dismissViewControllerAnimated:(BOOL)anim completion:(id)comp {
	UIViewController *old = _presented;
	if (old) { [old viewWillDisappear:anim]; }
	[self viewWillAppear:anim];
	_presented = (UIViewController *)0;
	if (old) { [old viewDidDisappear:anim]; }
	[self viewDidAppear:anim];
	if (comp) ((void (^)(void))comp)();
}
- (UIViewController *)presentedViewController { return _presented; }
@end

@interface UINavigationBar : UIView { UINavigationItem *_topItem; }
- (void)setTopItem:(UINavigationItem *)it;
- (UINavigationItem *)topItem;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UINavigationBar
- (void)setTopItem:(UINavigationItem *)it { _topItem = it; }
- (UINavigationItem *)topItem { return _topItem; }
- (void)drawInContext:(CGContext *)ctx {
	[ctx fillRectX:_x y:_y w:_w h:_h color:0x0015u];
	if (_topItem) {
		if ([_topItem title]) [ctx drawText:[[_topItem title] UTF8String] x:_x + 4 y:_y + 1 color:0xffffu scale:1];
		if ([_topItem rightBarButtonItem] && [[_topItem rightBarButtonItem] title])
			[ctx drawText:[[[_topItem rightBarButtonItem] title] UTF8String] x:_x + _w - 36 y:_y + 1 color:0x07ffu scale:1];
	}
}
@end

@interface UINavigationController : UIViewController {
	NSArray *_stack;
	UINavigationBar *_navBar;
}
- (id)initWithRootViewController:(UIViewController *)root;
- (void)pushViewController:(UIViewController *)vc animated:(BOOL)anim;
- (UIViewController *)popViewControllerAnimated:(BOOL)anim;
- (UIViewController *)topViewController;
- (NSArray *)viewControllers;
- (UINavigationBar *)navigationBar;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UINavigationController
- (id)initWithRootViewController:(UIViewController *)root {
	self = [super init];
	if (self) {
		_stack = [NSArray array];
		_navBar = [[UINavigationBar alloc] init];
		[_navBar setFrameX:0 y:0 w:240 h:9];
		if (root) [self pushViewController:root animated:NO];
	}
	return self;
}
- (void)pushViewController:(UIViewController *)vc animated:(BOOL)anim {
	if (!vc) return;
	UIViewController *prev = [self topViewController];
	if (prev) [prev viewWillDisappear:anim];
	[vc setNavigationController:self];
	[_stack addObject:vc];
	[_navBar setTopItem:[vc navigationItem]];
	(void)[vc view]; [vc viewWillAppear:anim]; [vc viewDidAppear:anim];
	if (prev) [prev viewDidDisappear:anim];
}
- (UIViewController *)popViewControllerAnimated:(BOOL)anim {
	NSUInteger n = [_stack count];
	if (n <= 1ul) return (UIViewController *)0;
	UIViewController *top = (UIViewController *)[_stack objectAtIndex:n - 1ul];
	[top viewWillDisappear:anim];
	NSArray *ns = [NSArray array];
	for (NSUInteger i = 0; i + 1ul < n; i++) [ns addObject:[_stack objectAtIndex:i]];
	_stack = ns;
	UIViewController *nt = [self topViewController];
	if (nt) { [_navBar setTopItem:[nt navigationItem]]; [nt viewWillAppear:anim]; [nt viewDidAppear:anim]; }
	[top viewDidDisappear:anim];
	return top;
}
- (UIViewController *)topViewController {
	NSUInteger n = [_stack count];
	return n ? (UIViewController *)[_stack objectAtIndex:n - 1ul] : (UIViewController *)0;
}
- (NSArray *)viewControllers { return _stack; }
- (UINavigationBar *)navigationBar { return _navBar; }
- (void)drawInContext:(CGContext *)ctx {
	UIViewController *top = [self topViewController];
	if (top) [[top view] drawInContext:ctx];
	[_navBar setTopItem:(top ? [top navigationItem] : (UINavigationItem *)0)];
	[_navBar drawInContext:ctx];
}
@end

@interface UIWindow : UIView { UIView *_root; UIViewController *_rootVC; }
- (void)setRootView:(UIView *)v;
- (void)setRootViewController:(UIViewController *)vc;
- (int)dispatchTouch:(UITouch *)touch;
- (int)renderAndVerifyOnFB0;
@end
@implementation UIWindow
- (void)setRootView:(UIView *)v { _root = v; }
- (void)setRootViewController:(UIViewController *)vc {
	_rootVC = vc;
	if (vc) { [vc viewWillAppear:NO]; _root = [vc view]; [vc viewDidAppear:NO]; }
}
- (int)dispatchTouch:(UITouch *)touch {
	UIView *root = _root;
	if (_rootVC && ((int (*)(id, SEL, SEL))objc_msgSend)(_rootVC, (SEL)"respondsToSelector:", (SEL)"topViewController")) {
		UIViewController *top = (UIViewController *)objc_msgSend(_rootVC, (SEL)"topViewController");
		if (top) root = [top view];
	}
	if (!root || !touch) return 0;
	int tx = [touch locationX], ty = [touch locationY];
	if (_rootVC && ty >= 10 && ((int (*)(id, SEL, SEL))objc_msgSend)(_rootVC, (SEL)"respondsToSelector:", (SEL)"handleTabTapAtX:y:")) {
		return (int)(size_t)((id (*)(id, SEL, int, int))objc_msgSend)(_rootVC, (SEL)"handleTabTapAtX:y:", tx, ty);
	}
	UIView *hit = [root hitTestX:tx y:ty];
	if (!hit) return 0;
	int total = [hit fireGestures];
	SEL tapSel = (SEL)"handleTapAtX:y:";
	if (((int (*)(id, SEL, SEL))objc_msgSend)(hit, (SEL)"respondsToSelector:", tapSel)) {
		total += (int)(size_t)((id (*)(id, SEL, int, int))objc_msgSend)(hit, tapSel, tx, ty);
	} else {
		total += [((UIControl *)hit) sendActionsForControlEvents:0x40u /* UIControlEventTouchUpInside */];
	}
	return total;
}
- (int)renderAndVerifyOnFB0 {
	CGContext *ctx = [[CGContext alloc] init]; if (!ctx) return -1;
	[ctx clear:0x0008u];
	[ctx strokeRectX:0 y:0 w:240 h:16 color:0x07ffu];
	if (_rootVC && ((int (*)(id, SEL, SEL))objc_msgSend)(_rootVC, (SEL)"respondsToSelector:", (SEL)"drawInContext:")) {
		((void (*)(id, SEL, CGContext *))objc_msgSend)(_rootVC, (SEL)"drawInContext:", ctx);
	} else if (_root) {
		[_root drawInContext:ctx];
	}
	return [ctx presentAndVerify];
}
@end

@interface UITextField : UIControl {
	NSString *_text;
	NSString *_placeholder;
	UIColor *_textColor;
}
- (void)setText:(NSString *)t;
- (NSString *)text;
- (void)setPlaceholder:(NSString *)p;
- (NSString *)placeholder;
- (void)setTextColor:(UIColor *)c;
@end
@implementation UITextField
- (void)setText:(NSString *)t { _text = t; [self sendActionsForControlEvents:0x20000u /* EditingChanged */]; }
- (NSString *)text { return _text; }
- (void)setPlaceholder:(NSString *)p { _placeholder = p; }
- (NSString *)placeholder { return _placeholder; }
- (void)setTextColor:(UIColor *)c { _textColor = c; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	[ctx fillRectX:_x y:_y w:_w h:_h color:0x1082u];
	[ctx strokeRectX:_x y:_y w:_w h:_h color:(_firstResp ? 0x07ffu : 0x8410u)];
	NSString *show = (_text && ios18_strlen([_text UTF8String]) > 0) ? _text : _placeholder;
	uint16_t col = (_text && ios18_strlen([_text UTF8String]) > 0) ? (_textColor ? [_textColor rgb565] : 0xffffu) : 0x8410u;
	if (show) [ctx drawText:[show UTF8String] x:_x + 2 y:_y + 2 color:col scale:1];
}
@end

@interface UIScrollView : UIView {
	int _contentW, _contentH, _offsetX, _offsetY;
}
- (void)setContentSizeW:(int)w h:(int)h;
- (int)contentSizeW;
- (int)contentSizeH;
- (void)setContentOffsetX:(int)x y:(int)y;
- (int)contentOffsetX;
- (int)contentOffsetY;
@end
@implementation UIScrollView
- (void)setContentSizeW:(int)w h:(int)h { _contentW = w; _contentH = h; }
- (int)contentSizeW { return _contentW; }
- (int)contentSizeH { return _contentH; }
- (void)setContentOffsetX:(int)x y:(int)y {
	if (x < 0) x = 0; if (y < 0) y = 0;
	if (_contentW > _w && x > _contentW - _w) x = _contentW - _w;
	if (_contentH > _h && y > _contentH - _h) y = _contentH - _h;
	_offsetX = x; _offsetY = y;
}
- (int)contentOffsetX { return _offsetX; }
- (int)contentOffsetY { return _offsetY; }
@end

@interface UIStackView : UIView {
	NSInteger _axis; /* 0 = horizontal, 1 = vertical */
	int _spacing;
	NSMutableArray *_arranged;
}
- (void)setAxis:(NSInteger)axis;
- (NSInteger)axis;
- (void)setSpacing:(int)sp;
- (void)addArrangedSubview:(UIView *)v;
- (NSArray *)arrangedSubviews;
@end
@implementation UIStackView
- (id)init {
	self = [super init];
	if (self) { _arranged = (NSMutableArray *)[NSMutableArray array]; _spacing = 2; }
	return self;
}
- (void)setAxis:(NSInteger)axis { _axis = axis; [self setNeedsLayout]; }
- (NSInteger)axis { return _axis; }
- (void)setSpacing:(int)sp { _spacing = sp; [self setNeedsLayout]; }
- (void)addArrangedSubview:(UIView *)v {
	if (!v) return;
	[_arranged addObject:v];
	[self addSubview:v];
	[self layoutSubviews];
}
- (NSArray *)arrangedSubviews { return _arranged; }
- (void)layoutSubviews {
	NSUInteger n = [_arranged count];
	if (n == 0ul) return;
	if (_axis == 0) {
		int avail = _w - _spacing * (int)(n - 1ul); if (avail < 0) avail = 0;
		int ew = avail / (int)n, cx = _x;
		for (NSUInteger i = 0; i < n; i++) {
			UIView *v = (UIView *)[_arranged objectAtIndex:i];
			[v setFrameX:cx y:_y w:ew h:_h];
			cx += ew + _spacing;
		}
	} else {
		int avail = _h - _spacing * (int)(n - 1ul); if (avail < 0) avail = 0;
		int eh = avail / (int)n, cy = _y;
		for (NSUInteger i = 0; i < n; i++) {
			UIView *v = (UIView *)[_arranged objectAtIndex:i];
			[v setFrameX:_x y:cy w:_w h:eh];
			cy += eh + _spacing;
		}
	}
}
@end

@interface UITableViewCell : UIView {
	UILabel *_textLabel;
	NSString *_reuseId;
}
- (id)initWithReuseIdentifier:(NSString *)rid;
- (UILabel *)textLabel;
- (NSString *)reuseIdentifier;
@end
@implementation UITableViewCell
- (id)initWithReuseIdentifier:(NSString *)rid {
	self = [super init];
	if (self) {
		_reuseId = rid;
		_textLabel = [[UILabel alloc] init];
		[_textLabel setFrameX:2 y:0 w:236 h:8];
		[self addSubview:_textLabel];
	}
	return self;
}
- (UILabel *)textLabel { return _textLabel; }
- (NSString *)reuseIdentifier { return _reuseId; }
@end

@interface UITableView : UIView {
	id _dataSource;
	id _delegate;
	int _rowHeight;
	NSInteger _lastRows;
}
- (void)setDataSource:(id)ds;
- (id)dataSource;
- (void)setDelegate:(id)del;
- (id)delegate;
- (void)setRowHeight:(int)rh;
- (int)rowHeight;
- (NSInteger)numberOfRows;
- (void)reloadData;
@end
@implementation UITableView
- (id)init { self = [super init]; if (self) _rowHeight = 8; return self; }
- (void)setDataSource:(id)ds { _dataSource = ds; }
- (id)dataSource { return _dataSource; }
- (void)setDelegate:(id)del { _delegate = del; }
- (id)delegate { return _delegate; }
- (void)setRowHeight:(int)rh { if (rh > 0) _rowHeight = rh; }
- (int)rowHeight { return _rowHeight; }
- (NSInteger)numberOfRows {
	if (!_dataSource) return 0;
	SEL s = (SEL)"tableView:numberOfRowsInSection:";
	if (!class_respondsToSelector(object_getClass(_dataSource), s)) return 0;
	return (NSInteger)(size_t)((id (*)(id, SEL, id, NSInteger))objc_msgSend)(_dataSource, s, self, 0);
}
- (void)reloadData { _lastRows = [self numberOfRows]; }
- (void)selectRowAtIndexPath:(id)ip animated:(BOOL)anim scrollPosition:(NSInteger)pos {
	(void)anim; (void)pos;
	if (!ip || !_delegate) return;
	SEL s = (SEL)"tableView:didSelectRowAtIndexPath:";
	if (class_respondsToSelector(object_getClass(_delegate), s)) {
		((void (*)(id, SEL, id, id))objc_msgSend)(_delegate, s, self, ip);
	}
}
- (int)handleTapAtX:(int)x y:(int)y {
	(void)x;
	if (_rowHeight <= 0) return 0;
	NSInteger row = (NSInteger)((y - _y) / _rowHeight);
	NSInteger total = [self numberOfRows];
	if (row < 0 || row >= total) return 0;
	if (_delegate) {
		SEL s = (SEL)"tableView:didSelectRowAtIndexPath:";
		if (class_respondsToSelector(object_getClass(_delegate), s)) {
			((void (*)(id, SEL, id, id))objc_msgSend)(_delegate, s, self, [NSNumber numberWithInt:(int)row]);
			return 1;
		}
	}
	return 0;
}
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	[super drawInContext:ctx];
	NSInteger n = [self numberOfRows];
	SEL cs = (SEL)"tableView:cellForRowAtIndexPath:";
	if (!_dataSource || !class_respondsToSelector(object_getClass(_dataSource), cs)) return;
	int cy = _y;
	for (NSInteger r = 0; r < n && cy < _y + _h; r++) {
		UITableViewCell *cell = (UITableViewCell *)((id (*)(id, SEL, id, id))objc_msgSend)(
			_dataSource, cs, self, [NSNumber numberWithInt:(int)r]);
		if (cell) {
			[ctx fillRectX:_x y:cy w:_w h:_rowHeight color:((r & 1) ? 0x10a2u : 0x0841u)];
			UILabel *lb = [cell textLabel];
			if (lb && [lb text]) [ctx drawText:[[lb text] UTF8String] x:_x + 3 y:cy + 1 color:0xffffu scale:1];
		}
		cy += _rowHeight;
	}
}
@end

@interface UITabBarController : UIViewController {
	NSArray *_vcs;
	NSUInteger _selectedIndex;
}
- (void)setViewControllers:(NSArray *)vcs;
- (NSArray *)viewControllers;
- (void)setSelectedIndex:(NSUInteger)idx;
- (NSUInteger)selectedIndex;
- (UIViewController *)selectedViewController;
- (UIViewController *)topViewController;
- (int)handleTabTapAtX:(int)x y:(int)y;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UITabBarController
- (void)setViewControllers:(NSArray *)vcs {
	_vcs = vcs; _selectedIndex = 0ul;
	if (_vcs && [_vcs count] > 0ul) {
		UIViewController *vc = (UIViewController *)[_vcs objectAtIndex:0];
		(void)[vc view]; [vc viewWillAppear:NO]; [vc viewDidAppear:NO];
	}
}
- (NSArray *)viewControllers { return _vcs; }
- (void)setSelectedIndex:(NSUInteger)idx {
	if (!_vcs || idx >= [_vcs count] || idx == _selectedIndex) return;
	UIViewController *old = (UIViewController *)[_vcs objectAtIndex:_selectedIndex];
	[old viewWillDisappear:NO];
	_selectedIndex = idx;
	UIViewController *vc = (UIViewController *)[_vcs objectAtIndex:idx];
	(void)[vc view]; [vc viewWillAppear:NO]; [vc viewDidAppear:NO];
	[old viewDidDisappear:NO];
}
- (NSUInteger)selectedIndex { return _selectedIndex; }
- (UIViewController *)selectedViewController {
	return (_vcs && _selectedIndex < [_vcs count]) ? (UIViewController *)[_vcs objectAtIndex:_selectedIndex] : (UIViewController *)0;
}
- (UIViewController *)topViewController { return [self selectedViewController]; }
- (int)handleTabTapAtX:(int)x y:(int)y {
	if (!_vcs || [_vcs count] == 0ul || y < 10) return 0;
	NSUInteger n = [_vcs count];
	NSUInteger idx = (NSUInteger)(x / (240 / (int)n));
	if (idx >= n) idx = n - 1ul;
	[self setSelectedIndex:idx];
	return 1;
}
- (void)drawInContext:(CGContext *)ctx {
	UIViewController *sel = [self selectedViewController];
	if (sel) [[sel view] drawInContext:ctx];
	if (!_vcs || [_vcs count] == 0ul) return;
	NSUInteger n = [_vcs count]; int tw = 240 / (int)n;
	for (NSUInteger i = 0; i < n; i++) {
		int tx = (int)i * tw;
		[ctx fillRectX:tx y:10 w:tw - 1 h:6 color:(i == _selectedIndex ? 0x03dfu : 0x2104u)];
		UIViewController *vc = (UIViewController *)[_vcs objectAtIndex:i];
		if ([vc title]) [ctx drawText:[[vc title] UTF8String] x:tx + 4 y:10 color:0xffffu scale:1];
	}
}
@end

@interface UIAlertAction : NSObject {
	NSString *_title;
	NSInteger _style;
	void (^_handler)(id action);
}
+ (UIAlertAction *)actionWithTitle:(NSString *)title style:(NSInteger)style handler:(void (^)(id action))handler;
- (NSString *)title;
- (NSInteger)style;
- (int)trigger;
@end
@implementation UIAlertAction
+ (UIAlertAction *)actionWithTitle:(NSString *)title style:(NSInteger)style handler:(void (^)(id action))handler {
	UIAlertAction *a = [[UIAlertAction alloc] init];
	if (a) { a->_title = title; a->_style = style; a->_handler = handler ? (void (^)(id))_Block_copy((const void *)handler) : (void (^)(id))0; }
	return a;
}
- (void)dealloc { if (_handler) _Block_release((const void *)_handler); [super dealloc]; }
- (NSString *)title { return _title; }
- (NSInteger)style { return _style; }
- (int)trigger { if (_handler) { _handler(self); return 1; } return 0; }
@end

@interface UIAlertController : UIViewController {
	NSString *_message;
	NSMutableArray *_actions;
}
+ (UIAlertController *)alertControllerWithTitle:(NSString *)title message:(NSString *)msg preferredStyle:(NSInteger)style;
- (NSString *)message;
- (void)addAction:(UIAlertAction *)action;
- (NSArray *)actions;
- (int)triggerActionAtIndex:(NSUInteger)idx;
@end
@implementation UIAlertController
+ (UIAlertController *)alertControllerWithTitle:(NSString *)title message:(NSString *)msg preferredStyle:(NSInteger)style {
	(void)style;
	UIAlertController *ac = [[UIAlertController alloc] init];
	if (ac) { [ac setTitle:title]; ac->_message = msg; ac->_actions = (NSMutableArray *)[NSMutableArray array]; }
	return ac;
}
- (NSString *)message { return _message; }
- (void)addAction:(UIAlertAction *)action { if (action) [_actions addObject:action]; }
- (NSArray *)actions { return _actions; }
- (int)triggerActionAtIndex:(NSUInteger)idx {
	if (idx >= [_actions count]) return 0;
	return [(UIAlertAction *)[_actions objectAtIndex:idx] trigger];
}
@end

@interface UIApplication : NSObject { UIWindow *_keyWindow; }
+ (UIApplication *)sharedApplication;
- (void)setKeyWindow:(UIWindow *)w;
- (UIWindow *)keyWindow;
+ (uint32_t)sampleInputMagic;
@end
static UIApplication *g_app = (UIApplication *)0;
@implementation UIApplication
+ (UIApplication *)sharedApplication { if (!g_app) g_app = [[UIApplication alloc] init]; return g_app; }
- (void)setKeyWindow:(UIWindow *)w { _keyWindow = w; }
- (UIWindow *)keyWindow { return _keyWindow; }
+ (uint32_t)sampleInputMagic {
	int ifd = sys_open("/dev/input0", 0, 0); if (ifd < 0) return 0u;
	struct input_live_pkt il; ios18_memset(&il, 0, sizeof(il));
	int rc = sys_ioctl(ifd, 0x40304d72ul, &il); sys_close(ifd);
	return (rc == 0) ? il.magic : 0u;
}
@end

/* ==== #531: UISegmentedControl, UIPageControl & UIActivityIndicatorView ==== */
@interface UISegmentedControl : UIControl { NSArray *_items; NSInteger _selected; }
- (id)initWithItems:(NSArray *)items;
- (NSUInteger)numberOfSegments;
- (void)setSelectedSegmentIndex:(NSInteger)idx;
- (NSInteger)selectedSegmentIndex;
- (int)handleTapAtX:(int)x y:(int)y;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UISegmentedControl
- (id)initWithItems:(NSArray *)items {
	self = [super init];
	if (self) { _items = items; _selected = (items && [items count] > 0ul) ? 0 : -1; }
	return self;
}
- (NSUInteger)numberOfSegments { return _items ? [_items count] : 0ul; }
- (void)setSelectedSegmentIndex:(NSInteger)idx {
	if (_items && idx >= 0 && (NSUInteger)idx < [_items count]) _selected = idx;
}
- (NSInteger)selectedSegmentIndex { return _selected; }
- (int)handleTapAtX:(int)x y:(int)y {
	(void)y;
	NSUInteger n = [self numberOfSegments];
	if (n == 0ul || _w <= 0) return 0;
	NSInteger idx = (NSInteger)(((x - _x) * (int)n) / _w);
	if (idx < 0) idx = 0;
	if ((NSUInteger)idx >= n) idx = (NSInteger)(n - 1ul);
	_selected = idx;
	return [self sendActionsForControlEvents:0x1000u /* UIControlEventValueChanged */];
}
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden || !_items || [_items count] == 0ul) return;
	NSUInteger n = [_items count]; int sw = _w / (int)n;
	for (NSUInteger i = 0; i < n; i++) {
		int sx = _x + (int)i * sw;
		[ctx fillRectX:sx y:_y w:sw - 1 h:_h color:((NSInteger)i == _selected ? 0x03dfu : 0x2104u)];
		NSString *t = (NSString *)[_items objectAtIndex:i];
		if (t) [ctx drawText:[t UTF8String] x:sx + 2 y:_y + 1 color:0xffffu scale:1];
	}
}
@end

@interface UIPageControl : UIView { NSInteger _pages, _cur; }
- (void)setNumberOfPages:(NSInteger)n;
- (NSInteger)numberOfPages;
- (void)setCurrentPage:(NSInteger)p;
- (NSInteger)currentPage;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UIPageControl
- (void)setNumberOfPages:(NSInteger)n { _pages = n > 0 ? n : 0; if (_cur >= _pages && _pages > 0) _cur = _pages - 1; }
- (NSInteger)numberOfPages { return _pages; }
- (void)setCurrentPage:(NSInteger)p { if (p >= 0 && p < _pages) _cur = p; }
- (NSInteger)currentPage { return _cur; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden || _pages <= 0) return;
	for (NSInteger i = 0; i < _pages; i++)
		[ctx fillRectX:_x + (int)i * 6 y:_y w:3 h:3 color:(i == _cur ? 0xffffu : 0x630cu)];
}
@end

@interface UIActivityIndicatorView : UIView { BOOL _anim, _hides; }
- (void)setHidesWhenStopped:(BOOL)h;
- (BOOL)hidesWhenStopped;
- (void)startAnimating;
- (void)stopAnimating;
- (BOOL)isAnimating;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UIActivityIndicatorView
- (void)setHidesWhenStopped:(BOOL)h { _hides = h; }
- (BOOL)hidesWhenStopped { return _hides; }
- (void)startAnimating { _anim = YES; }
- (void)stopAnimating { _anim = NO; }
- (BOOL)isAnimating { return _anim; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden || (_hides && !_anim)) return;
	[ctx fillRectX:_x y:_y w:(_w > 0 ? _w : 4) h:(_h > 0 ? _h : 4) color:(_anim ? 0x07ffu : 0x8410u)];
}
@end

/* ==== #533: UIBezierPath, CoreAnimation, NSLayoutConstraint, UICollectionView, UITextView, UISearchBar, UIWindowScene ==== */
@interface UIBezierPath : NSObject { void *_path; }
+ (UIBezierPath *)bezierPath;
+ (UIBezierPath *)bezierPathWithRect:(CGRect)r;
+ (UIBezierPath *)bezierPathWithOvalInRect:(CGRect)r;
+ (UIBezierPath *)bezierPathWithRoundedRect:(CGRect)r cornerRadius:(double)rad;
- (void)moveToPoint:(CGPoint)p;
- (void)addLineToPoint:(CGPoint)p;
- (void)addArcWithCenter:(CGPoint)c radius:(double)r startAngle:(double)a0 endAngle:(double)a1 clockwise:(BOOL)cw;
- (void)closePath;
- (void *)CGPath;
- (CGRect)bounds;
- (void)fillInContext:(void *)bctx;
- (void)strokeInContext:(void *)bctx;
@end
@implementation UIBezierPath
+ (UIBezierPath *)bezierPath { return [[self alloc] init]; }
+ (UIBezierPath *)bezierPathWithRect:(CGRect)r {
	UIBezierPath *bp = [self bezierPath]; if (bp) CGPathAddRect(bp->_path, (const CGAffineTransform *)0, r); return bp;
}
+ (UIBezierPath *)bezierPathWithOvalInRect:(CGRect)r {
	UIBezierPath *bp = [self bezierPath]; if (bp) CGPathAddEllipseInRect(bp->_path, (const CGAffineTransform *)0, r); return bp;
}
+ (UIBezierPath *)bezierPathWithRoundedRect:(CGRect)r cornerRadius:(double)rad {
	UIBezierPath *bp = [self bezierPath];
	if (!bp) return bp;
	if (rad > r.size.width * 0.5) rad = r.size.width * 0.5;
	if (rad > r.size.height * 0.5) rad = r.size.height * 0.5;
	double x = r.origin.x, y = r.origin.y, w = r.size.width, h = r.size.height;
	CGPathMoveToPoint(bp->_path, (const CGAffineTransform *)0, x + rad, y);
	CGPathAddLineToPoint(bp->_path, (const CGAffineTransform *)0, x + w - rad, y);
	CGPathAddQuadCurveToPoint(bp->_path, (const CGAffineTransform *)0, x + w, y, x + w, y + rad);
	CGPathAddLineToPoint(bp->_path, (const CGAffineTransform *)0, x + w, y + h - rad);
	CGPathAddQuadCurveToPoint(bp->_path, (const CGAffineTransform *)0, x + w, y + h, x + w - rad, y + h);
	CGPathAddLineToPoint(bp->_path, (const CGAffineTransform *)0, x + rad, y + h);
	CGPathAddQuadCurveToPoint(bp->_path, (const CGAffineTransform *)0, x, y + h, x, y + h - rad);
	CGPathAddLineToPoint(bp->_path, (const CGAffineTransform *)0, x, y + rad);
	CGPathAddQuadCurveToPoint(bp->_path, (const CGAffineTransform *)0, x, y, x + rad, y);
	CGPathCloseSubpath(bp->_path);
	return bp;
}
- (id)init { self = [super init]; if (self) _path = CGPathCreateMutable(); return self; }
- (void)moveToPoint:(CGPoint)p { CGPathMoveToPoint(_path, (const CGAffineTransform *)0, p.x, p.y); }
- (void)addLineToPoint:(CGPoint)p { CGPathAddLineToPoint(_path, (const CGAffineTransform *)0, p.x, p.y); }
- (void)addArcWithCenter:(CGPoint)c radius:(double)r startAngle:(double)a0 endAngle:(double)a1 clockwise:(BOOL)cw {
	CGPathAddArc(_path, (const CGAffineTransform *)0, c.x, c.y, r, a0, a1, cw);
}
- (void)closePath { CGPathCloseSubpath(_path); }
- (void *)CGPath { return _path; }
- (CGRect)bounds { return CGPathGetBoundingBox(_path); }
- (void)fillInContext:(void *)bctx { CGContextBeginPath(bctx); CGContextAddPath(bctx, _path); CGContextFillPath(bctx); }
- (void)strokeInContext:(void *)bctx { CGContextBeginPath(bctx); CGContextAddPath(bctx, _path); CGContextStrokePath(bctx); }
- (void)dealloc { CGPathRelease(_path); [super dealloc]; }
@end

@interface CABasicAnimation : NSObject {
	NSString *_keyPath;
	double _from, _to, _dur;
}
+ (CABasicAnimation *)animationWithKeyPath:(NSString *)kp;
- (void)setFromValue:(double)v;
- (void)setToValue:(double)v;
- (void)setDuration:(double)d;
- (double)duration;
- (double)valueAtProgress:(double)t;
@end
@implementation CABasicAnimation
+ (CABasicAnimation *)animationWithKeyPath:(NSString *)kp {
	CABasicAnimation *a = [[CABasicAnimation alloc] init]; if (a) { a->_keyPath = kp; a->_dur = 0.25; } return a;
}
- (void)setFromValue:(double)v { _from = v; }
- (void)setToValue:(double)v { _to = v; }
- (void)setDuration:(double)d { _dur = d; }
- (double)duration { return _dur; }
- (double)valueAtProgress:(double)t {
	if (t <= 0.0) return _from; if (t >= 1.0) return _to;
	return _from + (_to - _from) * t;
}
@end

@interface CATransaction : NSObject
+ (void)begin;
+ (void)commit;
+ (void)setAnimationDuration:(double)d;
+ (void)setCompletionBlock:(void (^)(void))blk;
@end
static void (^g_ca_comp)(void) = (void (^)(void))0;
@implementation CATransaction
+ (void)begin { if (g_ca_comp) { _Block_release((const void *)g_ca_comp); g_ca_comp = (void (^)(void))0; } }
+ (void)setAnimationDuration:(double)d { (void)d; }
+ (void)setCompletionBlock:(void (^)(void))blk {
	if (g_ca_comp) _Block_release((const void *)g_ca_comp);
	g_ca_comp = blk ? (void (^)(void))_Block_copy((const void *)blk) : (void (^)(void))0;
}
+ (void)commit {
	if (g_ca_comp) { void (^cb)(void) = g_ca_comp; g_ca_comp = (void (^)(void))0; cb(); _Block_release((const void *)cb); }
}
@end

/* AutoLayout linear constraint solver (Leading=5, Trailing=6, Top=3, Bottom=4, Width=7, Height=8, CenterX=9, CenterY=10) */
@interface NSLayoutConstraint : NSObject {
	UIView *_item1, *_item2;
	NSInteger _attr1, _attr2;
	double _mul, _cst;
	BOOL _active;
}
+ (NSLayoutConstraint *)constraintWithItem:(UIView *)i1 attribute:(NSInteger)a1 relatedBy:(NSInteger)rel
                                    toItem:(UIView *)i2 attribute:(NSInteger)a2 multiplier:(double)m constant:(double)c;
+ (void)activateConstraints:(NSArray *)constraints;
- (void)apply;
@end
static double alc_read(UIView *v, NSInteger attr) {
	if (!v) return 0.0;
	CGRect f = [v frame];
	if (attr == 1 || attr == 5) return f.origin.x;
	if (attr == 2 || attr == 6) return f.origin.x + f.size.width;
	if (attr == 3) return f.origin.y;
	if (attr == 4) return f.origin.y + f.size.height;
	if (attr == 7) return f.size.width;
	if (attr == 8) return f.size.height;
	if (attr == 9) return f.origin.x + f.size.width * 0.5;
	if (attr == 10) return f.origin.y + f.size.height * 0.5;
	return 0.0;
}
@implementation NSLayoutConstraint
+ (NSLayoutConstraint *)constraintWithItem:(UIView *)i1 attribute:(NSInteger)a1 relatedBy:(NSInteger)rel
                                    toItem:(UIView *)i2 attribute:(NSInteger)a2 multiplier:(double)m constant:(double)c {
	(void)rel;
	NSLayoutConstraint *lc = [[NSLayoutConstraint alloc] init];
	if (lc) { lc->_item1 = i1; lc->_attr1 = a1; lc->_item2 = i2; lc->_attr2 = a2; lc->_mul = m; lc->_cst = c; }
	return lc;
}
- (void)apply {
	if (!_item1) return;
	double rhs = _item2 ? (alc_read(_item2, _attr2) * _mul + _cst) : _cst;
	CGRect f = [_item1 frame];
	if (_attr1 == 1 || _attr1 == 5) f.origin.x = rhs;
	else if (_attr1 == 2 || _attr1 == 6) f.origin.x = rhs - f.size.width;
	else if (_attr1 == 3) f.origin.y = rhs;
	else if (_attr1 == 4) f.origin.y = rhs - f.size.height;
	else if (_attr1 == 7) f.size.width = (rhs > 0.0) ? rhs : 0.0;
	else if (_attr1 == 8) f.size.height = (rhs > 0.0) ? rhs : 0.0;
	else if (_attr1 == 9) f.origin.x = rhs - f.size.width * 0.5;
	else if (_attr1 == 10) f.origin.y = rhs - f.size.height * 0.5;
	[_item1 setFrame:f];
}
+ (void)activateConstraints:(NSArray *)constraints {
	if (!constraints) return;
	for (int pass = 0; pass < 2; pass++) {
		for (NSUInteger i = 0; i < [constraints count]; i++) {
			NSLayoutConstraint *lc = (NSLayoutConstraint *)[constraints objectAtIndex:i];
			if (lc) { lc->_active = YES; [lc apply]; }
		}
	}
}
@end

@interface UICollectionViewFlowLayout : NSObject { CGSize _itemSize; double _lineSpacing, _interitemSpacing; }
- (void)setItemSize:(CGSize)sz;
- (CGSize)itemSize;
- (void)setMinimumLineSpacing:(double)s;
- (void)setMinimumInteritemSpacing:(double)s;
- (double)minimumLineSpacing;
- (double)minimumInteritemSpacing;
@end
@implementation UICollectionViewFlowLayout
- (id)init { self = [super init]; if (self) { _itemSize = (CGSize){ 40.0, 16.0 }; _lineSpacing = 2.0; _interitemSpacing = 2.0; } return self; }
- (void)setItemSize:(CGSize)sz { _itemSize = sz; }
- (CGSize)itemSize { return _itemSize; }
- (void)setMinimumLineSpacing:(double)s { _lineSpacing = s; }
- (void)setMinimumInteritemSpacing:(double)s { _interitemSpacing = s; }
- (double)minimumLineSpacing { return _lineSpacing; }
- (double)minimumInteritemSpacing { return _interitemSpacing; }
@end

@interface UICollectionViewCell : UIView { UIView *_contentView; }
- (UIView *)contentView;
@end
@implementation UICollectionViewCell
- (id)init { self = [super init]; if (self) { _contentView = [[UIView alloc] init]; [self addSubview:_contentView]; } return self; }
- (UIView *)contentView { return _contentView; }
@end

@interface UICollectionView : UIView {
	UICollectionViewFlowLayout *_layout;
	id _dataSource, _delegate;
}
- (id)initWithFrame:(CGRect)f collectionViewLayout:(UICollectionViewFlowLayout *)layout;
- (void)setDataSource:(id)ds;
- (void)setDelegate:(id)del;
- (NSInteger)numberOfItems;
- (CGRect)frameForItemAtIndex:(NSInteger)idx;
- (int)handleTapAtX:(int)x y:(int)y;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UICollectionView
- (id)initWithFrame:(CGRect)f collectionViewLayout:(UICollectionViewFlowLayout *)layout {
	self = [super init];
	if (self) { [self setFrame:f]; _layout = layout ? layout : [[UICollectionViewFlowLayout alloc] init]; }
	return self;
}
- (void)setDataSource:(id)ds { _dataSource = ds; }
- (void)setDelegate:(id)del { _delegate = del; }
- (NSInteger)numberOfItems {
	if (!_dataSource) return 0;
	SEL s = (SEL)"collectionView:numberOfItemsInSection:";
	if (!class_respondsToSelector(object_getClass(_dataSource), s)) return 0;
	return (NSInteger)(size_t)((id (*)(id, SEL, id, NSInteger))objc_msgSend)(_dataSource, s, self, 0);
}
- (CGRect)frameForItemAtIndex:(NSInteger)idx {
	CGSize sz = [_layout itemSize];
	double sp = [_layout minimumInteritemSpacing], lp = [_layout minimumLineSpacing];
	int cols = (_w > 0 && (sz.width + sp) > 0.0) ? (int)(((double)_w + sp) / (sz.width + sp)) : 1;
	if (cols < 1) cols = 1;
	int r = (int)idx / cols, c = (int)idx % cols;
	return (CGRect){ { (double)_x + (double)c * (sz.width + sp), (double)_y + (double)r * (sz.height + lp) }, sz };
}
- (int)handleTapAtX:(int)x y:(int)y {
	NSInteger n = [self numberOfItems];
	for (NSInteger i = 0; i < n; i++) {
		if (CGRectContainsPoint([self frameForItemAtIndex:i], (CGPoint){ (double)x, (double)y })) {
			if (_delegate) {
				SEL s = (SEL)"collectionView:didSelectItemAtIndexPath:";
				if (class_respondsToSelector(object_getClass(_delegate), s)) {
					((void (*)(id, SEL, id, id))objc_msgSend)(_delegate, s, self, [NSNumber numberWithInt:(int)i]);
					return 1;
				}
			}
		}
	}
	return 0;
}
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden) return;
	NSInteger n = [self numberOfItems];
	for (NSInteger i = 0; i < n; i++) {
		CGRect rf = [self frameForItemAtIndex:i];
		if ((int)rf.origin.y >= _y + _h) break;
		[ctx fillRectX:(int)rf.origin.x y:(int)rf.origin.y w:(int)rf.size.width h:(int)rf.size.height color:((i & 1) ? 0x05dfu : 0x31a6u)];
	}
}
@end

@interface UITextView : UIView { NSString *_text; BOOL _editable; }
- (void)setText:(NSString *)t;
- (NSString *)text;
- (void)setEditable:(BOOL)e;
- (BOOL)isEditable;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UITextView
- (id)init { self = [super init]; if (self) _editable = YES; return self; }
- (void)setText:(NSString *)t { _text = t; }
- (NSString *)text { return _text; }
- (void)setEditable:(BOOL)e { _editable = e; }
- (BOOL)isEditable { return _editable; }
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden || !_text) return;
	[ctx fillRectX:_x y:_y w:_w h:_h color:0x1082u];
	[ctx drawText:[_text UTF8String] x:_x + 2 y:_y + 2 color:0xffffu scale:1];
}
@end

@interface UISearchBar : UIView { NSString *_text; id _delegate; }
- (void)setText:(NSString *)t;
- (NSString *)text;
- (void)setDelegate:(id)del;
@end
@implementation UISearchBar
- (void)setDelegate:(id)del { _delegate = del; }
- (void)setText:(NSString *)t {
	_text = t;
	if (_delegate) {
		SEL s = (SEL)"searchBar:textDidChange:";
		if (class_respondsToSelector(object_getClass(_delegate), s))
			((void (*)(id, SEL, id, id))objc_msgSend)(_delegate, s, self, t);
	}
}
- (NSString *)text { return _text; }
@end

@interface UISceneSession : NSObject { NSString *_role; }
+ (UISceneSession *)sessionWithRole:(NSString *)role;
- (NSString *)role;
@end
@implementation UISceneSession
+ (UISceneSession *)sessionWithRole:(NSString *)role {
	UISceneSession *s = [[UISceneSession alloc] init]; if (s) s->_role = role; return s;
}
- (NSString *)role { return _role; }
@end

@interface UIWindowScene : NSObject { UISceneSession *_session; NSMutableArray *_windows; NSInteger _activationState; }
- (id)initWithSession:(UISceneSession *)sess;
- (UISceneSession *)session;
- (void)addWindow:(UIWindow *)w;
- (NSArray *)windows;
- (void)activate;
- (NSInteger)activationState;
@end
@implementation UIWindowScene
- (id)initWithSession:(UISceneSession *)sess {
	self = [super init];
	if (self) { _session = sess; _windows = (NSMutableArray *)[NSMutableArray array]; _activationState = 1; }
	return self;
}
- (UISceneSession *)session { return _session; }
- (void)addWindow:(UIWindow *)w { if (w) [_windows addObject:w]; }
- (NSArray *)windows { return _windows; }
- (void)activate { _activationState = 0 /* ForegroundActive */; }
- (NSInteger)activationState { return _activationState; }
@end

/* ==== #534: Modern iOS 18 NSLayoutAnchor, Cell Reuse Pools & UIView hitTest/z-order ==== */
@interface NSLayoutAnchor : NSObject {
	@public UIView *_view;
	@public NSInteger _attr;
}
+ (id)anchorWithView:(UIView *)v attr:(NSInteger)attr;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor *)other;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor *)other constant:(double)c;
@end
@implementation NSLayoutAnchor
+ (id)anchorWithView:(UIView *)v attr:(NSInteger)attr {
	NSLayoutAnchor *a = [[self alloc] init]; if (a) { a->_view = v; a->_attr = attr; } return a;
}
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor *)other {
	return [self constraintEqualToAnchor:other constant:0.0];
}
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor *)other constant:(double)c {
	return [NSLayoutConstraint constraintWithItem:_view attribute:_attr relatedBy:0
	                                       toItem:(other ? other->_view : (UIView *)0)
	                                    attribute:(other ? other->_attr : 0) multiplier:1.0 constant:c];
}
@end
@interface NSLayoutXAxisAnchor : NSLayoutAnchor @end
@implementation NSLayoutXAxisAnchor @end
@interface NSLayoutYAxisAnchor : NSLayoutAnchor @end
@implementation NSLayoutYAxisAnchor @end
@interface NSLayoutDimension : NSLayoutAnchor
- (NSLayoutConstraint *)constraintEqualToConstant:(double)c;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutDimension *)other multiplier:(double)m constant:(double)c;
@end
@implementation NSLayoutDimension
- (NSLayoutConstraint *)constraintEqualToConstant:(double)c {
	return [NSLayoutConstraint constraintWithItem:_view attribute:_attr relatedBy:0 toItem:(UIView *)0 attribute:0 multiplier:1.0 constant:c];
}
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutDimension *)other multiplier:(double)m constant:(double)c {
	return [NSLayoutConstraint constraintWithItem:_view attribute:_attr relatedBy:0
	                                       toItem:(other ? other->_view : (UIView *)0)
	                                    attribute:(other ? other->_attr : 0) multiplier:m constant:c];
}
@end

@interface UIView (AnchorsAndHit534)
- (NSLayoutXAxisAnchor *)leftAnchor;
- (NSLayoutXAxisAnchor *)rightAnchor;
- (NSLayoutXAxisAnchor *)leadingAnchor;
- (NSLayoutXAxisAnchor *)trailingAnchor;
- (NSLayoutYAxisAnchor *)topAnchor;
- (NSLayoutYAxisAnchor *)bottomAnchor;
- (NSLayoutDimension *)widthAnchor;
- (NSLayoutDimension *)heightAnchor;
- (NSLayoutXAxisAnchor *)centerXAnchor;
- (NSLayoutYAxisAnchor *)centerYAnchor;
- (BOOL)pointInside:(CGPoint)p withEvent:(id)ev;
- (UIView *)hitTest:(CGPoint)p withEvent:(id)ev;
- (void)bringSubviewToFront:(UIView *)v;
@end
@implementation UIView (AnchorsAndHit534)
- (NSLayoutXAxisAnchor *)leftAnchor     { return [NSLayoutXAxisAnchor anchorWithView:self attr:1]; }
- (NSLayoutXAxisAnchor *)rightAnchor    { return [NSLayoutXAxisAnchor anchorWithView:self attr:2]; }
- (NSLayoutYAxisAnchor *)topAnchor      { return [NSLayoutYAxisAnchor anchorWithView:self attr:3]; }
- (NSLayoutYAxisAnchor *)bottomAnchor   { return [NSLayoutYAxisAnchor anchorWithView:self attr:4]; }
- (NSLayoutXAxisAnchor *)leadingAnchor  { return [NSLayoutXAxisAnchor anchorWithView:self attr:5]; }
- (NSLayoutXAxisAnchor *)trailingAnchor { return [NSLayoutXAxisAnchor anchorWithView:self attr:6]; }
- (NSLayoutDimension *)widthAnchor      { return [NSLayoutDimension anchorWithView:self attr:7]; }
- (NSLayoutDimension *)heightAnchor     { return [NSLayoutDimension anchorWithView:self attr:8]; }
- (NSLayoutXAxisAnchor *)centerXAnchor  { return [NSLayoutXAxisAnchor anchorWithView:self attr:9]; }
- (NSLayoutYAxisAnchor *)centerYAnchor  { return [NSLayoutYAxisAnchor anchorWithView:self attr:10]; }
- (BOOL)pointInside:(CGPoint)p withEvent:(id)ev {
	(void)ev;
	return (!_hidden && p.x >= 0.0 && p.y >= 0.0 && p.x < (double)_w && p.y < (double)_h) ? YES : NO;
}
- (UIView *)hitTest:(CGPoint)p withEvent:(id)ev {
	if (![self pointInside:p withEvent:ev]) return (UIView *)0;
	for (NSInteger i = (NSInteger)[_subviews count] - 1; i >= 0; i--) {
		UIView *sub = (UIView *)[_subviews objectAtIndex:(NSUInteger)i];
		CGRect sf = [sub frame];
		CGPoint sp = { p.x - (sf.origin.x - (double)_x), p.y - (sf.origin.y - (double)_y) };
		UIView *hit = [sub hitTest:sp withEvent:ev];
		if (hit) return hit;
	}
	return self;
}
- (void)bringSubviewToFront:(UIView *)v {
	if (!v || !_subviews) return;
	NSUInteger idx = [_subviews indexOfObject:v];
	if (idx != (NSUInteger)(~0ul) && idx + 1ul < [_subviews count]) {
		id keep = objc_retain(v);
		[_subviews removeObjectAtIndex:idx];
		[_subviews addObject:keep];
		objc_release(keep);
	}
}
@end

struct ui_reuse_ent { id owner; Class cls; char rid[48]; };
static struct ui_reuse_ent g_reuse_reg[32];
static void ui_reuse_set(id owner, Class cls, NSString *rid) {
	if (!owner || !cls || !rid) return;
	const char *rs = [rid UTF8String]; if (!rs) return;
	size_t rl = ios18_strlen(rs); if (rl > 47ul) rl = 47ul;
	for (int i = 0; i < 32; i++) {
		if (g_reuse_reg[i].owner == owner && ios18_strcmp(g_reuse_reg[i].rid, rs) == 0) { g_reuse_reg[i].cls = cls; return; }
	}
	for (int i = 0; i < 32; i++) {
		if (!g_reuse_reg[i].owner) {
			g_reuse_reg[i].owner = owner; g_reuse_reg[i].cls = cls;
			ios18_memcpy(g_reuse_reg[i].rid, rs, rl); g_reuse_reg[i].rid[rl] = '\0';
			return;
		}
	}
}
static Class ui_reuse_get(id owner, NSString *rid) {
	if (!owner || !rid) return (Class)0;
	const char *rs = [rid UTF8String]; if (!rs) return (Class)0;
	for (int i = 0; i < 32; i++) {
		if (g_reuse_reg[i].owner == owner && ios18_strcmp(g_reuse_reg[i].rid, rs) == 0) return g_reuse_reg[i].cls;
	}
	return (Class)0;
}

@interface UITableView (Reuse534)
- (void)registerClass:(Class)cellClass forCellReuseIdentifier:(NSString *)rid;
- (UITableViewCell *)dequeueReusableCellWithIdentifier:(NSString *)rid;
@end
@implementation UITableView (Reuse534)
- (void)registerClass:(Class)cellClass forCellReuseIdentifier:(NSString *)rid { ui_reuse_set(self, cellClass, rid); }
- (UITableViewCell *)dequeueReusableCellWithIdentifier:(NSString *)rid {
	Class c = ui_reuse_get(self, rid); if (!c) c = [UITableViewCell class];
	return (UITableViewCell *)[[c alloc] init];
}
@end

@interface UICollectionView (Reuse534)
- (void)registerClass:(Class)cellClass forCellWithReuseIdentifier:(NSString *)rid;
- (UICollectionViewCell *)dequeueReusableCellWithReuseIdentifier:(NSString *)rid forIndexPath:(id)ip;
- (void)reloadData;
@end
@implementation UICollectionView (Reuse534)
- (void)registerClass:(Class)cellClass forCellWithReuseIdentifier:(NSString *)rid { ui_reuse_set(self, cellClass, rid); }
- (UICollectionViewCell *)dequeueReusableCellWithReuseIdentifier:(NSString *)rid forIndexPath:(id)ip {
	(void)ip;
	Class c = ui_reuse_get(self, rid); if (!c) c = [UICollectionViewCell class];
	return (UICollectionViewCell *)[[c alloc] init];
}
- (void)reloadData { (void)[self numberOfItems]; }
@end

/* ==== #535: CGContextDrawRadialGradient, UIColor White/HSB, UIView convertPoint/Rect, Pan/LongPress Gestures ==== */
void CGContextDrawRadialGradient(void *c, CGPoint c0, double r0, CGPoint c1, double r1, const uint8_t col0[4], const uint8_t col1[4]) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx || !col0 || !col1) return;
	CGPoint p0 = CGPointApplyAffineTransform(c0, ctx->st.ctm);
	CGPoint p1 = CGPointApplyAffineTransform(c1, ctx->st.ctm);
	double mr = (r1 > r0) ? r1 : r0; if (mr < 1.0) mr = 1.0;
	double minx = ((p0.x < p1.x) ? p0.x : p1.x) - mr, maxx = ((p0.x > p1.x) ? p0.x : p1.x) + mr;
	double miny = ((p0.y < p1.y) ? p0.y : p1.y) - mr, maxy = ((p0.y > p1.y) ? p0.y : p1.y) + mr;
	double r0sq = r0 * r0, r1sq = r1 * r1;
	for (int y = (int)miny; y <= (int)maxy; y++) {
		double dy = (double)y + 0.5 - p0.y, dy2 = dy * dy;
		for (int x = (int)minx; x <= (int)maxx; x++) {
			double dx = (double)x + 0.5 - p0.x;
			double d2 = dx * dx + dy2;
			double t;
			if (d2 <= r0sq) t = 0.0;
			else if (d2 >= r1sq) t = 1.0;
			else t = (r1 > r0) ? ((sqrt(d2) - r0) / (r1 - r0)) : 1.0;
			uint8_t col[4];
			for (int k = 0; k < 4; k++) col[k] = (uint8_t)((double)col0[k] * (1.0 - t) + (double)col1[k] * t + 0.5);
			cg_blend_px(ctx, x, y, col);
		}
	}
}

@interface UIColor (Ext535)
+ (UIColor *)colorWithWhite:(double)w alpha:(double)a;
+ (UIColor *)colorWithHue:(double)h saturation:(double)s brightness:(double)b alpha:(double)a;
@end
@implementation UIColor (Ext535)
+ (UIColor *)colorWithWhite:(double)w alpha:(double)a {
	return [UIColor colorWithRed:w green:w blue:w alpha:a];
}
+ (UIColor *)colorWithHue:(double)h saturation:(double)s brightness:(double)b alpha:(double)a {
	if (h < 0.0) h = 0.0; if (h >= 1.0) h -= (double)(int)h;
	double h6 = h * 6.0;
	int i = (int)h6;
	double f = h6 - (double)i;
	double p = b * (1.0 - s), q = b * (1.0 - s * f), t = b * (1.0 - s * (1.0 - f));
	double r = b, g = t, bl = p;
	switch (i % 6) {
	case 1: r = q; g = b; bl = p; break;
	case 2: r = p; g = b; bl = t; break;
	case 3: r = p; g = q; bl = b; break;
	case 4: r = t; g = p; bl = b; break;
	case 5: r = b; g = p; bl = q; break;
	default: break;
	}
	return [UIColor colorWithRed:r green:g blue:bl alpha:a];
}
@end

@interface UIView (Convert535)
- (CGPoint)convertPoint:(CGPoint)pt toView:(UIView *)other;
- (CGRect)convertRect:(CGRect)r toView:(UIView *)other;
@end
@implementation UIView (Convert535)
- (CGPoint)convertPoint:(CGPoint)pt toView:(UIView *)other {
	double x = pt.x, y = pt.y;
	for (UIView *v = self; v; v = [v superview]) { CGRect f = [v frame]; x += f.origin.x; y += f.origin.y; }
	double ox = 0.0, oy = 0.0;
	for (UIView *v = other; v; v = [v superview]) { CGRect f = [v frame]; ox += f.origin.x; oy += f.origin.y; }
	return (CGPoint){ x - ox, y - oy };
}
- (CGRect)convertRect:(CGRect)r toView:(UIView *)other {
	CGPoint o = [self convertPoint:r.origin toView:other];
	return (CGRect){ o, r.size };
}
@end

@interface UIPanGestureRecognizer : NSObject {
	id _target; SEL _action;
	CGPoint _trans; CGPoint _vel;
	NSInteger _state;
}
- (id)initWithTarget:(id)target action:(SEL)action;
- (void)setTranslation:(CGPoint)t inView:(UIView *)v;
- (CGPoint)translationInView:(UIView *)v;
- (void)setVelocity:(CGPoint)vel;
- (CGPoint)velocityInView:(UIView *)v;
- (NSInteger)state;
- (void)fireWithState:(NSInteger)st;
@end
@implementation UIPanGestureRecognizer
- (id)initWithTarget:(id)target action:(SEL)action { self = [super init]; if (self) { _target = target; _action = action; } return self; }
- (void)setTranslation:(CGPoint)t inView:(UIView *)v { (void)v; _trans = t; }
- (CGPoint)translationInView:(UIView *)v { (void)v; return _trans; }
- (void)setVelocity:(CGPoint)vel { _vel = vel; }
- (CGPoint)velocityInView:(UIView *)v { (void)v; return _vel; }
- (NSInteger)state { return _state; }
- (void)fireWithState:(NSInteger)st {
	_state = st;
	if (_target && _action && class_respondsToSelector(object_getClass(_target), _action)) {
		((void (*)(id, SEL, id))objc_msgSend)(_target, _action, self);
	}
}
@end

@interface UILongPressGestureRecognizer : NSObject {
	id _target; SEL _action;
	double _minDur;
	NSInteger _state;
}
- (id)initWithTarget:(id)target action:(SEL)action;
- (void)setMinimumPressDuration:(double)d;
- (double)minimumPressDuration;
- (NSInteger)state;
- (void)fire;
@end
@implementation UILongPressGestureRecognizer
- (id)initWithTarget:(id)target action:(SEL)action { self = [super init]; if (self) { _target = target; _action = action; _minDur = 0.5; } return self; }
- (void)setMinimumPressDuration:(double)d { _minDur = d; }
- (double)minimumPressDuration { return _minDur; }
- (NSInteger)state { return _state; }
- (void)fire {
	_state = 1;
	if (_target && _action && class_respondsToSelector(object_getClass(_target), _action)) {
		((void (*)(id, SEL, id))objc_msgSend)(_target, _action, self);
	}
}
@end

/* ==== #536: CGContextStrokeEllipseInRect/AddArc/AddQuadCurveToPoint, sizeToFit/sizeThatFits:, scrollRectToVisible: ==== */
void CGContextStrokeEllipseInRect(void *c, CGRect r) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	CGRect tr = CGRectApplyAffineTransform(r, ctx->st.ctm);
	double cx = tr.origin.x + tr.size.width * 0.5, cy = tr.origin.y + tr.size.height * 0.5;
	double rx = tr.size.width * 0.5, ry = tr.size.height * 0.5;
	if (rx <= 0.0 || ry <= 0.0) return;
	for (int i = 0; i < 36; i++) {
		double a = (double)i * (6.283185307179586 / 36.0);
		int px = (int)(cx + rx * cos(a) + 0.5), py = (int)(cy + ry * sin(a) + 0.5);
		cg_blend_px(ctx, px, py, ctx->st.stroke);
	}
}
void CGContextAddArc(void *c, double cx, double cy, double rad, double a0, double a1, int clockwise) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	if (clockwise && a1 > a0) a1 -= 6.283185307179586;
	if (!clockwise && a1 < a0) a1 += 6.283185307179586;
	for (int i = 0; i <= 16; i++) {
		double t = (double)i / 16.0, a = a0 + (a1 - a0) * t;
		double x = cx + rad * cos(a), y = cy + rad * sin(a);
		if (i == 0 && ctx->npts == 0u) CGContextMoveToPoint(c, x, y);
		else CGContextAddLineToPoint(c, x, y);
	}
}
void CGContextAddQuadCurveToPoint(void *c, double cpx, double cpy, double x, double y) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx || ctx->npts == 0u) return;
	double x0 = ctx->pts[ctx->npts - 1u].x, y0 = ctx->pts[ctx->npts - 1u].y;
	for (int i = 1; i <= 8; i++) {
		double t = (double)i / 8.0, u = 1.0 - t;
		double px = u * u * x0 + 2.0 * u * t * cpx + t * t * x;
		double py = u * u * y0 + 2.0 * u * t * cpy + t * t * y;
		CGContextAddLineToPoint(c, px, py);
	}
}

@interface UIView (LayoutFit536)
- (CGSize)sizeThatFits:(CGSize)size;
- (void)sizeToFit;
@end
@implementation UIView (LayoutFit536)
- (CGSize)sizeThatFits:(CGSize)size {
	(void)size;
	return (CGSize){ (double)_w, (double)_h };
}
- (void)sizeToFit {
	CGSize s = [self sizeThatFits:(CGSize){ (double)_w, (double)_h }];
	if (s.width >= 0.0 && s.height >= 0.0) [self setFrame:(CGRect){ { (double)_x, (double)_y }, s }];
}
@end

@interface UIScrollView (Scroll536)
- (void)scrollRectToVisible:(CGRect)rect animated:(BOOL)animated;
@end
@implementation UIScrollView (Scroll536)
- (void)scrollRectToVisible:(CGRect)rect animated:(BOOL)animated {
	(void)animated;
	int nx = _offsetX, ny = _offsetY;
	if (rect.origin.x < (double)nx) nx = (int)rect.origin.x;
	else if (rect.origin.x + rect.size.width > (double)(nx + _w)) nx = (int)(rect.origin.x + rect.size.width) - _w;
	if (rect.origin.y < (double)ny) ny = (int)rect.origin.y;
	else if (rect.origin.y + rect.size.height > (double)(ny + _h)) ny = (int)(rect.origin.y + rect.size.height) - _h;
	[self setContentOffsetX:nx y:ny];
}
@end

/* ==== #537: CGContextRotateCTM/Cap/Join/Dash, CGImageCreateWithImageInRect, NSStringFromCGRect, UIRefreshControl/UIStepper/HeaderFooter ==== */
size_t CGBitmapContextGetBytesPerRow(void *c) { return c ? ((struct cg_bctx *)c)->bpr : 0ul; }
void CGContextRotateCTM(void *c, double angle) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (ctx) ctx->st.ctm = CGAffineTransformConcat(CGAffineTransformMakeRotation(angle), ctx->st.ctm);
}
void CGContextSetLineCap(void *c, int cap) { struct cg_bctx *ctx = (struct cg_bctx *)c; if (ctx) ctx->st.line_cap = cap; }
void CGContextSetLineJoin(void *c, int join) { struct cg_bctx *ctx = (struct cg_bctx *)c; if (ctx) ctx->st.line_join = join; }
void CGContextSetLineDash(void *c, double phase, const double *lengths, size_t count) {
	struct cg_bctx *ctx = (struct cg_bctx *)c; if (!ctx) return;
	if (!lengths || count == 0ul) { ctx->st.dash_n = 0; ctx->st.dash_phase = 0.0; return; }
	if (count > 4ul) count = 4ul;
	ctx->st.dash_phase = phase;
	ctx->st.dash_n = (int)count;
	for (size_t i = 0ul; i < count; i++) ctx->st.dash[i] = (lengths[i] > 0.0) ? lengths[i] : 0.0;
}
void *CGImageCreateWithImageInRect(void *img, CGRect rect) {
	struct cg_image *src = (struct cg_image *)img;
	if (!src || !src->rgba) return (void *)0;
	int x0 = (int)rect.origin.x, y0 = (int)rect.origin.y;
	int rw = (int)rect.size.width, rh = (int)rect.size.height;
	if (x0 < 0) { rw += x0; x0 = 0; }
	if (y0 < 0) { rh += y0; y0 = 0; }
	if (x0 + rw > (int)src->w) rw = (int)src->w - x0;
	if (y0 + rh > (int)src->h) rh = (int)src->h - y0;
	if (rw <= 0 || rh <= 0) return (void *)0;
	struct cg_image *out = (struct cg_image *)ios18_malloc(sizeof(*out));
	if (!out) return (void *)0;
	out->w = (size_t)rw; out->h = (size_t)rh;
	out->rgba = (uint8_t *)ios18_malloc((size_t)rw * (size_t)rh * 4ul);
	if (!out->rgba) { ios18_free(out); return (void *)0; }
	for (int y = 0; y < rh; y++)
		ios18_memcpy(out->rgba + (size_t)y * (size_t)rw * 4ul,
		             src->rgba + ((size_t)(y0 + y) * src->w + (size_t)x0) * 4ul,
		             (size_t)rw * 4ul);
	return out;
}
NSString *NSStringFromCGRect(CGRect r) {
	extern int ios18_snprintf(char *buf, size_t cap, const char *fmt, ...);
	char b[96];
	ios18_snprintf(b, sizeof(b), "{{%.1f, %.1f}, {%.1f, %.1f}}", r.origin.x, r.origin.y, r.size.width, r.size.height);
	return [NSString stringWithUTF8String:b];
}

@interface UITableViewHeaderFooterView : UIView { NSString *_reuseID; UILabel *_textLabel; }
- (id)initWithReuseIdentifier:(NSString *)rid;
- (NSString *)reuseIdentifier;
- (UILabel *)textLabel;
@end
@implementation UITableViewHeaderFooterView
- (id)initWithReuseIdentifier:(NSString *)rid {
	self = [super init];
	if (self) {
		_reuseID = (NSString *)objc_retain(rid ? rid : @"");
		_textLabel = (UILabel *)objc_retain([[UILabel alloc] init]);
		[self addSubview:_textLabel];
	}
	return self;
}
- (NSString *)reuseIdentifier { return _reuseID; }
- (UILabel *)textLabel { return _textLabel; }
- (void)dealloc { objc_release(_reuseID); objc_release(_textLabel); [super dealloc]; }
@end

@interface UIRefreshControl : UIView { BOOL _refreshing; }
- (BOOL)isRefreshing;
- (void)beginRefreshing;
- (void)endRefreshing;
@end
@implementation UIRefreshControl
- (BOOL)isRefreshing { return _refreshing; }
- (void)beginRefreshing { _refreshing = YES; }
- (void)endRefreshing { _refreshing = NO; }
@end

@interface UIStepper : UIView { double _val, _min, _max, _step; BOOL _wraps; }
- (double)value;
- (void)setValue:(double)v;
- (double)minimumValue;
- (void)setMinimumValue:(double)v;
- (double)maximumValue;
- (void)setMaximumValue:(double)v;
- (double)stepValue;
- (void)setStepValue:(double)v;
- (BOOL)wraps;
- (void)setWraps:(BOOL)w;
- (void)increment;
- (void)decrement;
@end
@implementation UIStepper
- (id)init { self = [super init]; if (self) { _min = 0.0; _max = 100.0; _step = 1.0; _val = 0.0; } return self; }
- (double)value { return _val; }
- (void)setValue:(double)v {
	if (_wraps && _max > _min) {
		if (v > _max) v = _min;
		else if (v < _min) v = _max;
	} else {
		if (v < _min) v = _min;
		if (v > _max) v = _max;
	}
	_val = v;
}
- (double)minimumValue { return _min; }
- (void)setMinimumValue:(double)v { _min = v; if (_val < _min) _val = _min; }
- (double)maximumValue { return _max; }
- (void)setMaximumValue:(double)v { _max = v; if (_val > _max) _val = _max; }
- (double)stepValue { return _step; }
- (void)setStepValue:(double)v { _step = (v > 0.0) ? v : 1.0; }
- (BOOL)wraps { return _wraps; }
- (void)setWraps:(BOOL)w { _wraps = w; }
- (void)increment { [self setValue:_val + _step]; }
- (void)decrement { [self setValue:_val - _step]; }
@end

/* ==== #538: CGContextSetAlpha, CAShapeLayer, CAGradientLayer, UIPickerView ==== */
void CGContextSetAlpha(void *c, double alpha) {
	struct cg_bctx *ctx = (struct cg_bctx *)c;
	if (!ctx) return;
	if (alpha < 0.0) alpha = 0.0; else if (alpha > 1.0) alpha = 1.0;
	ctx->st.alpha = alpha;
}

@interface CAShapeLayer : CALayer {
	UIBezierPath *_path;
	UIColor *_fillColor;
	UIColor *_strokeColor;
	double _lineWidth;
}
- (void)setPath:(UIBezierPath *)p;
- (UIBezierPath *)path;
- (void)setFillColor:(UIColor *)c;
- (UIColor *)fillColor;
- (void)setStrokeColor:(UIColor *)c;
- (UIColor *)strokeColor;
- (void)setLineWidth:(double)w;
- (double)lineWidth;
- (void)drawInContext:(void *)bctx;
@end
@implementation CAShapeLayer
- (id)init { self = [super init]; if (self) _lineWidth = 1.0; return self; }
- (void)setPath:(UIBezierPath *)p { objc_release(_path); _path = (UIBezierPath *)objc_retain(p); }
- (UIBezierPath *)path { return _path; }
- (void)setFillColor:(UIColor *)c { objc_release(_fillColor); _fillColor = (UIColor *)objc_retain(c); }
- (UIColor *)fillColor { return _fillColor; }
- (void)setStrokeColor:(UIColor *)c { objc_release(_strokeColor); _strokeColor = (UIColor *)objc_retain(c); }
- (UIColor *)strokeColor { return _strokeColor; }
- (void)setLineWidth:(double)w { _lineWidth = (w > 0.0) ? w : 1.0; }
- (double)lineWidth { return _lineWidth; }
- (void)drawInContext:(void *)bctx {
	if (!bctx || !_path || _hidden) return;
	CGContextSaveGState(bctx);
	CGContextSetAlpha(bctx, _opacity);
	CGContextSetLineWidth(bctx, _lineWidth);
	if (_fillColor) {
		double r=0, g=0, b=0, a=1; [_fillColor getRed:&r green:&g blue:&b alpha:&a];
		CGContextSetRGBFillColor(bctx, r, g, b, a);
		[_path fillInContext:bctx];
	}
	if (_strokeColor) {
		double r=0, g=0, b=0, a=1; [_strokeColor getRed:&r green:&g blue:&b alpha:&a];
		CGContextSetRGBStrokeColor(bctx, r, g, b, a);
		[_path strokeInContext:bctx];
	}
	CGContextRestoreGState(bctx);
}
- (void)dealloc { objc_release(_path); objc_release(_fillColor); objc_release(_strokeColor); [super dealloc]; }
@end

@interface CAGradientLayer : CALayer {
	NSArray *_colors;
	CGPoint _startPoint;
	CGPoint _endPoint;
}
- (void)setColors:(NSArray *)cols;
- (NSArray *)colors;
- (void)setStartPoint:(CGPoint)p;
- (CGPoint)startPoint;
- (void)setEndPoint:(CGPoint)p;
- (CGPoint)endPoint;
- (void)drawInContext:(void *)bctx inRect:(CGRect)rect;
@end
@implementation CAGradientLayer
- (id)init {
	self = [super init];
	if (self) { _startPoint = (CGPoint){ 0.5, 0.0 }; _endPoint = (CGPoint){ 0.5, 1.0 }; }
	return self;
}
- (void)setColors:(NSArray *)cols { objc_release(_colors); _colors = (NSArray *)objc_retain(cols); }
- (NSArray *)colors { return _colors; }
- (void)setStartPoint:(CGPoint)p { _startPoint = p; }
- (CGPoint)startPoint { return _startPoint; }
- (void)setEndPoint:(CGPoint)p { _endPoint = p; }
- (CGPoint)endPoint { return _endPoint; }
- (void)drawInContext:(void *)bctx inRect:(CGRect)rect {
	if (!bctx || !_colors || [_colors count] < 2ul || _hidden) return;
	UIColor *u0 = (UIColor *)[_colors objectAtIndex:0ul];
	UIColor *u1 = (UIColor *)[_colors objectAtIndex:[_colors count] - 1ul];
	double r0=0, g0=0, b0=0, a0=1, r1=0, g1=0, b1=0, a1=1;
	[u0 getRed:&r0 green:&g0 blue:&b0 alpha:&a0];
	[u1 getRed:&r1 green:&g1 blue:&b1 alpha:&a1];
	uint8_t c0[4] = { cg_clamp_u8(r0), cg_clamp_u8(g0), cg_clamp_u8(b0), cg_clamp_u8(a0) };
	uint8_t c1[4] = { cg_clamp_u8(r1), cg_clamp_u8(g1), cg_clamp_u8(b1), cg_clamp_u8(a1) };
	CGPoint p0 = { rect.origin.x + _startPoint.x * rect.size.width, rect.origin.y + _startPoint.y * rect.size.height };
	CGPoint p1 = { rect.origin.x + _endPoint.x * rect.size.width, rect.origin.y + _endPoint.y * rect.size.height };
	CGContextSaveGState(bctx);
	CGContextSetAlpha(bctx, _opacity);
	CGContextDrawLinearGradient(bctx, rect, p0, p1, c0, c1);
	CGContextRestoreGState(bctx);
}
- (void)dealloc { objc_release(_colors); [super dealloc]; }
@end

@interface UIPickerView : UIView {
	id _dataSource;
	id _delegate;
	NSInteger _sel[8];
}
- (void)setDataSource:(id)ds;
- (id)dataSource;
- (void)setDelegate:(id)del;
- (id)delegate;
- (NSInteger)numberOfComponents;
- (void)selectRow:(NSInteger)row inComponent:(NSInteger)comp animated:(BOOL)anim;
- (NSInteger)selectedRowInComponent:(NSInteger)comp;
- (void)reloadAllComponents;
@end
@implementation UIPickerView
- (void)setDataSource:(id)ds { _dataSource = ds; }
- (id)dataSource { return _dataSource; }
- (void)setDelegate:(id)del { _delegate = del; }
- (id)delegate { return _delegate; }
- (NSInteger)numberOfComponents {
	if (_dataSource && class_respondsToSelector(object_getClass(_dataSource), @selector(numberOfComponentsInPickerView:))) {
		return ((NSInteger (*)(id, SEL, id))objc_msgSend)(_dataSource, @selector(numberOfComponentsInPickerView:), self);
	}
	return 1;
}
- (void)selectRow:(NSInteger)row inComponent:(NSInteger)comp animated:(BOOL)anim {
	(void)anim;
	if (comp >= 0 && comp < 8) {
		_sel[comp] = row;
		if (_delegate && class_respondsToSelector(object_getClass(_delegate), @selector(pickerView:didSelectRow:inComponent:))) {
			((void (*)(id, SEL, id, NSInteger, NSInteger))objc_msgSend)(_delegate, @selector(pickerView:didSelectRow:inComponent:), self, row, comp);
		}
	}
}
- (NSInteger)selectedRowInComponent:(NSInteger)comp { return (comp >= 0 && comp < 8) ? _sel[comp] : -1; }
- (void)reloadAllComponents {
	NSInteger nc = [self numberOfComponents];
	if (nc > 8) nc = 8;
	for (NSInteger i = 0; i < nc; i++) if (_sel[i] < 0) _sel[i] = 0;
}
@end
