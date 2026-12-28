/*
 * Genuine 64-bit ARM64 iOS 18.0 UIKit.framework (/System/Library/Frameworks/UIKit.framework/UIKit).
 * Links Foundation.framework -> libobjc.A.dylib -> libSystem.B.dylib (4-layer transitive DAG).
 * Implements UIColor, CGContext (240x16 ST7789 RGB565 rasterizer + 5x7 glyph font +
 * shadow FNV-1a readback), UIView, UILabel, UIButton, UIWindow, and UIApplication.
 */
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef unsigned long NSUInteger;
typedef signed char BOOL;
#define YES ((BOOL)1)
#define NO  ((BOOL)0)

extern void *ios18_malloc(size_t n);
extern void  ios18_free(void *p);
extern void *ios18_memset(void *dst, int c, size_t n);
extern void *ios18_memcpy(void *dst, const void *src, size_t n);
extern size_t ios18_strlen(const char *s);
extern uint32_t ios18_fnv1a(const uint8_t *buf, uint32_t len);
extern int sys_open(const char *path, int flags, int mode);
extern int sys_close(int fd);
extern int sys_ioctl(int fd, unsigned long req, void *arg);

@interface NSObject {
	void *_isa;
}
+ (id)alloc;
- (id)init;
@end

@interface NSString : NSObject
+ (NSString *)stringWithUTF8String:(const char *)cstr;
- (const char *)UTF8String;
- (NSUInteger)length;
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

/* Minimal crisp 5x7 uppercase/digit/symbol font (only glyphs used by status UI) */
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
	case 'I': rows[0]=0x0e;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x0e;break;
	case 'J': rows[0]=0x07;rows[1]=0x02;rows[2]=0x02;rows[3]=0x02;rows[4]=0x12;rows[5]=0x12;rows[6]=0x0c;break;
	case 'K': rows[0]=0x11;rows[1]=0x12;rows[2]=0x14;rows[3]=0x18;rows[4]=0x14;rows[5]=0x12;rows[6]=0x11;break;
	case 'L': rows[0]=0x10;rows[1]=0x10;rows[2]=0x10;rows[3]=0x10;rows[4]=0x10;rows[5]=0x10;rows[6]=0x1f;break;
	case 'M': rows[0]=0x11;rows[1]=0x1b;rows[2]=0x15;rows[3]=0x15;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11;break;
	case 'N': rows[0]=0x11;rows[1]=0x19;rows[2]=0x15;rows[3]=0x13;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11;break;
	case 'O': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0e;break;
	case 'P': rows[0]=0x1e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1e;rows[4]=0x10;rows[5]=0x10;rows[6]=0x10;break;
	case 'R': rows[0]=0x1e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1e;rows[4]=0x14;rows[5]=0x12;rows[6]=0x11;break;
	case 'S': rows[0]=0x0f;rows[1]=0x10;rows[2]=0x10;rows[3]=0x0e;rows[4]=0x01;rows[5]=0x01;rows[6]=0x1e;break;
	case 'T': rows[0]=0x1f;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x04;break;
	case 'U': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0e;break;
	case 'V': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x0a;rows[6]=0x04;break;
	case 'W': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x15;rows[4]=0x15;rows[5]=0x1b;rows[6]=0x11;break;
	case '0': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x13;rows[3]=0x15;rows[4]=0x19;rows[5]=0x11;rows[6]=0x0e;break;
	case '1': rows[0]=0x04;rows[1]=0x0c;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x0e;break;
	case '4': rows[0]=0x02;rows[1]=0x06;rows[2]=0x0a;rows[3]=0x12;rows[4]=0x1f;rows[5]=0x02;rows[6]=0x02;break;
	case '8': rows[0]=0x0e;rows[1]=0x11;rows[2]=0x11;rows[3]=0x0e;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0e;break;
	case '-': rows[3]=0x1f;break;
	case '!': rows[0]=0x04;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[6]=0x04;break;
	default: break;
	}
}

