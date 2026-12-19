// Lõi tìm kiếm: cho phép các mảnh chồng nhau tạm thời rồi gỡ dần (theo Gardeyn & cs. 2025, "sparrow"), viết lại từ bài báo.
// Mở rộng riêng cho đề này: miền tuần hoàn theo chiều dài (Nielsen 2007), đối xứng p2 (bản sao xoay 180 độ), xoay tự do.
#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "geometry.hpp"

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed) : s(seed * 0x9E3779B97F4A7C15ull + 1) {}
    uint64_t next() { uint64_t z = (s += 0x9E3779B97F4A7C15ull); z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull; z = (z ^ (z >> 27)) * 0x94D049BB133111EBull; return z ^ (z >> 31); }
    double u() { return (next() >> 11) * 0x1.0p-53; }
    double u(double a, double b) { return a + (b - a) * u(); }
    int i(int n) { return int(next() % uint64_t(n)); }
    double n() { return std::sqrt(-2 * std::log(1 - u())) * std::cos(2 * PI * u()); }
};

inline double envd(const char* n, double d) { const char* v = std::getenv((std::string("NESTX_") + n).c_str()); return v ? std::atof(v) : d; }  // núm chỉnh để đo A/B; tiền tố NESTX_ để biến môi trường lạ trên máy chấm không ảnh hưởng

using Clock = std::chrono::steady_clock;
inline double since(Clock::time_point t) { return std::chrono::duration<double>(Clock::now() - t).count(); }

#ifdef PROF
#include <x86intrin.h>
struct Prof { uint64_t c[8] = {0}, n[8] = {0}; ~Prof() { const char* nm[] = {"makeGeo", "polesHit", "collide", "severity", "eval_total", "images", "descend_overhead", "measure"}; for (int i = 0; i < 8; i++) if (n[i]) std::fprintf(stderr, "%-18s calls=%10llu  cycles=%6.2fG  per call=%7.0f\n", nm[i], (unsigned long long)n[i], c[i] / 1e9, double(c[i]) / n[i]); } };
inline Prof prof;
struct Tm { int i; uint64_t t; Tm(int i) : i(i), t(__rdtsc()) {} ~Tm() { prof.c[i] += __rdtsc() - t; prof.n[i]++; } };
#define TM(i) Tm tm_##i(i)
#else
#define TM(i)
#endif

constexpr int MAXV = 264, MAXP = 16;

struct Shape {  // một loại mảnh, tọa độ quanh tâm
    std::string id;
    int qty = 1;
    Poly orig;            // đa giác gốc (chưa dời tâm); rỗng nếu là hình tròn
    double radius = 0;    // > 0: hình tròn
    Pt c{0, 0};           // tâm quy chiếu trong tọa độ gốc
    double area = 0, R = 0, diam = 0, pen = 0;
    double minW = 0;      // bề rộng nhỏ nhất theo trục x khi xoay tùy ý: chu kỳ tuần hoàn không thể ngắn hơn
    int nv = 0, np = 0, nh = 0;
    alignas(32) float vx[MAXV], vy[MAXV], px[MAXP], py[MAXP], pr[MAXP];
    std::vector<float> hx, hy;  // bao lồi của mảnh gốc, để tính giới hạn trong tấm vải
};

struct Pose { double x = 0, y = 0, t = 0; };

struct Geo {  // mảnh đã xoay, tọa độ tương đối với tâm
    int nv = 0, np = 0;
    float x0, y0, x1, y1, R, diam, pen;
    alignas(32) float vx[MAXV + 8], vy[MAXV + 8], px[MAXP], py[MAXP], pr[MAXP];  // vx[nv] = vx[0]
};

