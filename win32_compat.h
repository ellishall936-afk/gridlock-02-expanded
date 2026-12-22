#pragma once
// Windows compatibility layer for GRIDLOCK '02
// Provides:
//  - OpenGL 4.1 Core function loader (via wglGetProcAddress)
//  - CoreFoundation / CoreGraphics / CoreText shim backed by GDI+
//  - Minimal POSIX helpers (mmap/munmap, usleep, S_ISREG)

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif

#include <windows.h>
#include <objidl.h>
#include <mmsystem.h>
#include <io.h>
#include <direct.h>
#include <process.h>
#include <sys/stat.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <GL/wglext.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <chrono>
#include <vector>

// MinGW <gdiplus.h> uses unqualified min/max when NOMINMAX is set.
#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))
#include <gdiplus.h>
#undef min
#undef max

// Undefine colliding Win32 macros that may clash with game identifiers.
#undef near
#undef far
#undef NEAR
#undef FAR
#undef ERROR
#undef DELETE
#undef IN
#undef OUT
#undef small
#undef RGB
#undef TRANSPARENT
#undef OPAQUE
#undef IGNORE
#undef ABSOLUTE
#undef RELATIVE
#undef ALTERNATE
#undef WINDING
#undef COPY
#undef STRICT
#undef rad1
#undef rad2
#undef Yield
#undef interface

// ============================================================================
//  POSIX helpers
// ============================================================================
#ifndef S_ISREG
#define S_ISREG(m) (((m) & _S_IFMT) == _S_IFREG)
#endif

#ifndef PROT_READ
#define PROT_READ 0x1
#define PROT_WRITE 0x2
#define MAP_ANON 0x20
#define MAP_PRIVATE 0x02
#endif

