#include "stock_icons.h"

namespace {
struct StartupInput {
    unsigned version;
    void* debugCallback;
    int suppressBackgroundThread;
    int suppressExternalCodecs;
};

struct Rect { int x, y, width, height; };
struct BitmapData {
    unsigned width, height;
    int stride, pixelFormat;
    const void* pixels;
    size_t reserved;
};
}

extern "C" {
__declspec(dllimport) int GdiplusStartup(size_t*, const StartupInput*, void*);
__declspec(dllimport) void GdiplusShutdown(size_t);
__declspec(dllimport) int GdipCreateBitmapFromFile(const wchar_t*, void**);
__declspec(dllimport) int GdipGetImageWidth(void*, unsigned*);
__declspec(dllimport) int GdipGetImageHeight(void*, unsigned*);
__declspec(dllimport) int GdipBitmapLockBits(void*, const Rect*, unsigned, int, BitmapData*);
__declspec(dllimport) int GdipBitmapUnlockBits(void*, BitmapData*);
__declspec(dllimport) int GdipDisposeImage(void*);
}

namespace {
constexpr int kSize = 96;
constexpr int kPixelFormat32bppArgb = 0x26200a;
constexpr unsigned kRead = 1;
using Tile = unsigned[kSize][kSize];

// Legacy uncompressed BGRA DDS layout accepted by the native texture loader.
struct DdsHeader {
    unsigned magic, size, flags, height, width, pitch, depth, mipLevels;
    unsigned reserved[11];
    struct {
        unsigned size, flags, fourCC, bits, red, green, blue, alpha;
    } pixelFormat;
    unsigned caps, caps2, caps3, caps4, reserved2;
};
static_assert(sizeof(DdsHeader) == 128);

constexpr DdsHeader header{
    0x20534444, 124, 0x100f, kSize, kSize, 4 * kSize, 0, 0, {},
    {32, 0x41, 0, 32, 0x00ff0000, 0x0000ff00, 0x000000ff, 0xff000000},
    0x1000, 0, 0, 0, 0,
};

struct Icon { DdsHeader header; Tile pixels; };
Icon specific{header, {}}, random{header, {}};

bool readTile(const wchar_t* path, Tile& tile)
{
    void* bitmap = nullptr;
    if (GdipCreateBitmapFromFile(path, &bitmap) || !bitmap) return false;
    unsigned width = 0, height = 0;
    const Rect bounds{0, 0, kSize, kSize};
    BitmapData data{};
    const bool locked = !GdipGetImageWidth(bitmap, &width) && !GdipGetImageHeight(bitmap, &height) &&
        width == kSize && height == kSize &&
        !GdipBitmapLockBits(bitmap, &bounds, kRead, kPixelFormat32bppArgb, &data);
    if (locked) {
        const auto* scan = static_cast<const char*>(data.pixels);
        for (int y = 0; y < kSize; ++y) {
            const auto* row = reinterpret_cast<const unsigned*>(scan + y * data.stride);
            for (int x = 0; x < kSize; ++x) tile[y][x] = row[x];
        }
        GdipBitmapUnlockBits(bitmap, &data);
    }
    GdipDisposeImage(bitmap);
    return locked;
}

unsigned overPaper(unsigned ink, unsigned paper)
{
    const unsigned alpha = ink >> 24;
    unsigned pixel = 0xff000000;
    for (unsigned shift = 0; shift < 24; shift += 8) {
        const unsigned foreground = (ink >> shift) & 255;
        const unsigned background = (paper >> shift) & 255;
        pixel |= ((foreground * alpha + background * (255 - alpha) + 127) / 255) << shift;
    }
    return pixel;
}

bool turnChevrons(const Tile& mask, const Tile& paper)
{
    // The transparent stock populate_move sprite holds the original chevrons
    // separately from the parchment. Work only inside its lower glyph bounds.
    constexpr int left = 18, right = 83, top = 56, bottom = 82;
    for (int y = top; y < bottom; ++y) {
        for (int x = left; x < right; ++x) {
            const unsigned original = mask[y][x];
            const unsigned turned = mask[top + bottom - 1 - y][left + right - 1 - x];
            if (!((original | turned) >> 24)) continue;
            if ((paper[y][x] >> 24) != 255) return false;
            const unsigned replacement = overPaper(turned, paper[y][x]);
            // The educated icon shares the same lower layer. Preserve pixels
            // where the cap or diploma covers it in that variant.
            if (random.pixels[y][x] == specific.pixels[y][x]) random.pixels[y][x] = replacement;
            specific.pixels[y][x] = replacement;
        }
    }
    return true;
}
}

bool useStockMoveInIcons(const WrsrGuiToolbarIconApi& icons, const char* specificId, const char* randomId)
{
    static Tile mask, paper;
    const StartupInput input{1, nullptr, 0, 1};
    size_t token = 0;
    if (GdiplusStartup(&token, &input, nullptr)) return false;
    const bool read =
        readTile(L"media_soviet/editor/tool_worker_relocate.png", specific.pixels) &&
        readTile(L"media_soviet/editor/tool_worker_relocate_educated.png", random.pixels) &&
        readTile(L"media_soviet/editor/populate_move.png", mask) &&
        readTile(L"media_soviet/editor/blanksquare.png", paper);
    GdiplusShutdown(token);
    return read && turnChevrons(mask, paper) &&
        icons.setIcon(specificId, &specific, sizeof(specific)) &&
        icons.setIcon(randomId, &random, sizeof(random));
}