inline void makeGeo(const Shape& s, double t, Geo& g) {
    TM(0);
    float c = float(std::cos(t)), n = float(std::sin(t));
    g.nv = s.nv; g.np = s.np; g.R = float(s.R); g.diam = float(s.diam); g.pen = float(s.pen);
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    for (int i = 0; i < s.nv; i++) {
        float x = c * s.vx[i] - n * s.vy[i], y = n * s.vx[i] + c * s.vy[i];
        g.vx[i] = x; g.vy[i] = y;
        x0 = std::min(x0, x); x1 = std::max(x1, x); y0 = std::min(y0, y); y1 = std::max(y1, y);
    }
    g.vx[s.nv] = g.vx[0]; g.vy[s.nv] = g.vy[0];
    g.x0 = x0; g.x1 = x1; g.y0 = y0; g.y1 = y1;
    for (int i = 0; i < MAXP; i++) { g.px[i] = c * s.px[i] - n * s.py[i]; g.py[i] = n * s.px[i] + c * s.py[i]; g.pr[i] = s.pr[i]; }
}

inline void negate(const Geo& a, Geo& g) {  // xoay 180 độ
    g.nv = a.nv; g.np = a.np; g.R = a.R; g.diam = a.diam; g.pen = a.pen;
    g.x0 = -a.x1; g.x1 = -a.x0; g.y0 = -a.y1; g.y1 = -a.y0;
    for (int i = 0; i <= a.nv; i++) { g.vx[i] = -a.vx[i]; g.vy[i] = -a.vy[i]; }
    for (int i = 0; i < MAXP; i++) { g.px[i] = -a.px[i]; g.py[i] = -a.py[i]; g.pr[i] = a.pr[i]; }
}

inline bool ptIn(const Geo& g, float x, float y) {
    int c = 0;
    for (int i = 0; i < g.nv; i++) {
        float ay = g.vy[i] - y, by = g.vy[i + 1] - y, ax = g.vx[i] - x, bx = g.vx[i + 1] - x;
        float k = ax * by - ay * bx;
        c += int((ay > 0) != (by > 0)) & int((k > 0) == (by > ay));
    }
    return c & 1;
}

// b đặt lệch (dx, dy) so với a. true nếu hai đa giác (đã nới khe) chồng nhau.
inline bool collide(const Geo& a, const Geo& b, float dx, float dy) {
    TM(2);
    float bx0 = b.x0 + dx, bx1 = b.x1 + dx, by0 = b.y0 + dy, by1 = b.y1 + dy;
    if (a.x1 < bx0 || bx1 < a.x0 || a.y1 < by0 || by1 < a.y0) return false;
    for (int i = 0; i < a.nv; i++) {
        float ax = a.vx[i] - dx, ay = a.vy[i] - dy, cx = a.vx[i + 1] - dx, cy = a.vy[i + 1] - dy;
        if (std::max(ax, cx) < b.x0 || std::min(ax, cx) > b.x1 || std::max(ay, cy) < b.y0 || std::min(ay, cy) > b.y1) continue;
        float ux = cx - ax, uy = cy - ay;
        int hit = 0;
#pragma GCC ivdep
        for (int j = 0; j < b.nv; j++) {
            float px = b.vx[j] - ax, py = b.vy[j] - ay, qx = b.vx[j + 1] - ax, qy = b.vy[j + 1] - ay;
            float d1 = ux * py - uy * px, d2 = ux * qy - uy * qx;
            float wx = qx - px, wy = qy - py;
            float d3 = wy * px - wx * py, d4 = wx * (uy - py) - wy * (ux - px);
            hit |= int(d1 * d2 <= 0) & int(d3 * d4 <= 0);
        }
        if (hit) return true;
    }
    // Không cạnh nào cắt nhau: chỉ còn khả năng lồng nhau.
    if (a.x0 >= bx0 && a.x1 <= bx1 && a.y0 >= by0 && a.y1 <= by1) return ptIn(b, a.px[0] - dx, a.py[0] - dy);
    if (bx0 >= a.x0 && bx1 <= a.x1 && by0 >= a.y0 && by1 <= a.y1) return ptIn(a, b.px[0] + dx, b.py[0] + dy);
    return false;
}