static inline void *mmap(void *, size_t len, int, int, int, long long) {
  return VirtualAlloc(nullptr, len, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
}
static inline int munmap(void *addr, size_t) {
  return VirtualFree(addr, 0, MEM_RELEASE) ? 0 : -1;
}
static inline void usleep(unsigned int us) {
  if (us >= 1000)
    Sleep(us / 1000);
  else if (us > 0)
    std::this_thread::sleep_for(std::chrono::microseconds(us));
}

#ifndef GL_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#endif
#ifndef GL_SILENCE_DEPRECATION
#define GL_SILENCE_DEPRECATION
#endif

// ============================================================================
//  OpenGL 4.1 Core function loader
// ============================================================================
#define WGL_GL_FUNCS(X)                                        \
  X(PFNGLACTIVETEXTUREPROC, glActiveTexture)                   \
  X(PFNGLATTACHSHADERPROC, glAttachShader)                     \
  X(PFNGLBEGINQUERYPROC, glBeginQuery)                         \
  X(PFNGLBINDBUFFERPROC, glBindBuffer)                         \
  X(PFNGLBINDBUFFERBASEPROC, glBindBufferBase)                 \
  X(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer)               \
  X(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer)             \
  X(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray)               \
  X(PFNGLBLENDFUNCSEPARATEPROC, glBlendFuncSeparate)           \
  X(PFNGLBLITFRAMEBUFFERPROC, glBlitFramebuffer)               \
  X(PFNGLBUFFERDATAPROC, glBufferData)                         \
  X(PFNGLCOMPILESHADERPROC, glCompileShader)                   \
  X(PFNGLCREATEPROGRAMPROC, glCreateProgram)                   \
  X(PFNGLCREATESHADERPROC, glCreateShader)                     \
  X(PFNGLDELETEBUFFERSPROC, glDeleteBuffers)                   \
  X(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers)         \
  X(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers)       \
  X(PFNGLDELETESHADERPROC, glDeleteShader)                     \
  X(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays)         \
  X(PFNGLDRAWELEMENTSINSTANCEDPROC, glDrawElementsInstanced)   \
  X(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray) \
  X(PFNGLENDQUERYPROC, glEndQuery)                             \
  X(PFNGLFRAMEBUFFERRENDERBUFFERPROC, glFramebufferRenderbuffer) \
  X(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D)     \
  X(PFNGLFRAMEBUFFERTEXTURELAYERPROC, glFramebufferTextureLayer) \
  X(PFNGLGENBUFFERSPROC, glGenBuffers)                         \
  X(PFNGLGENERATEMIPMAPPROC, glGenerateMipmap)                 \
  X(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers)               \
  X(PFNGLGENQUERIESPROC, glGenQueries)                         \
  X(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers)             \
  X(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays)               \
  X(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog)           \
  X(PFNGLGETPROGRAMIVPROC, glGetProgramiv)                     \
  X(PFNGLGETQUERYOBJECTIVPROC, glGetQueryObjectiv)             \
  X(PFNGLGETQUERYOBJECTUI64VPROC, glGetQueryObjectui64v)       \
  X(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog)             \
  X(PFNGLGETSHADERIVPROC, glGetShaderiv)                       \
  X(PFNGLGETUNIFORMBLOCKINDEXPROC, glGetUniformBlockIndex)     \
  X(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation)         \
  X(PFNGLLINKPROGRAMPROC, glLinkProgram)                       \
  X(PFNGLMULTIDRAWARRAYSPROC, glMultiDrawArrays)               \
  X(PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC, glRenderbufferStorageMultisample) \
  X(PFNGLSAMPLEMASKIPROC, glSampleMaski)                       \
  X(PFNGLSHADERSOURCEPROC, glShaderSource)                     \
  X(PFNGLTEXIMAGE2DMULTISAMPLEPROC, glTexImage2DMultisample)   \
  X(PFNGLTEXIMAGE3DPROC, glTexImage3D)                         \
  X(PFNGLTEXSUBIMAGE3DPROC, glTexSubImage3D)                   \
  X(PFNGLUNIFORM1FPROC, glUniform1f)                           \
  X(PFNGLUNIFORM1IPROC, glUniform1i)                           \
  X(PFNGLUNIFORM2FPROC, glUniform2f)                           \
  X(PFNGLUNIFORM3FPROC, glUniform3f)                           \
  X(PFNGLUNIFORM4FVPROC, glUniform4fv)                         \
  X(PFNGLUNIFORMBLOCKBINDINGPROC, glUniformBlockBinding)       \
  X(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv)             \
  X(PFNGLUSEPROGRAMPROC, glUseProgram)                         \
  X(PFNGLVERTEXATTRIB1FPROC, glVertexAttrib1f)                 \
  X(PFNGLVERTEXATTRIB4FPROC, glVertexAttrib4f)                 \
  X(PFNGLVERTEXATTRIBDIVISORPROC, glVertexAttribDivisor)       \
  X(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer)

#define WGL_DECL(type, name) static type wgl_fn_##name = nullptr;
WGL_GL_FUNCS(WGL_DECL)
#undef WGL_DECL

#define glActiveTexture wgl_fn_glActiveTexture
#define glAttachShader wgl_fn_glAttachShader
#define glBeginQuery wgl_fn_glBeginQuery
#define glBindBuffer wgl_fn_glBindBuffer
#define glBindBufferBase wgl_fn_glBindBufferBase
#define glBindFramebuffer wgl_fn_glBindFramebuffer
#define glBindRenderbuffer wgl_fn_glBindRenderbuffer
#define glBindVertexArray wgl_fn_glBindVertexArray
#define glBlendFuncSeparate wgl_fn_glBlendFuncSeparate
#define glBlitFramebuffer wgl_fn_glBlitFramebuffer
#define glBufferData wgl_fn_glBufferData
#define glCompileShader wgl_fn_glCompileShader
#define glCreateProgram wgl_fn_glCreateProgram
#define glCreateShader wgl_fn_glCreateShader
#define glDeleteBuffers wgl_fn_glDeleteBuffers
#define glDeleteFramebuffers wgl_fn_glDeleteFramebuffers
#define glDeleteRenderbuffers wgl_fn_glDeleteRenderbuffers
#define glDeleteShader wgl_fn_glDeleteShader
#define glDeleteVertexArrays wgl_fn_glDeleteVertexArrays
#define glDrawElementsInstanced wgl_fn_glDrawElementsInstanced
#define glEnableVertexAttribArray wgl_fn_glEnableVertexAttribArray
#define glEndQuery wgl_fn_glEndQuery
#define glFramebufferRenderbuffer wgl_fn_glFramebufferRenderbuffer
#define glFramebufferTexture2D wgl_fn_glFramebufferTexture2D
#define glFramebufferTextureLayer wgl_fn_glFramebufferTextureLayer
#define glGenBuffers wgl_fn_glGenBuffers
#define glGenerateMipmap wgl_fn_glGenerateMipmap
#define glGenFramebuffers wgl_fn_glGenFramebuffers
#define glGenQueries wgl_fn_glGenQueries
#define glGenRenderbuffers wgl_fn_glGenRenderbuffers
#define glGenVertexArrays wgl_fn_glGenVertexArrays
#define glGetProgramInfoLog wgl_fn_glGetProgramInfoLog
#define glGetProgramiv wgl_fn_glGetProgramiv
#define glGetQueryObjectiv wgl_fn_glGetQueryObjectiv
#define glGetQueryObjectui64v wgl_fn_glGetQueryObjectui64v
#define glGetShaderInfoLog wgl_fn_glGetShaderInfoLog
#define glGetShaderiv wgl_fn_glGetShaderiv
#define glGetUniformBlockIndex wgl_fn_glGetUniformBlockIndex
#define glGetUniformLocation wgl_fn_glGetUniformLocation
#define glLinkProgram wgl_fn_glLinkProgram
#define glMultiDrawArrays wgl_fn_glMultiDrawArrays
#define glRenderbufferStorageMultisample wgl_fn_glRenderbufferStorageMultisample
#define glSampleMaski wgl_fn_glSampleMaski
#define glShaderSource wgl_fn_glShaderSource
#define glTexImage2DMultisample wgl_fn_glTexImage2DMultisample
#define glTexImage3D wgl_fn_glTexImage3D
#define glTexSubImage3D wgl_fn_glTexSubImage3D
#define glUniform1f wgl_fn_glUniform1f
#define glUniform1i wgl_fn_glUniform1i
#define glUniform2f wgl_fn_glUniform2f
#define glUniform3f wgl_fn_glUniform3f
#define glUniform4fv wgl_fn_glUniform4fv
#define glUniformBlockBinding wgl_fn_glUniformBlockBinding
#define glUniformMatrix4fv wgl_fn_glUniformMatrix4fv
#define glUseProgram wgl_fn_glUseProgram
#define glVertexAttrib1f wgl_fn_glVertexAttrib1f
#define glVertexAttrib4f wgl_fn_glVertexAttrib4f
#define glVertexAttribDivisor wgl_fn_glVertexAttribDivisor
#define glVertexAttribPointer wgl_fn_glVertexAttribPointer

static inline void *win32_gl_proc(const char *name) {
  void *p = (void *)wglGetProcAddress(name);
  if (!p || p == (void *)1 || p == (void *)2 || p == (void *)3 || p == (void *)-1) {
    static HMODULE glMod = GetModuleHandleA("opengl32.dll");
    p = glMod ? (void *)GetProcAddress(glMod, name) : nullptr;
  }
  return p;
}

static inline bool win32_load_gl() {
  bool ok = true;
#define WGL_LOAD(type, name)                                     \
  wgl_fn_##name = (type)win32_gl_proc(#name);                    \
  if (!wgl_fn_##name) {                                          \
    fprintf(stderr, "Missing GL function: %s\n", #name);         \
    ok = false;                                                  \
  }
  WGL_GL_FUNCS(WGL_LOAD)
#undef WGL_LOAD
  return ok;
}

// ============================================================================
//  GDI+ initialization
// ============================================================================
static inline void win32_gdiplus_init() {
  static std::once_flag once;
  std::call_once(once, []() {
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartup(&token, &input, nullptr);
  });
}

static inline std::mutex &win32_gdi_mutex() {
  static std::mutex m;
  return m;
}

// ============================================================================
//  CoreFoundation / CoreGraphics / CoreText types & constants
// ============================================================================
typedef double CGFloat;
typedef uint16_t UniChar;
typedef uint16_t CGGlyph;

struct CGPoint {
  CGFloat x = 0, y = 0;
};
struct CGSize {
  CGFloat width = 0, height = 0;
};
struct CGRect {
  CGPoint origin;
  CGSize size;
};
struct CGAffineTransform {
  CGFloat a = 1, b = 0, c = 0, d = 1, tx = 0, ty = 0;
};

static inline CGRect CGRectMake(CGFloat x, CGFloat y, CGFloat w, CGFloat h) {
  return CGRect{{x, y}, {w, h}};
}
static inline CGSize CGSizeMake(CGFloat w, CGFloat h) {
  return CGSize{w, h};
}
static const CGAffineTransform CGAffineTransformIdentity = {1, 0, 0, 1, 0, 0};

enum { kCFStringEncodingUTF8 = 0x08000100 };
enum { kCGImageAlphaNone = 0, kCGImageAlphaPremultipliedLast = 1 };
enum { kCGBlendModeNormal = 0, kCGBlendModeClear = 16 };
enum { kCGLineCapButt = 0, kCGLineCapRound = 1, kCGLineCapSquare = 2 };
enum { kCGLineJoinMiter = 0, kCGLineJoinRound = 1, kCGLineJoinBevel = 2 };
enum { kCGTextFill = 0, kCGTextStroke = 1, kCGTextFillStroke = 2 };
enum { kCTFontOrientationHorizontal = 1 };

struct WinCFBase {
  virtual ~WinCFBase() = default;
};
typedef const void *CFTypeRef;

static inline void CFRelease(CFTypeRef obj) {
  if (!obj) return;
  delete (const WinCFBase *)obj;
}

struct WinCFString : WinCFBase {
  std::wstring ws;
  explicit WinCFString(const char *utf8) {
    if (!utf8 || !*utf8) return;
    int n = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, nullptr, 0);
    if (n > 1) {
      ws.resize(n - 1);
      MultiByteToWideChar(CP_UTF8, 0, utf8, -1, &ws[0], n);
    }
  }
};
typedef const WinCFString *CFStringRef;

static inline CFStringRef CFStringCreateWithCString(CFTypeRef, const char *cStr, uint32_t) {
  return new WinCFString(cStr);
}

struct WinCFBoolean : WinCFBase {};
static const WinCFBoolean kWinCFBooleanTrueObj{};
static const CFTypeRef kCFBooleanTrue = &kWinCFBooleanTrueObj;

static const int kCTFontAttributeNameObj = 1;
static const int kCTForegroundColorFromContextAttributeNameObj = 2;
static const void *const kCTFontAttributeName = &kCTFontAttributeNameObj;
static const void *const kCTForegroundColorFromContextAttributeName = &kCTForegroundColorFromContextAttributeNameObj;
static const int kCFTypeDictionaryKeyCallBacks = 0;
static const int kCFTypeDictionaryValueCallBacks = 0;

struct WinCTFont : WinCFBase {
  std::wstring familyName;
  int style = Gdiplus::FontStyleRegular;
  float size = 12.f;
  float ascent = 9.f;
  float capHeight = 9.f;
  std::unique_ptr<Gdiplus::FontFamily> family;
  std::unique_ptr<Gdiplus::Font> font;
};
typedef const WinCTFont *CTFontRef;

struct WinCFDictionary : WinCFBase {
  const WinCTFont *font = nullptr;
};
typedef const WinCFDictionary *CFDictionaryRef;

struct WinCFAttributedString : WinCFBase {
  std::wstring text;
  const WinCTFont *font = nullptr;
};
typedef const WinCFAttributedString *CFAttributedStringRef;

struct WinCTLine : WinCFBase {
  std::wstring text;
  const WinCTFont *font = nullptr;
  float width = 0.f;
};
typedef const WinCTLine *CTLineRef;

struct WinCGColorSpace : WinCFBase {
  bool isGray = false;
  explicit WinCGColorSpace(bool g) : isGray(g) {}
};
typedef const WinCGColorSpace *CGColorSpaceRef;

static inline CGColorSpaceRef CGColorSpaceCreateDeviceRGB() { return new WinCGColorSpace(false); }
static inline CGColorSpaceRef CGColorSpaceCreateDeviceGray() { return new WinCGColorSpace(true); }
static inline void CGColorSpaceRelease(CGColorSpaceRef cs) { CFRelease(cs); }

static inline CFDictionaryRef CFDictionaryCreate(CFTypeRef, const void **keys, const void **values, int numValues, const void *, const void *) {
  auto *d = new WinCFDictionary();
  for (int i = 0; i < numValues; i++) {
    if (keys[i] == kCTFontAttributeName) d->font = (const WinCTFont *)values[i];
  }
  return d;
}

static inline CFAttributedStringRef CFAttributedStringCreate(CFTypeRef, CFStringRef str, CFDictionaryRef attrs) {
  auto *a = new WinCFAttributedString();
  if (str) a->text = str->ws;
  if (attrs) a->font = attrs->font;
  return a;
}

static inline bool win32_font_exists(const wchar_t *name) {
  Gdiplus::FontFamily fam(name);
  return fam.IsAvailable() != FALSE;
}

static inline CTFontRef CTFontCreateWithName(CFStringRef name, CGFloat size, const CGAffineTransform *) {
  win32_gdiplus_init();
  std::lock_guard<std::mutex> lk(win32_gdi_mutex());
  std::wstring n = name ? name->ws : L"";
  const wchar_t *fam = L"Arial";
  int style = Gdiplus::FontStyleBold;

  if (n == L"HelveticaNeue-CondensedBlack" || n == L"HelveticaNeue-CondensedBold" ||
      n == L"Futura-CondensedExtraBold" || n == L"DINCondensed-Bold") {
    fam = win32_font_exists(L"Arial Narrow") ? L"Arial Narrow" : L"Arial";
    style = Gdiplus::FontStyleBold;
  } else if (n == L"Helvetica-Bold") {
    fam = L"Arial";
    style = Gdiplus::FontStyleBold;
  } else if (n == L"Impact") {
    fam = win32_font_exists(L"Impact") ? L"Impact" : L"Arial Black";
    style = Gdiplus::FontStyleRegular;
  } else if (n == L"MarkerFelt-Wide" || n == L"Chalkduster") {
    fam = win32_font_exists(L"Comic Sans MS") ? L"Comic Sans MS" : L"Arial";
    style = Gdiplus::FontStyleBold;
  } else if (n == L"Copperplate-Bold") {
    fam = win32_font_exists(L"Georgia") ? L"Georgia" : L"Times New Roman";
    style = Gdiplus::FontStyleBold;
  } else if (n == L"BrushScriptMT") {
    if (win32_font_exists(L"Brush Script MT"))
      fam = L"Brush Script MT";
    else if (win32_font_exists(L"Segoe Script"))
      fam = L"Segoe Script";
    else
      fam = L"Georgia";
    style = Gdiplus::FontStyleItalic;
  } else if (n == L"Rockwell-Bold") {
    fam = win32_font_exists(L"Rockwell") ? L"Rockwell" : L"Georgia";
    style = Gdiplus::FontStyleBold;
  } else if (n == L"Menlo-Bold") {
    fam = win32_font_exists(L"Consolas") ? L"Consolas" : L"Courier New";
    style = Gdiplus::FontStyleBold;
  }

  auto *ft = new WinCTFont();
  ft->familyName = fam;
  ft->style = style;
  ft->size = (float)size;
  ft->family.reset(new Gdiplus::FontFamily(fam));
  if (!ft->family->IsAvailable()) {
    ft->family.reset(new Gdiplus::FontFamily(L"Arial"));
    ft->familyName = L"Arial";
  }
  ft->font.reset(new Gdiplus::Font(ft->family.get(), ft->size, style, Gdiplus::UnitPixel));
  UINT16 emH = ft->family->GetEmHeight(style);
  UINT16 asc = ft->family->GetCellAscent(style);
  if (emH == 0) emH = 2048;
  ft->ascent = ft->size * ((float)asc / (float)emH);
  ft->capHeight = ft->size * 0.72f;
  return ft;
}

static inline CGFloat CTFontGetCapHeight(CTFontRef ft) {
  return ft ? ft->capHeight : 0.0;
}

// ============================================================================
//  CGContext backed by GDI+ Bitmap (Y-up coordinate system)
// ============================================================================
struct WinCGContext : WinCFBase {
  struct State {
    Gdiplus::GraphicsState gs;
    Gdiplus::Color fillCol;
    Gdiplus::Color strokeCol;
    float lineWidth;
    int lineCap;
    int lineJoin;
    bool blendClear;
    int textMode;
    float textX, textY;
  };

  uint8_t *userData = nullptr;
  int w = 0, h = 0, bpr = 0;
  bool isGray = false;
  std::unique_ptr<Gdiplus::Bitmap> bmp;
  std::unique_ptr<Gdiplus::Graphics> g;
  Gdiplus::Color fillCol{255, 255, 255, 255};
  Gdiplus::Color strokeCol{255, 255, 255, 255};
  float lineWidth = 1.f;
  int lineCap = kCGLineCapButt;
  int lineJoin = kCGLineJoinMiter;
  bool blendClear = false;
  int textMode = kCGTextFill;
  float textX = 0.f, textY = 0.f;
  Gdiplus::GraphicsPath path;
  bool hasCurPt = false;
  float curX = 0.f, curY = 0.f;
  std::vector<State> stack;

  Gdiplus::Color activeFill() const {
    return blendClear ? Gdiplus::Color(0, 0, 0, 0) : fillCol;
  }
  Gdiplus::Color activeStroke() const {
    return blendClear ? Gdiplus::Color(0, 0, 0, 0) : strokeCol;
  }
  void configurePen(Gdiplus::Pen &pen) const {
    pen.SetLineJoin(lineJoin == kCGLineJoinRound ? Gdiplus::LineJoinRound
                    : lineJoin == kCGLineJoinBevel ? Gdiplus::LineJoinBevel
                                                   : Gdiplus::LineJoinMiter);
    Gdiplus::LineCap lc = lineCap == kCGLineCapRound ? Gdiplus::LineCapRound
                          : lineCap == kCGLineCapSquare ? Gdiplus::LineCapSquare
                                                        : Gdiplus::LineCapFlat;
    pen.SetStartCap(lc);
    pen.SetEndCap(lc);
  }
};
typedef WinCGContext *CGContextRef;

static inline CGContextRef CGBitmapContextCreate(void *data, size_t width, size_t height, size_t, size_t bytesPerRow,
                                                 CGColorSpaceRef cs, uint32_t) {
  win32_gdiplus_init();
  auto *ctx = new WinCGContext();
  ctx->userData = (uint8_t *)data;
  ctx->w = (int)width;
  ctx->h = (int)height;
  ctx->bpr = (int)bytesPerRow;
  ctx->isGray = cs ? cs->isGray : false;
  ctx->bmp.reset(new Gdiplus::Bitmap(ctx->w, ctx->h, PixelFormat32bppPARGB));
  ctx->g.reset(Gdiplus::Graphics::FromImage(ctx->bmp.get()));
  ctx->g->Clear(Gdiplus::Color(0, 0, 0, 0));
  ctx->g->SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
  ctx->g->SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
  ctx->g->SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
  // CoreGraphics Y-up coordinate system: origin at bottom-left, +Y upward.
  ctx->g->TranslateTransform(0.f, (float)ctx->h);
  ctx->g->ScaleTransform(1.f, -1.f);
  return ctx;
}

static inline void win32_cg_sync(CGContextRef ctx) {
  if (!ctx || !ctx->userData || !ctx->bmp) return;
  Gdiplus::Rect rect(0, 0, ctx->w, ctx->h);
  Gdiplus::BitmapData bd;
  if (ctx->bmp->LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &bd) == Gdiplus::Ok) {
    const uint8_t *srcBase = (const uint8_t *)bd.Scan0;
    for (int y = 0; y < ctx->h; y++) {
      const uint8_t *src = srcBase + y * bd.Stride;
      uint8_t *dst = ctx->userData + y * ctx->bpr;
      if (ctx->isGray) {
        for (int x = 0; x < ctx->w; x++) {
          // PARGB layout in memory: B, G, R, A.
          dst[x] = src[x * 4 + 2];
        }
      } else {
        for (int x = 0; x < ctx->w; x++) {
          // Swap B <-> R to convert PARGB (BGRA) to premultiplied RGBA.
          dst[x * 4 + 0] = src[x * 4 + 2];
          dst[x * 4 + 1] = src[x * 4 + 1];
          dst[x * 4 + 2] = src[x * 4 + 0];
          dst[x * 4 + 3] = src[x * 4 + 3];
        }
      }
    }
    ctx->bmp->UnlockBits(&bd);
  }
}

