// See camopaint.h. The patterns are made up here from noise, after the real ones: British woodland DPM (brush strokes of green, brown and black
// on sand), the plain sand smock and olive green of the SAS, black assault kit, the American six-colour desert ("chocolate chip"),
// M81 woodland and the green night desert grid.
// Scale: the chest is 256 pixels round, about 2.3 to a centimetre.
#include "features/camopaint.h"

#include <algorithm>
#include <cmath>

#include "features/camomasks.h"

namespace camopaint {
namespace {
struct Rgb { float r, g, b; };
Rgb Mix(const Rgb& a, const Rgb& b, float t) { return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t}; }
float Clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }
float Step(float a, float b, float v) { const float t = Clamp((v - a) / (b - a), 0, 1); return t * t * (3 - 2 * t); }

uint32_t Hash(int x, int y, uint32_t seed) {
    uint32_t h = seed * 0x9E3779B1u ^ static_cast<uint32_t>(x) * 0x85EBCA77u ^ static_cast<uint32_t>(y) * 0xC2B2AE3Du;
    h = (h ^ h >> 15) * 0x2C1B3C6Du;
    h = (h ^ h >> 12) * 0x297A2D39u;
    return h ^ h >> 15;
}
float Unit(int x, int y, uint32_t seed) { return static_cast<float>(Hash(x, y, seed) & 0xFFFFFF) / 16777215.0f; }
float Noise(float x, float y, uint32_t seed) {   // -1..1, gradient noise (no squares, unlike plain value noise)
    const int ix = static_cast<int>(std::floor(x)), iy = static_cast<int>(std::floor(y));
    const float fx = x - ix, fy = y - iy;
    const auto g = [&](int dx, int dy) {
        const float a = Unit(ix + dx, iy + dy, seed) * 6.2831853f;
        return std::cos(a) * (fx - dx) + std::sin(a) * (fy - dy);
    };
    const float u = fx * fx * fx * (fx * (fx * 6 - 15) + 10), v = fy * fy * fy * (fy * (fy * 6 - 15) + 10);
    const float a = g(0, 0) + (g(1, 0) - g(0, 0)) * u, b = g(0, 1) + (g(1, 1) - g(0, 1)) * u;
    return (a + (b - a) * v) * 1.5f;
}
float Fbm(float x, float y, uint32_t seed) { return Noise(x, y, seed) + 0.5f * Noise(x * 2.03f, y * 2.03f, seed + 1) + 0.22f * Noise(x * 4.1f, y * 4.1f, seed + 2); }

// Blobs with a wandering edge: longer than high by `stretch`, tilted a little.
float Blob(float x, float y, float size, float stretch, float tilt, uint32_t seed) {
    const float wx = x + 7 * Noise(x / 19, y / 19, seed + 11), wy = y + 7 * Noise(x / 19, y / 19, seed + 12);
    return Fbm((wx + wy * tilt) / (size * stretch), wy / size, seed);
}
// Brush strokes, as in DPM: a blob whose ends run out in thin lines.
float Brush(float x, float y, float size, float tilt, uint32_t seed) {
    const float streak = Noise((x + y * tilt) / 30, (y - x * tilt) / 3.2f, seed + 21);
    return Blob(x, y, size, 1.5f, tilt, seed) + 0.34f * streak;
}
float Chip(float x, float y, float cell, uint32_t seed, float& light) {   // the chips: black pebbles, a pale edge below them
    float dark = 0;
    light = 0;
    const int cx = static_cast<int>(std::floor(x / cell)), cy = static_cast<int>(std::floor(y / cell));
    for (int j = -1; j <= 1; ++j)
        for (int i = -1; i <= 1; ++i) {
            const int a = cx + i, b = cy + j;
            if (Noise(a * 0.37f, b * 0.37f, seed + 5) < 0.02f || Unit(a, b, seed) < 0.35f) continue;   // in clusters
            const float px = (a + 0.2f + 0.6f * Unit(a, b, seed + 1)) * cell, py = (b + 0.2f + 0.6f * Unit(a, b, seed + 2)) * cell;
            const float r = cell * (0.17f + 0.15f * Unit(a, b, seed + 3)), an = Unit(a, b, seed + 4) * 3.1416f;
            const auto d = [&](float ox, float oy) {
                const float dx = x - px - ox, dy = y - py - oy, u = dx * std::cos(an) + dy * std::sin(an), v = dy * std::cos(an) - dx * std::sin(an);
                return std::sqrt(u * u + v * v * 2.4f) + 0.7f * Noise(x / 3, y / 3, seed + 9);
            };
            dark = std::max(dark, 1 - Step(r - 0.7f, r + 0.7f, d(0, 0)));
            light = std::max(light, 1 - Step(r, r + 1.3f, d(1.1f, 1.5f)));
        }
    return dark;
}