// Mức chồng lấn: tổng độ ngập sâu giữa các pole, có đuôi giảm dần để luôn chỉ đường thoát (Eq. 5-7 của sparrow).
inline float severity(const Geo& a, const Geo& b, float dx, float dy) {
    TM(3);
    static const float reps = float(envd("REPS", 0.003));
    float eps = reps * std::max(a.diam, b.diam), e2 = eps * eps, al = 0;
    for (int i = 0; i < a.np; i++) {
        float ax = a.px[i] - dx, ay = a.py[i] - dy, ar = a.pr[i], s = 0;
        for (int j = 0; j < MAXP; j++) {
            float ex = b.px[j] - ax, ey = b.py[j] - ay, br = b.pr[j];
            float d = ar + br - std::sqrt(ex * ex + ey * ey);
            float v = d > eps ? d : e2 / (2 * eps - std::min(d, eps));
            s += v * std::min(ar, br);
        }
        al += s;
    }
    return std::sqrt(2 * al) * std::sqrt(a.pen * b.pen) * 1e-2f;
}

inline bool polesHit(const Geo& a, const Geo& b, float dx, float dy) {
    TM(1);
    for (int i = 0; i < std::min(a.np, 4); i++) {
        float ax = a.px[i] - dx, ay = a.py[i] - dy, ar = a.pr[i];
        int hit = 0;
        for (int j = 0; j < MAXP; j++) {
            float ex = b.px[j] - ax, ey = b.py[j] - ay, s = ar + b.pr[j];
            hit |= int(ex * ex + ey * ey < s * s) & int(b.pr[j] > 0);
        }
        if (hit) return true;
    }
    return false;
}

inline float pairLoss(const Geo& a, const Geo& b, float dx, float dy) {
    if (a.x1 < b.x0 + dx || b.x1 + dx < a.x0 || a.y1 < b.y0 + dy || b.y1 + dy < a.y0) return 0.f;  // hộp bao rời nhau: rẻ nhất, đặt trước
    return polesHit(a, b, dx, dy) || collide(a, b, dx, dy) ? severity(a, b, dx, dy) : 0.f;
}

struct Layout {
    const std::vector<Shape>* sh = nullptr;
    double W = 0, L = 0;      // L: chiều dài tấm vải, hoặc chu kỳ P nếu tuần hoàn
    bool per = false, p2 = false;
    std::vector<int> type;
    std::vector<Pose> pose;
    std::vector<Geo> geo;     // [i]: mảnh i; [N + i]: bản xoay 180 độ của nó (khi p2)
    std::vector<float> w;     // trọng số cặp (guided local search)
    std::vector<float> colW;  // tổng mức chồng có trọng số của mảnh i
    struct Hit { int i, j; float v; };
    std::vector<Hit> hits;
    std::vector<std::vector<int>> bucket;
    static constexpr double BW = 120;
    double Rmax = 0;
    const std::atomic<bool>* stop = nullptr;
    Clock::time_point t0 = Clock::now();
    double deadline = 1e18;
    uint64_t evals = 0;

    int N() const { return int(type.size()); }
    bool timeUp() const { return since(t0) > deadline || (stop && stop->load(std::memory_order_relaxed)); }

    void init(const std::vector<Shape>& s, std::vector<int> ty, std::vector<Pose> po, double W_, double L_, bool per_, bool p2_) {
        sh = &s; type = std::move(ty); pose = std::move(po); W = W_; L = L_; per = per_; p2 = p2_;
        Rmax = 0;
        for (int t : type) Rmax = std::max(Rmax, s[t].R);
        w.assign(size_t(N()) * N(), 1.f);
        rebuild();
    }
    void rebuild() {
        geo.resize(size_t(N()) * (p2 ? 2 : 1));
        bucket.assign(per ? 0 : size_t(L / BW) + 2, {});
        for (int i = 0; i < N(); i++) {
            fit(type[i], pose[i]);
            makeGeo((*sh)[type[i]], pose[i].t, geo[i]);
            if (p2) negate(geo[i], geo[N() + i]);
            if (!per) bucket[bk(pose[i].x)].push_back(i);
        }
    }
    size_t bk(double x) const { return size_t(std::clamp(x / BW, 0.0, double(bucket.size() - 1))); }

