// Terra-media HD: ampliacao 2x de pixel art no estilo xBR nivel 2 (algoritmo de Hyllian, implementacao propria).
// Usa apenas as cores dos pixels vizinhos do proprio sprite: nao inventa desenho.
#pragma once
#include <cmath>
#include <cstdint>
#include <vector>

namespace terramedia_hd {

struct Yuva { float y, u, v, a; };

inline Yuva toYuva(const uint8_t* p)
{
    const float r = p[0], g = p[1], b = p[2];
    return { 0.299f * r + 0.587f * g + 0.114f * b, -0.169f * r - 0.331f * g + 0.5f * b, 0.5f * r - 0.419f * g - 0.081f * b, static_cast<float>(p[3]) };
}

inline float dist(const Yuva& a, const Yuva& b)
{
    return 48.f * std::fabs(a.y - b.y) + 7.f * std::fabs(a.u - b.u) + 6.f * std::fabs(a.v - b.v) + 40.f * std::fabs(a.a - b.a);
}

// src: w*h*4 RGBA. dst: (2w)*(2h)*4 RGBA. wrap=true para sprites opacos (chao), que se repetem lado a lado.
inline void xbr2x(const uint8_t* src, int w, int h, uint8_t* dst, bool wrap)
{
    const int W2 = w * 2;
    std::vector<Yuva> yuv(static_cast<size_t>(w) * h);
    for (int i = 0; i < w * h; ++i) yuv[i] = toYuva(src + i * 4);

    std::vector<float> out(static_cast<size_t>(W2) * h * 2 * 4);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            for (int sy = 0; sy < 2; ++sy)
                for (int sx = 0; sx < 2; ++sx)
                    for (int c = 0; c < 4; ++c)
                        out[((static_cast<size_t>(y * 2 + sy) * W2) + x * 2 + sx) * 4 + c] = src[(y * w + x) * 4 + c];

    auto idx = [&](int x, int y) -> int {
        if (wrap) {
            x = ((x % w) + w) % w;
            y = ((y % h) + h) % h;
        } else {
            x = x < 0 ? 0 : (x >= w ? w - 1 : x);
            y = y < 0 ? 0 : (y >= h ? h - 1 : y);
        }
        return y * w + x;
    };

    // as 4 rotacoes: f aponta para o vizinho "F" (horizontal do canto), h para o "H" (vertical do canto)
    static const int fx[4] = { 1, 0, -1, 0 }, fy[4] = { 0, 1, 0, -1 };
    static const int hx[4] = { 0, -1, 0, 1 }, hy[4] = { 1, 0, -1, 0 };

    for (int k = 0; k < 4; ++k) {
        const int ax = fx[k], ay = fy[k], bx = hx[k], by = hy[k];
        auto N = [&](int x, int y, int mf, int mh) -> int { return idx(x + ax * mf + bx * mh, y + ay * mf + by * mh); };
        auto sub = [&](int x, int y, int cf, int ch) -> float* {
            // subpixel do bloco 2x no canto (cf*f + ch*h)
            const int vx = cf * ax + ch * bx, vy = cf * ay + ch * by;
            const int sx = vx > 0 ? 1 : 0, sy = vy > 0 ? 1 : 0;
            return &out[((static_cast<size_t>(y * 2 + sy) * W2) + x * 2 + sx) * 4];
        };
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                const Yuva& E = yuv[N(x, y, 0, 0)];
                const Yuva& F = yuv[N(x, y, 1, 0)];
                const Yuva& H = yuv[N(x, y, 0, 1)];
                const Yuva& I = yuv[N(x, y, 1, 1)];
                const Yuva& B = yuv[N(x, y, 0, -1)];
                const Yuva& C = yuv[N(x, y, 1, -1)];
                const Yuva& D = yuv[N(x, y, -1, 0)];
                const Yuva& G = yuv[N(x, y, -1, 1)];
                const Yuva& F4 = yuv[N(x, y, 2, 0)];
                const Yuva& I4 = yuv[N(x, y, 2, 1)];
                const Yuva& H5 = yuv[N(x, y, 0, 2)];
                const Yuva& I5 = yuv[N(x, y, 1, 2)];

                const float dEF = dist(E, F), dEH = dist(E, H);
                if (dEF <= 0.f || dEH <= 0.f) continue;
                const float w1 = dist(E, C) + dist(E, G) + dist(I, F4) + dist(I, H5) + 4.f * dist(H, F);
                const float w2 = dist(H, D) + dist(H, I5) + dist(F, I4) + dist(F, B) + 4.f * dist(E, I);
                if (!(w1 < w2)) continue;

                const uint8_t* px = src + (dEF <= dEH ? N(x, y, 1, 0) : N(x, y, 0, 1)) * 4;
                const float dFG = dist(F, G), dHC = dist(H, C);
                const bool left = (2.f * dFG <= dHC) && dist(E, G) > 0.f && dist(D, G) > 0.f;
                const bool up = (2.f * dHC <= dFG) && dist(E, C) > 0.f && dist(B, C) > 0.f;

                auto mix = [&](float* d, float amt) {
                    for (int c = 0; c < 4; ++c) d[c] = d[c] * (1.f - amt) + px[c] * amt;
                };
                float* e3 = sub(x, y, 1, 1);
                if (left || up) mix(e3, 0.75f); else mix(e3, 0.5f);
                if (left) mix(sub(x, y, -1, 1), 0.25f);
                if (up) mix(sub(x, y, 1, -1), 0.25f);
            }
        }
    }

    for (size_t i = 0; i < out.size(); ++i) {
        float v = out[i] + 0.5f;
        dst[i] = static_cast<uint8_t>(v < 0.f ? 0.f : (v > 255.f ? 255.f : v));
    }
}

} // namespace terramedia_hd
