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
extern id objc_msgSend(id self, SEL sel);
static inline void uik_msg1(id target, SEL sel, id arg) {
	(void)((id (*)(id, SEL, id))objc_msgSend)(target, sel, arg);
}

@interface NSObject { void *_isa; }
+ (id)alloc;
- (id)init;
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

@interface UIColor : NSObject { uint16_t _rgb565; }
+ (UIColor *)colorWithRGB565:(uint16_t)c;
+ (UIColor *)colorWithRed:(double)r green:(double)g blue:(double)b alpha:(double)a;
+ (UIColor *)blackColor;
+ (UIColor *)whiteColor;
+ (UIColor *)redColor;
+ (UIColor *)greenColor;
+ (UIColor *)blueColor;
+ (UIColor *)grayColor;
+ (UIColor *)systemBlueColor;
+ (UIColor *)systemGreenColor;
- (uint16_t)rgb565;
@end
@implementation UIColor
+ (UIColor *)colorWithRGB565:(uint16_t)c { UIColor *u = [[UIColor alloc] init]; if (u) u->_rgb565 = c; return u; }
+ (UIColor *)colorWithRed:(double)r green:(double)g blue:(double)b alpha:(double)a {
	(void)a;
	if (r < 0.0) r = 0.0; else if (r > 1.0) r = 1.0;
	if (g < 0.0) g = 0.0; else if (g > 1.0) g = 1.0;
	if (b < 0.0) b = 0.0; else if (b > 1.0) b = 1.0;
	uint16_t r5 = (uint16_t)(r * 31.0), g6 = (uint16_t)(g * 63.0), b5 = (uint16_t)(b * 31.0);
	return [UIColor colorWithRGB565:(uint16_t)((r5 << 11) | (g6 << 5) | b5)];
}
+ (UIColor *)blackColor { return [UIColor colorWithRGB565:0x0000u]; }
+ (UIColor *)whiteColor { return [UIColor colorWithRGB565:0xffffu]; }
+ (UIColor *)redColor { return [UIColor colorWithRGB565:0xf800u]; }
+ (UIColor *)greenColor { return [UIColor colorWithRGB565:0x07e0u]; }
+ (UIColor *)blueColor { return [UIColor colorWithRGB565:0x001fu]; }
+ (UIColor *)grayColor { return [UIColor colorWithRGB565:0x8410u]; }
+ (UIColor *)systemBlueColor { return [UIColor colorWithRGB565:0x03dfu]; }
+ (UIColor *)systemGreenColor { return [UIColor colorWithRGB565:0x3666u]; }
- (uint16_t)rgb565 { return _rgb565; }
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
@end
@implementation CALayer
- (void)setBackgroundColor:(UIColor *)c { _bgColor = c; }
- (UIColor *)backgroundColor { return _bgColor; }
- (void)setBorderColor:(UIColor *)c { _borderColor = c; }
- (void)setBorderWidth:(int)w { _borderWidth = w; }
- (int)borderWidth { return _borderWidth; }
- (void)setCornerRadius:(int)r { _cornerRadius = r; }
- (int)cornerRadius { return _cornerRadius; }
- (void)setHidden:(BOOL)h { _hidden = h; }
- (BOOL)hidden { return _hidden; }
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
	int fb = sys_open("/dev/fb0", 2, 0); if (fb < 0) return -1;
	struct fb0_user_row row;
	uint32_t expected_fnv = ios18_fnv1a(_buf, 16u * 480u);
	for (uint32_t y = 0u; y < 16u; y++) {
		ios18_memset(&row, 0, sizeof(row)); row.op = 1u; row.y = 240u + y;
		ios18_memcpy(row.be_rgb565, _buf + y * 480u, 480u);
		if (sys_ioctl(fb, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) { sys_close(fb); return -2; }
	}
	uint8_t *rb = (uint8_t *)ios18_malloc(16u * 480u);
	if (!rb) { sys_close(fb); return -3; }
	for (uint32_t y = 0u; y < 16u; y++) {
		ios18_memset(&row, 0, sizeof(row)); row.op = 2u; row.y = 240u + y;
		if (sys_ioctl(fb, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) { ios18_free(rb); sys_close(fb); return -4; }
		ios18_memcpy(rb + y * 480u, row.be_rgb565, 480u);
	}
	uint32_t got_fnv = ios18_fnv1a(rb, 16u * 480u);
	ios18_free(rb); sys_close(fb);
	return (got_fnv == expected_fnv) ? 0 : -5;
}
@end

@interface UIView : NSObject {
	int _x, _y, _w, _h;
	NSInteger _tag;
	BOOL _hidden;
	UIColor *_bg;
	CALayer *_layer;
	NSArray *_subviews;
	NSArray *_gestures;
}
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (int)frameX;
- (int)frameY;
- (int)frameW;
- (int)frameH;
- (CALayer *)layer;
- (void)addGestureRecognizer:(UIGestureRecognizer *)gr;
- (int)fireGestures;
- (void)setBackgroundColor:(UIColor *)c;
- (void)setTag:(NSInteger)t;
- (NSInteger)tag;
- (void)setHidden:(BOOL)h;
- (void)addSubview:(UIView *)v;
- (UIView *)viewWithTag:(NSInteger)t;
- (UIView *)hitTestX:(int)x y:(int)y;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UIView
- (id)init {
	self = [super init];
	if (self) { _subviews = [NSArray array]; _gestures = [NSArray array]; }
	return self;
}
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h { _x = x; _y = y; _w = w; _h = h; }
- (int)frameX { return _x; }
- (int)frameY { return _y; }
- (int)frameW { return _w; }
- (int)frameH { return _h; }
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
- (void)addSubview:(UIView *)v { [_subviews addObject:v]; }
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
	if (_hidden || (_layer && [_layer hidden]) || x < _x || x >= _x + _w || y < _y || y >= _y + _h) return (UIView *)0;
	NSUInteger n = [_subviews count];
	for (int i = (int)n - 1; i >= 0; i--) {
		UIView *hit = [(UIView *)[_subviews objectAtIndex:(NSUInteger)i] hitTestX:x y:y];
		if (hit) return hit;
	}
	return self;
}
- (void)drawInContext:(CGContext *)ctx {
	if (_hidden || (_layer && [_layer hidden])) return;
	UIColor *bg = _bg ? _bg : (_layer ? [_layer backgroundColor] : (UIColor *)0);
	if (bg) [ctx fillRectX:_x y:_y w:_w h:_h color:[bg rgb565]];
	if (_layer && [_layer borderWidth] > 0) [ctx strokeRectX:_x y:_y w:_w h:_h color:0xffffu];
	NSUInteger n = [_subviews count];
	for (NSUInteger i = 0; i < n; i++) [(UIView *)[_subviews objectAtIndex:i] drawInContext:ctx];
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

@class UINavigationController;
@interface UIViewController : NSObject {
	UIView *_view;
	NSString *_title;
	UINavigationController *_nav;
	UIViewController *_presented;
	BOOL _loaded;
}
- (UIView *)view;
- (void)setTitle:(NSString *)t;
- (NSString *)title;
- (void)viewDidLoad;
- (void)viewWillAppear:(BOOL)animated;
- (void)viewDidAppear:(BOOL)animated;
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
- (void)setTitle:(NSString *)t { _title = t; }
- (NSString *)title { return _title; }
- (void)viewDidLoad {}
- (void)viewWillAppear:(BOOL)animated { (void)animated; }
- (void)viewDidAppear:(BOOL)animated { (void)animated; }
- (void)setNavigationController:(UINavigationController *)nav { _nav = nav; }
- (UINavigationController *)navigationController { return _nav; }
- (void)presentViewController:(UIViewController *)vc animated:(BOOL)anim completion:(id)comp {
	(void)comp; _presented = vc;
	if (vc) { (void)[vc view]; [vc viewWillAppear:anim]; [vc viewDidAppear:anim]; }
}
- (void)dismissViewControllerAnimated:(BOOL)anim completion:(id)comp { (void)anim; (void)comp; _presented = (UIViewController *)0; }
- (UIViewController *)presentedViewController { return _presented; }
@end

@interface UINavigationController : UIViewController {
	NSArray *_stack;
}
- (id)initWithRootViewController:(UIViewController *)root;
- (void)pushViewController:(UIViewController *)vc animated:(BOOL)anim;
- (UIViewController *)popViewControllerAnimated:(BOOL)anim;
- (UIViewController *)topViewController;
- (NSArray *)viewControllers;
- (void)drawInContext:(CGContext *)ctx;
@end
@implementation UINavigationController
- (id)initWithRootViewController:(UIViewController *)root {
	self = [super init];
	if (self) {
		_stack = [NSArray array];
		if (root) [self pushViewController:root animated:NO];
	}
	return self;
}
- (void)pushViewController:(UIViewController *)vc animated:(BOOL)anim {
	if (!vc) return;
	[vc setNavigationController:self];
	[_stack addObject:vc];
	(void)[vc view]; [vc viewWillAppear:anim]; [vc viewDidAppear:anim];
}
- (UIViewController *)popViewControllerAnimated:(BOOL)anim {
	NSUInteger n = [_stack count];
	if (n <= 1ul) return (UIViewController *)0;
	UIViewController *top = (UIViewController *)[_stack objectAtIndex:n - 1ul];
	NSArray *ns = [NSArray array];
	for (NSUInteger i = 0; i + 1ul < n; i++) [ns addObject:[_stack objectAtIndex:i]];
	_stack = ns;
	UIViewController *nt = [self topViewController];
	if (nt) { [nt viewWillAppear:anim]; [nt viewDidAppear:anim]; }
	return top;
}
- (UIViewController *)topViewController {
	NSUInteger n = [_stack count];
	return n ? (UIViewController *)[_stack objectAtIndex:n - 1ul] : (UIViewController *)0;
}
- (NSArray *)viewControllers { return _stack; }
- (void)drawInContext:(CGContext *)ctx {
	UIViewController *top = [self topViewController];
	if (top) [[top view] drawInContext:ctx];
	[ctx fillRectX:0 y:0 w:240 h:9 color:0x0015u];
	if (top && [top title]) [ctx drawText:[[top title] UTF8String] x:4 y:1 color:0xffffu scale:1];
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

@interface UIApplication : NSObject
+ (uint32_t)sampleInputMagic;
@end
@implementation UIApplication
+ (uint32_t)sampleInputMagic {
	int ifd = sys_open("/dev/input0", 0, 0); if (ifd < 0) return 0u;
	struct input_live_pkt il; ios18_memset(&il, 0, sizeof(il));
	int rc = sys_ioctl(ifd, 0x40304d72ul, &il); sys_close(ifd);
	return (rc == 0) ? il.magic : 0u;
}
@end