    // Kéo mảnh vào trong tấm vải (chiều rộng luôn bị chặn, chiều dài chỉ khi không tuần hoàn).
    void fit(int ty, Pose& p) const {
        const Shape& s = (*sh)[ty];
        float c = float(std::cos(p.t)), n = float(std::sin(p.t)), x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
        for (int i = 0; i < s.nh; i++) {
            float x = c * s.hx[i] - n * s.hy[i], y = n * s.hx[i] + c * s.hy[i];
            x0 = std::min(x0, x); x1 = std::max(x1, x); y0 = std::min(y0, y); y1 = std::max(y1, y);
        }
        const double m = 1e-3 + s.radius;  // biên an toàn cho sai số float
        p.y = std::max(std::min(p.y, W - y1 - m), double(-y0) + m);
        if (per) { p.x = std::fmod(p.x, L); if (p.x < 0) p.x += L; }
        else p.x = std::max(std::min(p.x, L - x1 - m), double(-x0) + m);
    }

    // Tổng mức chồng có trọng số của mảnh i nếu đặt ở p; dừng sớm khi vượt bound.
    double eval(int i, Pose& p, Geo& g, double bound) {
        TM(4);
        evals++;
        fit(type[i], p);
        makeGeo((*sh)[type[i]], p.t, g);
        double tot = 0;
        const float* wi = &w[size_t(i) * N()];
        if (per) {
            Geo m;
            if (p2) negate(g, m);
            for (double s = L; s < 2 * g.R; s += L) tot += 2.0 * wi[i] * pairLoss(g, g, float(s), 0);
            if (p2) tot += 2.0 * wi[i] * images(g, m, -2 * p.x, W - 2 * p.y);
            if (tot >= bound) return tot;
            for (int j = 0; j < N(); j++) {
                if (j == i) continue;
                float v = images(g, geo[j], pose[j].x - p.x, pose[j].y - p.y);
                if (p2) v += images(g, geo[N() + j], -pose[j].x - p.x, W - pose[j].y - p.y);
                if (v > 0 && (tot += double(v) * wi[j]) >= bound) return tot;
            }
        } else {
            size_t a = bk(p.x - g.R - Rmax), b = bk(p.x + g.R + Rmax);
            for (size_t k = a; k <= b; k++)
                for (int j : bucket[k]) {
                    if (j == i) continue;
                    float dx = float(pose[j].x - p.x), dy = float(pose[j].y - p.y), r = g.R + geo[j].R;
                    if (dx * dx + dy * dy > r * r) continue;
                    float v = pairLoss(g, geo[j], dx, dy);
                    if (v > 0 && (tot += double(v) * wi[j]) >= bound) return tot;
                }
        }
        return tot;
    }
    float images(const Geo& a, const Geo& b, double dx, double dy) const {
        float r = a.R + b.R, v = 0;
        if (std::abs(dy) >= r) return 0;
        double s = dx - L * std::floor(dx / L + 0.5);
        for (double q = s; q < r; q += L) if (q * q + dy * dy < double(r) * r) v += pairLoss(a, b, float(q), float(dy));
        for (double q = s - L; q > -r; q -= L) if (q * q + dy * dy < double(r) * r) v += pairLoss(a, b, float(q), float(dy));
        return v;
    }

    void moveTo(int i, const Pose& p, const Geo& g) {
        if (!per) {
            size_t a = bk(pose[i].x), b = bk(p.x);
            if (a != b) { auto& v = bucket[a]; v.erase(std::find(v.begin(), v.end(), i)); bucket[b].push_back(i); }
        }
        pose[i] = p; geo[i] = g;
        if (p2) negate(g, geo[N() + i]);
    }