static inline void CGContextRelease(CGContextRef ctx) {
  if (!ctx) return;
  win32_cg_sync(ctx);
  delete ctx;
}

static inline void CGContextSaveGState(CGContextRef ctx) {
  if (!ctx) return;
  ctx->stack.push_back({ctx->g->Save(), ctx->fillCol, ctx->strokeCol, ctx->lineWidth, ctx->lineCap,
                        ctx->lineJoin, ctx->blendClear, ctx->textMode, ctx->textX, ctx->textY});
}

static inline void CGContextRestoreGState(CGContextRef ctx) {
  if (!ctx || ctx->stack.empty()) return;
  auto st = ctx->stack.back();
  ctx->stack.pop_back();
  ctx->g->Restore(st.gs);
  ctx->fillCol = st.fillCol;
  ctx->strokeCol = st.strokeCol;
  ctx->lineWidth = st.lineWidth;
  ctx->lineCap = st.lineCap;
  ctx->lineJoin = st.lineJoin;
  ctx->blendClear = st.blendClear;
  ctx->textMode = st.textMode;
  ctx->textX = st.textX;
  ctx->textY = st.textY;
  ctx->g->SetCompositingMode(ctx->blendClear ? Gdiplus::CompositingModeSourceCopy : Gdiplus::CompositingModeSourceOver);
}