Rgb Cloth(Pattern p, float x, float y) {
    const auto over = [](Rgb& c, const Rgb& with, float v, float at) { c = Mix(c, with, Step(at - 0.045f, at + 0.045f, v)); };
    Rgb c{};
    switch (p) {
        case kWoodlandDpm:
            c = {150, 136, 96};
            over(c, {76, 86, 48}, Brush(x, y, 34, 0.5f, 101), -0.05f);
            over(c, {92, 62, 38}, Brush(x, y, 30, -0.6f, 202), 0.20f);
            over(c, {31, 31, 27}, Brush(x, y, 23, 0.8f, 303), 0.40f);
            break;
        case kWoodlandM81:
            c = {146, 131, 98};
            over(c, {77, 86, 55}, Blob(x, y, 40, 1.35f, 0.4f, 404), -0.02f);
            over(c, {86, 64, 46}, Blob(x, y, 36, 1.4f, -0.5f, 505), 0.15f);
            over(c, {33, 32, 30}, Blob(x, y, 22, 1.9f, 0.7f, 606), 0.40f);
            break;
        case kChocolateChip: {
            c = {203, 178, 139};
            over(c, {166, 152, 112}, Blob(x, y, 42, 1.7f, 0.2f, 707), 0.10f);
            over(c, {146, 106, 74}, Blob(x, y, 36, 1.9f, -0.2f, 808), 0.22f);
            over(c, {108, 74, 52}, Blob(x + 3, y + 2, 36, 1.9f, -0.2f, 808), 0.42f);
            float light = 0;
            const float dark = Chip(x, y, 14, 909, light);
            c = Mix(c, {226, 214, 188}, light * 0.9f);
            c = Mix(c, {44, 36, 32}, dark);
            break;
        }
        case kNightDesert: {
            c = {106, 110, 74};
            over(c, {76, 84, 54}, Blob(x, y, 30, 1.3f, 0, 111), 0.0f);
            const float gx = std::fabs(x / 7 - std::floor(x / 7) - 0.5f) * 7, gy = std::fabs(y / 7 - std::floor(y / 7) - 0.5f) * 7;
            c = Mix(c, {52, 62, 42}, 0.8f * std::max(1 - Step(0.4f, 1.3f, gx), 1 - Step(0.4f, 1.3f, gy)));
            over(c, {42, 50, 34}, Blob(x, y, 12, 1.2f, 0, 222), 0.55f);
            break;
        }
        case kSand: c = Mix({190, 168, 128}, {176, 152, 112}, Step(-0.6f, 0.6f, Fbm(x / 40, y / 40, 333))); break;
        case kOlive: c = Mix({94, 94, 64}, {82, 82, 54}, Step(-0.6f, 0.6f, Fbm(x / 40, y / 40, 444))); break;
        default: c = Mix({44, 44, 46}, {36, 36, 39}, Step(-0.6f, 0.6f, Fbm(x / 40, y / 40, 555))); break;
    }
    const float weave = 1 + 0.035f * (Unit(static_cast<int>(x), static_cast<int>(y), 777) - 0.5f) * 2;   // a little of the old grain
    return {c.r * weave, c.g * weave, c.b * weave};
}