    // Tính lại toàn bộ các cặp chồng nhau; trả về tổng (không trọng số).
    double measure() {
        hits.clear();
        double z = 0;
        int n = N();
        auto add = [&](int i, int j, float v) { if (v > 0) { hits.push_back({i, j, v}); z += v; } };
        if (per) {
            for (int i = 0; i < n; i++) {
                float v = 0;
                for (double s = L; s < 2 * geo[i].R; s += L) v += 2 * pairLoss(geo[i], geo[i], float(s), 0);
                if (p2) v += 2 * images(geo[i], geo[n + i], -2 * pose[i].x, W - 2 * pose[i].y);
                add(i, i, v);
                for (int j = i + 1; j < n; j++) {
                    v = images(geo[i], geo[j], pose[j].x - pose[i].x, pose[j].y - pose[i].y);
                    if (p2) v += images(geo[i], geo[n + j], -pose[j].x - pose[i].x, W - pose[j].y - pose[i].y);
                    add(i, j, v);
                }
            }
        } else {
            for (int i = 0; i < n; i++)
                for (size_t k = bk(pose[i].x), e = bk(pose[i].x + geo[i].R + Rmax); k <= e; k++)
                    for (int j : bucket[k]) {
                        if (pose[j].x < pose[i].x || (pose[j].x == pose[i].x && j <= i)) continue;
                        float dx = float(pose[j].x - pose[i].x), dy = float(pose[j].y - pose[i].y), r = geo[i].R + geo[j].R;
                        if (dx * dx + dy * dy < r * r) add(i, j, pairLoss(geo[i], geo[j], dx, dy));
                    }
        }
        return z;
    }

    void updateWeights() {
        float mx = 0;
        for (auto& h : hits) mx = std::max(mx, h.v);
        static const float wd = float(envd("WD", 0.95)), wl = float(envd("WML", 1.05)), wu = float(envd("WMU", 1.3));
        for (auto& x : w) x = std::max(1.f, x * wd);
        int n = N();
        for (auto& h : hits) {
            float f = (wl + (wu - wl) * h.v / mx) / wd;
            float& a = w[size_t(h.i) * n + h.j];
            a *= f;
            w[size_t(h.j) * n + h.i] = a;
        }
        float wm = 0;
        for (auto& h : hits) wm = std::max(wm, w[size_t(h.i) * n + h.j]);
        if (wm > 1e6f) for (auto& x : w) x = std::max(1.f, x * 1e-3f);  // nhân dồn mãi sẽ tràn float
    }

    // Tọa độ giảm dần: thử +-bước trên một trục ngẫu nhiên (x, y, hai đường chéo, góc xoay).
    double descend(int i, Pose& p, Geo& g, double f, double st, double sr, double minT, Rng& r) {
        Geo h;
        const double minR = minT / (*sh)[type[i]].R;
        while (f > 0 && (st > minT || sr > minR)) {
            int ax = r.i(6);
            bool rot = ax >= 4;
            if (rot ? sr <= minR : st <= minT) { rot = !rot; ax = r.i(4); }
            double dx = 0, dy = 0, dt = 0;
            if (rot) dt = sr; else if (ax == 0) dx = st; else if (ax == 1) dy = st; else { dx = st * 0.7071; dy = ax == 2 ? dx : -dx; }
            bool ok = false;
            for (int s = 1; s >= -1; s -= 2) {
                Pose q{p.x + s * dx, p.y + s * dy, p.t + s * dt};
                double v = eval(i, q, h, f);
                if (v < f) { f = v; p = q; std::swap(g, h); ok = true; }
            }
            (rot ? sr : st) *= ok ? sInc : 0.5;
        }
        return f;
    }