static inline void CGContextTranslateCTM(CGContextRef ctx, CGFloat tx, CGFloat ty) {
  if (ctx) ctx->g->TranslateTransform((float)tx, (float)ty);
}
static inline void CGContextScaleCTM(CGContextRef ctx, CGFloat sx, CGFloat sy) {
  if (ctx) ctx->g->ScaleTransform((float)sx, (float)sy);
}
static inline void CGContextRotateCTM(CGContextRef ctx, CGFloat angle) {
  if (ctx) ctx->g->RotateTransform((float)(angle * 57.29577951308232));
}
static inline void CGContextClipToRect(CGContextRef ctx, CGRect r) {
  if (ctx)
    ctx->g->SetClip(Gdiplus::RectF((float)r.origin.x, (float)r.origin.y, (float)r.size.width, (float)r.size.height),
                    Gdiplus::CombineModeIntersect);
}
static inline void CGContextSetBlendMode(CGContextRef ctx, int mode) {
  if (!ctx) return;
  ctx->blendClear = (mode == kCGBlendModeClear);
  ctx->g->SetCompositingMode(ctx->blendClear ? Gdiplus::CompositingModeSourceCopy : Gdiplus::CompositingModeSourceOver);
}

static inline uint8_t win32_u8(CGFloat v) {
  int i = (int)(v * 255.0 + 0.5);
  return (uint8_t)(i < 0 ? 0 : i > 255 ? 255 : i);
}