void Blur(std::vector<float>& a, const std::vector<uint8_t>& in, float sigma) {   // only over the same part
    const int r = std::max(1, static_cast<int>(sigma * 2.5f));
    std::vector<float> k(r + 1), t(a.size());
    for (int i = 0; i <= r; ++i) k[i] = std::exp(-i * i / (2 * sigma * sigma));
    for (int pass = 0; pass < 2; ++pass) {
        for (int y = 0; y < kSize; ++y)
            for (int x = 0; x < kSize; ++x) {
                const int at = y * kSize + x;
                if (!in[at]) { t[at] = a[at]; continue; }
                float s = 0, w = 0;
                for (int i = -r; i <= r; ++i) {
                    const int u = pass ? x : x + i, v = pass ? y + i : y;
                    if (u < 0 || v < 0 || u >= kSize || v >= kSize || !in[v * kSize + u]) continue;
                    const float q = k[i < 0 ? -i : i];
                    s += q * a[v * kSize + u], w += q;
                }
                t[at] = s / w;
            }
        a.swap(t);
    }
}

void Median(std::vector<float>& a, const std::vector<uint8_t>& in) {   // of 5 x 5 points of the same part
    std::vector<float> t(a);
    float v[25];
    for (int y = 0; y < kSize; ++y)
        for (int x = 0; x < kSize; ++x) {
            if (!in[y * kSize + x]) continue;
            int n = 0;
            for (int j = std::max(0, y - 2); j <= std::min(kSize - 1, y + 2); ++j)
                for (int i = std::max(0, x - 2); i <= std::min(kSize - 1, x + 2); ++i)
                    if (in[j * kSize + i]) v[n++] = a[j * kSize + i];
            std::nth_element(v, v + n / 2, v + n);
            t[y * kSize + x] = v[n / 2];
        }
    a.swap(t);
}
}  // namespace