    // Tìm chỗ mới ít chồng nhất cho mảnh i (Algorithm 6): mẫu rải khắp tấm + mẫu quanh chỗ cũ, rồi tinh chỉnh 3 mẫu tốt nhất.
    bool relocate(int i, Rng& r) {
        Geo g;
        Pose p = pose[i];
        double cur = eval(i, p, g, 1e300);
        if (cur <= 0) return false;
        const Shape& s = (*sh)[type[i]];
        struct C { double f; Pose p; };
        C best[3] = {{1e300, p}, {1e300, p}, {1e300, p}};
        auto push = [&](Pose q) {
            double f = eval(i, q, g, best[2].f);
            if (f >= best[2].f) return;
            for (int k = 0; k < 3; k++)  // gần trùng với mẫu đã có: chỉ giữ mẫu tốt hơn
                if (best[k].f < 1e300 && std::hypot(best[k].p.x - q.x, best[k].p.y - q.y) < 0.02 * s.diam && std::abs(std::remainder(best[k].p.t - q.t, 2 * PI)) < 0.03) {
                    if (f < best[k].f) { best[k] = {f, q}; for (; k > 0 && best[k].f < best[k - 1].f; k--) std::swap(best[k], best[k - 1]); }
                    return;
                }
            best[2] = {f, q};
            for (int k = 2; k > 0 && best[k].f < best[k - 1].f; k--) std::swap(best[k], best[k - 1]);
        };
        push(p);
        for (int k = 0; k < nFoc; k++) push({p.x + 0.12 * s.diam * r.n(), p.y + 0.12 * s.diam * r.n(), p.t + (r.i(4) ? rotNoise * r.n() : (angs == 2 ? PI : (1 + r.i(3)) * PI / 2))});
        double span = per ? L : std::min(L, winX);
        double lo = per ? 0 : std::clamp(p.x - span / 2, 0.0, L - span);
        for (int k = 0; k < nDiv; k++) push({r.u(lo, lo + span), r.u(0, W), r.u() < ortho ? r.i(angs) * (2 * PI / angs) : r.u(0, 2 * PI)});
        Geo bg = geo[i];
        Pose bp = pose[i];
        double bf = cur;
        for (auto& c : best) {
            if (c.f >= 1e300) continue;
            c.f = eval(i, c.p, g, 1e300);
            c.f = descend(i, c.p, g, c.f, ds0 * s.diam, rotStep, 0.004 * s.diam, r);
            if (c.f < bf) { bf = c.f; bp = c.p; bg = g; }
            if (bf <= 0) break;
        }
        if (bf > 0) bf = descend(i, bp, bg, bf, 0.004 * s.diam, rotStep * 0.08, 0.0002 * s.diam, r);
        if (bf < cur) { moveTo(i, bp, bg); return true; }
        return false;
    }
    int nDiv = 40, nFoc = 24;
    int angs = 4;                        // số góc thô: 4 = 0/90/180/270, 2 = 0/180
    double ds0 = 0.04, sInc = 1.1;       // bước dò ban đầu (theo đường kính) và hệ số tăng khi thành công
    double ortho = 1.0;                  // tỉ lệ mẫu lấy ở bội số 90 độ (đo A/B trên 12 file: 1,0 kín hơn 0,0)
    double rotNoise = 0.08, rotStep = 0.05;  // vi chỉnh góc liên tục
    double winX = 1e18;  // khi tấm dài: chỉ rải mẫu trong cửa sổ quanh mảnh

    double sweep(Rng& r) {
        std::vector<int> c;
        for (auto& h : hits) { c.push_back(h.i); c.push_back(h.j); }
        std::sort(c.begin(), c.end()); c.erase(std::unique(c.begin(), c.end()), c.end());
        for (size_t k = c.size(); k > 1; k--) std::swap(c[k - 1], c[r.i(int(k))]);
        for (int i : c) { if (timeUp()) break; relocate(i, r); }
        return measure();
    }

    // Gỡ chồng lấn (Algorithm 9). true nếu hết chồng; nếu không, để lại trạng thái ít chồng nhất.
    bool separate(int K, int Nmax, Rng& r) {
        double z = measure(), zb = z;
        std::vector<Pose> pb = pose;
        for (int k = 0; k < K && z > 0 && !timeUp();) {
            double zs = zb;
            for (int n = 0; n < Nmax && z > 0 && !timeUp();) {
                updateWeights();
                z = sweep(r);
                if (z < zb) { if (z < 0.98 * zb) n = 0; else n++; zb = z; pb = pose; } else n++;
            }
            if (z <= 0) break;
            k = zb < 0.98 * zs ? 0 : k + 1;
            pose = pb; rebuild(); z = measure();
        }
        return z <= 0;
    }

    void setLength(double nl) {  // co giãn đều theo chiều dài
        for (auto& p : pose) p.x *= nl / L;
        L = nl;
        rebuild();
    }
};