static inline void CGContextSetRGBFillColor(CGContextRef ctx, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
  if (ctx) ctx->fillCol = Gdiplus::Color(win32_u8(a), win32_u8(r), win32_u8(g), win32_u8(b));
}
static inline void CGContextSetRGBStrokeColor(CGContextRef ctx, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
  if (ctx) ctx->strokeCol = Gdiplus::Color(win32_u8(a), win32_u8(r), win32_u8(g), win32_u8(b));
}
static inline void CGContextSetGrayFillColor(CGContextRef ctx, CGFloat gray, CGFloat a) {
  uint8_t c = win32_u8(gray);
  if (ctx) ctx->fillCol = Gdiplus::Color(win32_u8(a), c, c, c);
}
static inline void CGContextSetLineWidth(CGContextRef ctx, CGFloat width) {
  if (ctx) ctx->lineWidth = (float)width;
}
static inline void CGContextSetLineCap(CGContextRef ctx, int cap) {
  if (ctx) ctx->lineCap = cap;
}
static inline void CGContextSetLineJoin(CGContextRef ctx, int join) {
  if (ctx) ctx->lineJoin = join;
}

static inline void CGContextFillRect(CGContextRef ctx, CGRect r) {
  if (!ctx) return;
  Gdiplus::SolidBrush br(ctx->activeFill());
  ctx->g->FillRectangle(&br, (float)r.origin.x, (float)r.origin.y, (float)r.size.width, (float)r.size.height);
}
static inline void CGContextClearRect(CGContextRef ctx, CGRect r) {
  if (!ctx) return;
  auto old = ctx->g->GetCompositingMode();
  ctx->g->SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
  Gdiplus::SolidBrush br(Gdiplus::Color(0, 0, 0, 0));
  ctx->g->FillRectangle(&br, (float)r.origin.x, (float)r.origin.y, (float)r.size.width, (float)r.size.height);
  ctx->g->SetCompositingMode(old);
}
static inline void CGContextStrokeRect(CGContextRef ctx, CGRect r) {
  if (!ctx) return;
  Gdiplus::Pen pen(ctx->activeStroke(), ctx->lineWidth);
  ctx->configurePen(pen);
  ctx->g->DrawRectangle(&pen, (float)r.origin.x, (float)r.origin.y, (float)r.size.width, (float)r.size.height);
}
static inline void CGContextFillEllipseInRect(CGContextRef ctx, CGRect r) {
  if (!ctx) return;
  Gdiplus::SolidBrush br(ctx->activeFill());
  ctx->g->FillEllipse(&br, (float)r.origin.x, (float)r.origin.y, (float)r.size.width, (float)r.size.height);
}
static inline void CGContextStrokeEllipseInRect(CGContextRef ctx, CGRect r) {
  if (!ctx) return;
  Gdiplus::Pen pen(ctx->activeStroke(), ctx->lineWidth);
  ctx->configurePen(pen);
  ctx->g->DrawEllipse(&pen, (float)r.origin.x, (float)r.origin.y, (float)r.size.width, (float)r.size.height);
}

