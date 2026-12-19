// Giai đoạn A: tìm mẫu k bộ lặp lại theo chiều dài với chu kỳ P ngắn nhất.
#pragma once
#include <cstdio>
#include "instance.hpp"

struct PeriodicResult { double P = 1e18, density = 0; int k = 0; bool p2 = false; std::vector<int> type; std::vector<Pose> pose; uint64_t evals = 0; };

inline PeriodicResult periodicSearch(const Instance& in, int k, bool p2, double seconds, uint64_t seed, const std::atomic<bool>* stop, Clock::time_point t0, double ortho = 1.0) {
    Rng r(seed);
    Layout a;
    a.t0 = t0; a.deadline = seconds; a.stop = stop; a.ortho = ortho;
    auto env = envd;
    a.nDiv = int(env("ND", a.nDiv)); a.nFoc = int(env("NF", a.nFoc)); a.rotNoise = env("RN", a.rotNoise); a.rotStep = env("RS", a.rotStep);
    a.angs = int(env("ANGS", 4)); a.ds0 = env("DS0", a.ds0); a.sInc = env("SINC", a.sInc);
    const double growStep = env("ST", 0.01);
    const int sepK = int(env("KK", 2)), sepN = int(env("NN", 60));
    std::vector<int> ty;
    for (int s = 0; s < (p2 ? k / 2 : k); s++) for (size_t i = 0; i < in.sh.size(); i++) for (int q = 0; q < in.sh[i].qty; q++) ty.push_back(int(i));
    double total = k * in.setArea, P = total / in.W / 0.78;
    for (auto& sh : in.sh) P = std::max(P, 1.05 * sh.minW);  // chu kỳ ngắn hơn bề rộng một mảnh thì mảnh chồng lên bản sao của chính nó
    std::vector<Pose> po;
    for (size_t i = 0; i < ty.size(); i++) po.push_back({r.u(0, P), r.u(0, in.W), r.u() < ortho ? r.i(a.angs) * (2 * PI / a.angs) : r.u(0, 2 * PI)});
    a.init(in.sh, ty, po, in.W, P, true, p2);
    PeriodicResult best;
    best.k = k; best.p2 = p2; best.type = ty;
    const bool trace0 = envd("TRACE", 0) > 0;
    double gf = 0.03;
    while (!a.timeUp() && !a.separate(sepK, sepN, r)) {
        if (trace0) std::fprintf(stderr, "  khởi tạo: t=%.2f P=%.1f chưa khả thi, density=%.3f\n", since(t0), a.L, total / in.W / a.L);
        a.setLength(a.L * (1 + gf));
        gf = std::min(0.3, gf * 1.5);  // thất bại liên tiếp: tăng nhanh dần, bước nén sau đó sẽ co lại cho khít
    }
    double step = growStep;
    const int pert = int(envd("PERT", 1));
    const bool trace = envd("TRACE", 0) > 0;
    auto save = [&] { best.P = a.L; best.pose = a.pose; best.density = total / in.W / a.L; if (trace) std::fprintf(stderr, "t=%6.2f P=%8.2f d=%.4f evals=%.1fM\n", since(t0), a.L, best.density, a.evals / 1e6); };
    if (a.measure() <= 0) save();
    int fails = 0;
    while (!a.timeUp() && best.density > 0) {
        a.setLength(best.P * (1 - step));
        if (a.separate(sepK, sepN, r)) { save(); fails = 0; step = std::min(growStep, step * 1.3); continue; }
        fails++;
        if (trace && fails % 25 == 0) std::fprintf(stderr, "  t=%6.2f fails=%d step=%.4f\n", since(t0), fails, step);
        step = std::max(0.0008, step * 0.6);
        if (fails % 4 == 0) a.pose = best.pose, a.L = best.P, a.rebuild();
        // Xáo trộn: đổi chỗ hai mảnh lớn (sparrow), rồi gỡ lại ở chu kỳ mới.
        int n = a.N(), i = r.i(n), j = r.i(n);
        for (int t = 0; t < 30 && (in.sh[a.type[i]].area < 0.3 * in.setArea / in.pieces || a.type[i] == a.type[j] || in.sh[a.type[j]].area < 0.3 * in.setArea / in.pieces); t++) i = r.i(n), j = r.i(n);
        if (pert > 0) { std::swap(a.pose[i].x, a.pose[j].x); std::swap(a.pose[i].y, a.pose[j].y); }
        if (pert > 1) { a.pose[i].t += PI; a.pose[j].t += PI * (1 + r.i(2)) / 2; }
        a.rebuild();
    }
    best.evals = a.evals;
    return best;
}

// Đa giác thật (không nới) của mảnh khi đặt ở pose: Q = T + Rot(t)(P - c). Hình tròn: một điểm là tâm.
inline Poly placed(const Shape& s, const Pose& p) {
    if (s.radius > 0) return {{p.x, p.y}};
    Poly q;
    double c = std::cos(p.t), n = std::sin(p.t);
    for (auto& v : s.orig) { double x = v.x - s.c.x, y = v.y - s.c.y; q.push_back({p.x + c * x - n * y, p.y + n * x + c * y}); }
    return q;
}

// Kiểm tra độc lập mẫu tuần hoàn bằng hình học double: khe nhỏ nhất giữa mọi cặp ảnh.
inline double periodicMinGap(const Instance& in, const PeriodicResult& r) {
    struct It { const Shape* s; Poly q; };
    std::vector<It> base, all;
    for (size_t i = 0; i < r.type.size(); i++) {
        const Shape& s = in.sh[r.type[i]];
        const Pose& p = r.pose[i];
        base.push_back({&s, placed(s, p)});
        if (r.p2) base.push_back({&s, placed(s, {r.P - p.x, in.W - p.y, p.t + PI})});
    }
    int M = int(1200 / r.P) + 2;
    for (auto& b : base) for (int m = -M; m <= M; m++) { It t = b; for (auto& v : t.q) v.x += m * r.P; all.push_back(t); }
    double g = 1e9;
    for (size_t a = M; a < all.size(); a += 2 * M + 1)  // ảnh gốc (m = 0) so với mọi ảnh khác
        for (size_t b = 0; b < all.size(); b++) {
            if (a == b) continue;
            const It &u = all[a], &v = all[b];
            if (std::hypot(u.q[0].x - v.q[0].x, u.q[0].y - v.q[0].y) > u.s->diam + v.s->diam + 2) continue;
            double d;
            if (u.s->radius > 0 && v.s->radius > 0) d = dist(u.q[0], v.q[0]) - u.s->radius - v.s->radius;
            else if (u.s->radius > 0 || v.s->radius > 0) {
                const It &ci = u.s->radius > 0 ? u : v, &po = u.s->radius > 0 ? v : u;
                double m = 1e9;
                for (size_t i = 0; i < po.q.size(); i++) m = std::min(m, ptSegDist(ci.q[0], po.q[i], po.q[(i + 1) % po.q.size()]));
                d = (inside(po.q, ci.q[0]) ? 0 : m) - ci.s->radius;
            } else d = polyDist(u.q, v.q);
            g = std::min(g, d);
        }
    return g;
}