void Paint(std::vector<uint8_t>& rgb, const std::vector<uint8_t>& folds, int layout, Pattern pattern) {
    if (rgb.size() != kSize * kSize * 3 || layout < 0 || layout > 5) return;
    std::vector<uint8_t> part(kSize * kSize), cloth(kSize * kSize);
    size_t at = 0;   // (runs: part, length)
    for (const uint8_t* p = kMasks[layout]; at < part.size() && p[1]; p += 2)
        for (int n = p[1]; n-- && at < part.size();) part[at++] = p[0];

    // The light on the cloth: its brightness without the old pattern. The old pattern's colours are told apart by how strong the colour is,
    // which a fold hardly changes; what brightness is left over then is folds, seams and wear.
    std::vector<float> lum(part.size()), mark(part.size()), shade(part.size());
    std::vector<float> all;
    for (size_t i = 0; i < part.size(); ++i) {
        const float r = rgb[i * 3], g = rgb[i * 3 + 1], b = rgb[i * 3 + 2], hi = std::max({r, g, b}), lo = std::min({r, g, b});
        lum[i] = 0.3f * r + 0.59f * g + 0.11f * b;
        mark[i] = hi > 0 ? (hi - lo) / hi : 0;
        cloth[i] = part[i] == kCloth;
    }
    Median(lum, cloth);   // the old chips and single points
    Median(mark, cloth);
    Blur(lum, cloth, 0.9f);
    Blur(mark, cloth, 0.9f);
    for (size_t i = 0; i < part.size(); i += 3) if (cloth[i]) all.push_back(mark[i]);
    if (all.empty()) return;
    std::sort(all.begin(), all.end());
    const float low = all[all.size() / 6], high = std::max(low + 0.05f, all[all.size() * 5 / 6]);
    // Brightness for each strength of colour, measured on this very picture.
    constexpr int kBins = 24;
    double sum[kBins] = {}, count[kBins] = {};
    const auto bin = [&](float m) { return Clamp((m - low) / (high - low), -0.3f, 1.3f) / 1.6f * (kBins - 1) + 0.3f / 1.6f * (kBins - 1); };
    for (size_t i = 0; i < part.size(); ++i)
        if (cloth[i]) { const int b = static_cast<int>(bin(mark[i]) + 0.5f); sum[b] += lum[i], count[b] += 1; }
    float mean[kBins];
    double was = 0;
    for (int b = 0; b < kBins; ++b) {
        double s = 0, n = 0;
        for (int k = std::max(0, b - 1); k <= std::min(kBins - 1, b + 1); ++k) s += sum[k], n += count[k];
        mean[b] = static_cast<float>(was = n > 0 ? s / n : was);
    }
    for (int b = kBins - 1; b >= 0; --b) if (mean[b] <= 0) mean[b] = b + 1 < kBins && mean[b + 1] > 0 ? mean[b + 1] : 128;
    for (size_t i = 0; i < part.size(); ++i) {
        if (!cloth[i]) continue;
        const float b = bin(mark[i]);
        const int k = std::min(kBins - 2, static_cast<int>(b));
        shade[i] = lum[i] / (mean[k] + (mean[k + 1] - mean[k]) * (b - k));
    }
    Blur(shade, cloth, 0.8f);
    if (folds.size() == kSize / 2 * (kSize / 2) * 2) {   // the soldier's own relief gives the folds, pockets and collar back, light from above left
        std::vector<float> relief(part.size());
        const auto at2 = [&](int x, int y, int k) { return folds[(static_cast<size_t>(std::clamp(y, 0, kSize / 2 - 1)) * (kSize / 2) + std::clamp(x, 0, kSize / 2 - 1)) * 2 + k] / 127.5f - 1; };
        for (int y = 0; y < kSize; ++y)
            for (int x = 0; x < kSize; ++x) relief[static_cast<size_t>(y) * kSize + x] = -0.45f * at2(x / 2, y / 2, 0) - 0.75f * at2(x / 2, y / 2, 1);
        Blur(relief, cloth, 1.0f);
        for (size_t i = 0; i < part.size(); ++i) if (cloth[i]) shade[i] *= Clamp(1 + 0.75f * relief[i], 0.55f, 1.5f);
    }

    const bool dark = pattern == kBlack;
    for (int y = 0; y < kSize; ++y)
        for (int x = 0; x < kSize; ++x) {
            const size_t i = static_cast<size_t>(y) * kSize + x;
            uint8_t* o = &rgb[i * 3];
            Rgb c{static_cast<float>(o[0]), static_cast<float>(o[1]), static_cast<float>(o[2])};
            const float l = 0.3f * c.r + 0.59f * c.g + 0.11f * c.b;
            if (part[i] == kCloth) {
                // Trousers and sleeves get another piece of the cloth than the chest.
                const float px = x + (x < 256 ? 900.0f : y > 143 ? 400.0f : 0.0f), py = y + (x < 256 ? 300.0f : 0.0f);
                c = Cloth(pattern, px, py);
                const float s = Clamp(shade[i], 0.35f, 1.45f), k = dark ? 0.35f + 0.75f * s : s;   // (black shows folds by what shines)
                c = {c.r * k, c.g * k, c.b * k};
                if (dark && s > 1.05f) { const float add = (s - 1.05f) * 45; c = {c.r + add, c.g + add, c.b + add}; }
            } else if (part[i] == kGear) {
                if (dark) { const float v = 14 + l * 0.30f; c = {v, v, v + 1}; }
                else if (layout == 0 || layout == 5 || l > 60) {   // webbing goes with the camouflage a little: greener on the green ones
                    const bool green = pattern == kWoodlandDpm || pattern == kWoodlandM81 || pattern == kOlive || pattern == kNightDesert;
                    if (green) c = Mix(c, {l * 0.74f, l * 0.79f, l * 0.52f}, 0.75f);
                }
            } else if (part[i] == kShirt) {
                if (dark) c = {l * 0.35f, l * 0.35f, l * 0.36f};
            } else if (part[i] == kBoots) {
                if (pattern != kSand && pattern != kChocolateChip) { const float v = 8 + l * 0.42f; c = Mix({v * 1.05f, v, v * 0.95f}, c, l < 60 ? 0.5f : 0.0f); }   // tan boots belong to the desert
            }
            o[0] = static_cast<uint8_t>(Clamp(c.r + 0.5f, 0, 255)), o[1] = static_cast<uint8_t>(Clamp(c.g + 0.5f, 0, 255)), o[2] = static_cast<uint8_t>(Clamp(c.b + 0.5f, 0, 255));
        }
}
}  // namespace camopaint