static inline void CGContextMoveToPoint(CGContextRef ctx, CGFloat x, CGFloat y) {
  if (!ctx) return;
  ctx->path.StartFigure();
  ctx->curX = (float)x;
  ctx->curY = (float)y;
  ctx->hasCurPt = true;
}
static inline void CGContextAddLineToPoint(CGContextRef ctx, CGFloat x, CGFloat y) {
  if (!ctx) return;
  if (ctx->hasCurPt) {
    ctx->path.AddLine(ctx->curX, ctx->curY, (float)x, (float)y);
  }
  ctx->curX = (float)x;
  ctx->curY = (float)y;
  ctx->hasCurPt = true;
}
static inline void CGContextAddQuadCurveToPoint(CGContextRef ctx, CGFloat cpx, CGFloat cpy, CGFloat x, CGFloat y) {
  if (!ctx || !ctx->hasCurPt) return;
  float x0 = ctx->curX, y0 = ctx->curY;
  float x2 = (float)x, y2 = (float)y;
  float cx1 = x0 + (2.f / 3.f) * ((float)cpx - x0);
  float cy1 = y0 + (2.f / 3.f) * ((float)cpy - y0);
  float cx2 = x2 + (2.f / 3.f) * ((float)cpx - x2);
  float cy2 = y2 + (2.f / 3.f) * ((float)cpy - y2);
  ctx->path.AddBezier(x0, y0, cx1, cy1, cx2, cy2, x2, y2);
  ctx->curX = x2;
  ctx->curY = y2;
}
static inline void CGContextClosePath(CGContextRef ctx) {
  if (ctx) ctx->path.CloseFigure();
}
static inline void CGContextFillPath(CGContextRef ctx) {
  if (!ctx) return;
  Gdiplus::SolidBrush br(ctx->activeFill());
  ctx->path.SetFillMode(Gdiplus::FillModeWinding);
  ctx->g->FillPath(&br, &ctx->path);
  ctx->path.Reset();
  ctx->hasCurPt = false;
}
static inline void CGContextStrokePath(CGContextRef ctx) {
  if (!ctx) return;
  Gdiplus::Pen pen(ctx->activeStroke(), ctx->lineWidth);
  ctx->configurePen(pen);
  ctx->g->DrawPath(&pen, &ctx->path);
  ctx->path.Reset();
  ctx->hasCurPt = false;
}