@interface UIColor : NSObject {
	uint16_t _rgb565;
}
+ (UIColor *)colorWithRGB565:(uint16_t)c;
- (uint16_t)rgb565;
@end

@implementation UIColor
+ (UIColor *)colorWithRGB565:(uint16_t)c {
	UIColor *u = [[UIColor alloc] init];
	if (u) u->_rgb565 = c;
	return u;
}
- (uint16_t)rgb565 { return _rgb565; }
@end

@interface CGContext : NSObject {
	uint8_t _buf[16 * 480]; /* 240x16 big-endian RGB565 ST7789 shadow window */
}
- (void)clear:(uint16_t)rgb565;
- (void)fillRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c;
- (void)strokeRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c;
- (void)drawText:(const char *)s x:(int)x y:(int)y color:(uint16_t)fg scale:(int)sc;
- (int)presentAndVerify;
@end

@implementation CGContext
static void put_px(uint8_t *buf, int x, int y, uint16_t c) {
	if (x < 0 || x >= 240 || y < 0 || y >= 16) return;
	uint8_t *p = buf + y * 480 + x * 2;
	p[0] = (uint8_t)(c >> 8);
	p[1] = (uint8_t)(c & 0xffu);
}
- (void)clear:(uint16_t)rgb565 {
	for (int y = 0; y < 16; y++)
		for (int x = 0; x < 240; x++) put_px(_buf, x, y, rgb565);
}
- (void)fillRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c {
	for (int yy = y; yy < y + h; yy++)
		for (int xx = x; xx < x + w; xx++) put_px(_buf, xx, yy, c);
}
- (void)strokeRectX:(int)x y:(int)y w:(int)w h:(int)h color:(uint16_t)c {
	for (int xx = x; xx < x + w; xx++) { put_px(_buf, xx, y, c); put_px(_buf, xx, y + h - 1, c); }
	for (int yy = y; yy < y + h; yy++) { put_px(_buf, x, yy, c); put_px(_buf, x + w - 1, yy, c); }
}
- (void)drawText:(const char *)s x:(int)x y:(int)y color:(uint16_t)fg scale:(int)sc {
	if (!s) return;
	if (sc < 1) sc = 1;
	int cx = x;
	for (size_t i = 0; s[i] && cx + 5 * sc < 240; i++) {
		uint8_t rows[7];
		glyph_5x7(s[i], rows);
		for (int ry = 0; ry < 7; ry++)
			for (int rx = 0; rx < 5; rx++)
				if (rows[ry] & (1u << (4 - rx)))
					for (int sy = 0; sy < sc; sy++)
						for (int sx = 0; sx < sc; sx++)
							put_px(_buf, cx + rx * sc + sx, y + ry * sc + sy, fg);
		cx += 6 * sc;
	}
}
- (int)presentAndVerify {
	int fb = sys_open("/dev/fb0", 2, 0);
	if (fb < 0) return -1;
	struct fb0_user_row row;
	uint32_t expected_fnv = ios18_fnv1a(_buf, 16u * 480u);
	for (uint32_t y = 0u; y < 16u; y++) {
		ios18_memset(&row, 0, sizeof(row));
		row.op = 1u;
		row.y = 240u + y;
		ios18_memcpy(row.be_rgb565, _buf + y * 480u, 480u);
		if (sys_ioctl(fb, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) {
			sys_close(fb); return -2;
		}
	}
	uint8_t *rb = (uint8_t *)ios18_malloc(16u * 480u);
	if (!rb) { sys_close(fb); return -3; }
	for (uint32_t y = 0u; y < 16u; y++) {
		ios18_memset(&row, 0, sizeof(row));
		row.op = 2u;
		row.y = 240u + y;
		if (sys_ioctl(fb, 0xc2004d75ul, &row) != 0 || row.magic != 0x57524246u) {
			ios18_free(rb); sys_close(fb); return -4;
		}
		ios18_memcpy(rb + y * 480u, row.be_rgb565, 480u);
	}
	uint32_t got_fnv = ios18_fnv1a(rb, 16u * 480u);
	ios18_free(rb);
	sys_close(fb);
	return (got_fnv == expected_fnv) ? 0 : -5;
}
@end

@interface UIView : NSObject {
	int _x, _y, _w, _h;
	UIColor *_bg;
	NSArray *_subviews;
}
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h;
- (void)setBackgroundColor:(UIColor *)c;
- (void)addSubview:(UIView *)v;
- (void)drawInContext:(CGContext *)ctx;
@end

@implementation UIView
- (id)init {
	self = [super init];
	if (self) _subviews = [NSArray array];
	return self;
}
- (void)setFrameX:(int)x y:(int)y w:(int)w h:(int)h { _x = x; _y = y; _w = w; _h = h; }
- (void)setBackgroundColor:(UIColor *)c { _bg = c; }
- (void)addSubview:(UIView *)v { [_subviews addObject:v]; }
- (void)drawInContext:(CGContext *)ctx {
	if (_bg) [ctx fillRectX:_x y:_y w:_w h:_h color:[_bg rgb565]];
	NSUInteger n = [_subviews count];
	for (NSUInteger i = 0; i < n; i++) {
		[(UIView *)[_subviews objectAtIndex:i] drawInContext:ctx];
	}
}
@end

@interface UILabel : UIView {
	NSString *_text;
	UIColor *_textColor;
}
- (void)setText:(NSString *)t;
- (void)setTextColor:(UIColor *)c;
- (NSString *)text;
@end

@implementation UILabel
- (void)setText:(NSString *)t { _text = t; }
- (void)setTextColor:(UIColor *)c { _textColor = c; }
- (NSString *)text { return _text; }
- (void)drawInContext:(CGContext *)ctx {
	[super drawInContext:ctx];
	if (_text) {
		uint16_t fg = _textColor ? [_textColor rgb565] : 0xffffu;
		[ctx drawText:[_text UTF8String] x:_x + 3 y:_y + 4 color:fg scale:1];
	}
}
@end

@interface UIButton : UIView {
	NSString *_title;
	BOOL _selected;
}
- (void)setTitle:(NSString *)t;
- (void)setSelected:(BOOL)s;
@end

@implementation UIButton
- (void)setTitle:(NSString *)t { _title = t; }
- (void)setSelected:(BOOL)s { _selected = s; }
- (void)drawInContext:(CGContext *)ctx {
	uint16_t fill = _selected ? 0x05ffu : 0x0015u;
	[ctx fillRectX:_x y:_y w:_w h:_h color:fill];
	[ctx strokeRectX:_x y:_y w:_w h:_h color:0xffffu];
	if (_title) [ctx drawText:[_title UTF8String] x:_x + 6 y:_y + 3 color:0xffffu scale:1];
}
@end

@interface UIWindow : UIView {
	UIView *_root;
}
- (void)setRootView:(UIView *)v;
- (int)renderAndVerifyOnFB0;
@end

@implementation UIWindow
- (void)setRootView:(UIView *)v { _root = v; }
- (int)renderAndVerifyOnFB0 {
	CGContext *ctx = [[CGContext alloc] init];
	if (!ctx) return -1;
	[ctx clear:0x0008u];
	[ctx strokeRectX:0 y:0 w:240 h:16 color:0x07ffu];
	if (_root) [_root drawInContext:ctx];
	return [ctx presentAndVerify];
}
@end

@interface UIApplication : NSObject
+ (uint32_t)sampleInputMagic;
@end

@implementation UIApplication
+ (uint32_t)sampleInputMagic {
	int ifd = sys_open("/dev/input0", 0, 0);
	if (ifd < 0) return 0u;
	struct input_live_pkt il;
	ios18_memset(&il, 0, sizeof(il));
	int rc = sys_ioctl(ifd, 0x40304d72ul, &il);
	sys_close(ifd);
	return (rc == 0) ? il.magic : 0u;
}
@end