static inline void CGContextSetTextMatrix(CGContextRef, CGAffineTransform) {}
static inline void CGContextSetTextDrawingMode(CGContextRef ctx, int mode) {
  if (ctx) ctx->textMode = mode;
}
static inline void CGContextSetTextPosition(CGContextRef ctx, CGFloat x, CGFloat y) {
  if (ctx) {
    ctx->textX = (float)x;
    ctx->textY = (float)y;
  }
}

// ============================================================================
//  CoreText line & glyph rendering backed by GDI+
// ============================================================================
static inline CTLineRef CTLineCreateWithAttributedString(CFAttributedStringRef attr) {
  win32_gdiplus_init();
  std::lock_guard<std::mutex> lk(win32_gdi_mutex());
  auto *ln = new WinCTLine();
  if (!attr || !attr->font) return ln;
  ln->text = attr->text;
  ln->font = attr->font;
  if (!ln->text.empty()) {
    Gdiplus::Bitmap tmp(1, 1, PixelFormat32bppPARGB);
    Gdiplus::Graphics g(&tmp);
    const Gdiplus::StringFormat *fmt = Gdiplus::StringFormat::GenericTypographic();
    Gdiplus::RectF bound;
    g.MeasureString(ln->text.c_str(), (INT)ln->text.size(), ln->font->font.get(), Gdiplus::PointF(0, 0), fmt, &bound);
    ln->width = bound.Width;
  }
  return ln;
}

static inline double CTLineGetTypographicBounds(CTLineRef ln, CGFloat *ascent, CGFloat *descent, CGFloat *leading) {
  if (ascent) *ascent = ln && ln->font ? ln->font->ascent : 0.0;
  if (descent) *descent = ln && ln->font ? ln->font->size * 0.25 : 0.0;
  if (leading) *leading = 0.0;
  return ln ? ln->width : 0.0;
}

static inline void CTLineDraw(CTLineRef ln, CGContextRef ctx) {
  if (!ln || !ln->font || !ctx || ln->text.empty()) return;
  std::lock_guard<std::mutex> lk(win32_gdi_mutex());
  Gdiplus::GraphicsPath gp;
  const Gdiplus::StringFormat *fmt = Gdiplus::StringFormat::GenericTypographic();
  gp.AddString(ln->text.c_str(), (INT)ln->text.size(), ln->font->family.get(), ln->font->style,
               ln->font->size, Gdiplus::PointF(0.f, -ln->font->ascent), fmt);

  auto st = ctx->g->Save();
  ctx->g->TranslateTransform(ctx->textX, ctx->textY);
  ctx->g->ScaleTransform(1.f, -1.f);
  if (ctx->textMode == kCGTextStroke || ctx->textMode == kCGTextFillStroke) {
    Gdiplus::Pen pen(ctx->activeStroke(), ctx->lineWidth);
    ctx->configurePen(pen);
    ctx->g->DrawPath(&pen, &gp);
  }
  if (ctx->textMode == kCGTextFill || ctx->textMode == kCGTextFillStroke) {
    Gdiplus::SolidBrush br(ctx->activeFill());
    ctx->g->FillPath(&br, &gp);
  }
  ctx->g->Restore(st);
}

static inline bool CTFontGetGlyphsForCharacters(CTFontRef, const UniChar *chars, CGGlyph *glyphs, size_t count) {
  for (size_t i = 0; i < count; i++) glyphs[i] = (CGGlyph)chars[i];
  return true;
}

static inline CGRect CTFontGetBoundingRectsForGlyphs(CTFontRef ft, int, const CGGlyph *glyphs, CGRect *rects, size_t count) {
  win32_gdiplus_init();
  std::lock_guard<std::mutex> lk(win32_gdi_mutex());
  CGRect total = CGRectMake(0, 0, 0, 0);
  if (!ft) return total;
  for (size_t i = 0; i < count; i++) {
    wchar_t wc = (wchar_t)glyphs[i];
    Gdiplus::GraphicsPath gp;
    const Gdiplus::StringFormat *fmt = Gdiplus::StringFormat::GenericTypographic();
    gp.AddString(&wc, 1, ft->family.get(), ft->style, ft->size, Gdiplus::PointF(0.f, -ft->ascent), fmt);
    Gdiplus::RectF b;
    gp.GetBounds(&b);
    CGRect r;
    if (b.Width <= 0.f || b.Height <= 0.f) {
      r = CGRectMake(0, 0, ft->size * 0.2f, ft->size * 0.2f);
    } else {
      // Convert from Y-down baseline-relative to Y-up baseline-relative.
      r = CGRectMake(b.X, -(b.Y + b.Height), b.Width, b.Height);
    }
    if (rects) rects[i] = r;
    if (i == 0) total = r;
  }
  return total;
}

static inline double CTFontGetAdvancesForGlyphs(CTFontRef ft, int, const CGGlyph *glyphs, CGSize *advances, size_t count) {
  win32_gdiplus_init();
  std::lock_guard<std::mutex> lk(win32_gdi_mutex());
  double total = 0.0;
  if (!ft) return 0.0;
  Gdiplus::Bitmap tmp(1, 1, PixelFormat32bppPARGB);
  Gdiplus::Graphics g(&tmp);
  const Gdiplus::StringFormat *fmt = Gdiplus::StringFormat::GenericTypographic();
  std::unique_ptr<Gdiplus::StringFormat> spaceFmt(fmt->Clone());
  spaceFmt->SetFormatFlags(spaceFmt->GetFormatFlags() | Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
  for (size_t i = 0; i < count; i++) {
    wchar_t wc = (wchar_t)glyphs[i];
    Gdiplus::RectF bound;
    g.MeasureString(&wc, 1, ft->font.get(), Gdiplus::PointF(0, 0), spaceFmt.get(), &bound);
    double w = bound.Width;
    if (wc == L' ' && w < ft->size * 0.15) w = ft->size * 0.28;
    if (advances) advances[i] = CGSizeMake(w, 0.0);
    total += w;
  }
  return total;
}

static inline void CTFontDrawGlyphs(CTFontRef ft, const CGGlyph *glyphs, const CGPoint *positions, size_t count, CGContextRef ctx) {
  if (!ft || !ctx) return;
  std::lock_guard<std::mutex> lk(win32_gdi_mutex());
  const Gdiplus::StringFormat *fmt = Gdiplus::StringFormat::GenericTypographic();
  Gdiplus::SolidBrush br(ctx->activeFill());
  for (size_t i = 0; i < count; i++) {
    wchar_t wc = (wchar_t)glyphs[i];
    if (wc == L' ') continue;
    Gdiplus::GraphicsPath gp;
    gp.AddString(&wc, 1, ft->family.get(), ft->style, ft->size, Gdiplus::PointF(0.f, -ft->ascent), fmt);
    auto st = ctx->g->Save();
    ctx->g->TranslateTransform((float)positions[i].x, (float)positions[i].y);
    ctx->g->ScaleTransform(1.f, -1.f);
    ctx->g->FillPath(&br, &gp);
    ctx->g->Restore(st);
  }
}
