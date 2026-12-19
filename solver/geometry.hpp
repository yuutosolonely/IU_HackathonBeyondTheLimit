// Tiền xử lý hình học cho từng loại mảnh: đơn giản hóa ra ngoài, nới 0,5 mm cho khe cắt, tính các "pole".
#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

constexpr double PI = 3.14159265358979323846;
struct Pt { double x, y; };
using Poly = std::vector<Pt>;

inline double cross(Pt o, Pt a, Pt b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
inline double dist(Pt a, Pt b) { return std::hypot(a.x - b.x, a.y - b.y); }

inline double polyArea(const Poly& p) {
    double s = 0;
    for (size_t i = 0, n = p.size(); i < n; i++) { const Pt &a = p[i], &b = p[(i + 1) % n]; s += a.x * b.y - a.y * b.x; }
    return s / 2;
}

inline double ptSegDist(Pt p, Pt a, Pt b) {
    double dx = b.x - a.x, dy = b.y - a.y, l = dx * dx + dy * dy;
    double t = l > 0 ? std::clamp(((p.x - a.x) * dx + (p.y - a.y) * dy) / l, 0.0, 1.0) : 0;
    return std::hypot(p.x - a.x - t * dx, p.y - a.y - t * dy);
}

inline bool segCross(Pt a, Pt b, Pt c, Pt d) {
    double d1 = cross(a, b, c), d2 = cross(a, b, d), d3 = cross(c, d, a), d4 = cross(c, d, b);
    return ((d1 > 0) != (d2 > 0)) && ((d3 > 0) != (d4 > 0));
}

inline double segSegDist(Pt a, Pt b, Pt c, Pt d) {
    if (segCross(a, b, c, d)) return 0;
    return std::min({ptSegDist(a, c, d), ptSegDist(b, c, d), ptSegDist(c, a, b), ptSegDist(d, a, b)});
}

inline bool inside(const Poly& p, Pt q) {
    bool in = false;
    for (size_t i = 0, j = p.size() - 1; i < p.size(); j = i++)
        if ((p[i].y > q.y) != (p[j].y > q.y) && q.x < (p[j].x - p[i].x) * (q.y - p[i].y) / (p[j].y - p[i].y) + p[i].x) in = !in;
    return in;
}

// Khoảng cách chính xác giữa hai đa giác (0 nếu cắt nhau hoặc lồng nhau).
inline double polyDist(const Poly& a, const Poly& b) {
    if (inside(a, b[0]) || inside(b, a[0])) return 0;
    double d = 1e18;
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++) d = std::min(d, segSegDist(a[i], a[(i + 1) % a.size()], b[j], b[(j + 1) % b.size()]));
    return d;
}

inline bool isSimple(const Poly& p) {
    size_t n = p.size();
    if (n < 3 || polyArea(p) <= 0) return false;
    for (size_t i = 0; i < n; i++)
        for (size_t j = i + 2; j < n; j++) {
            if (i == 0 && j == n - 1) continue;
            if (segSegDist(p[i], p[(i + 1) % n], p[j], p[(j + 1) % n]) < 1e-9) return false;
        }
    return true;
}

inline bool lineX(Pt a, Pt b, Pt c, Pt d, Pt& q) {  // giao điểm hai đường thẳng ab, cd
    double r = (b.x - a.x) * (d.y - c.y) - (b.y - a.y) * (d.x - c.x);
    if (std::abs(r) < 1e-12 * (dist(a, b) * dist(c, d) + 1e-300)) return false;
    double t = ((c.x - a.x) * (d.y - c.y) - (c.y - a.y) * (d.x - c.x)) / r;
    q = {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
    return true;
}

inline Poly convexHull(Poly p) {
    std::sort(p.begin(), p.end(), [](Pt a, Pt b) { return a.x < b.x || (a.x == b.x && a.y < b.y); });
    Poly h(2 * p.size() + 1);
    size_t k = 0;
    for (size_t i = 0; i < p.size(); i++) { while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--; h[k++] = p[i]; }
    for (size_t i = p.size() - 1, t = k + 1; i-- > 0;) { while (k >= t && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--; h[k++] = p[i]; }
    h.resize(k > 1 ? k - 1 : k);
    return h;
}

// Bớt cạnh nhưng CHỈ phình ra ngoài (hình mới luôn chứa hình cũ), tổng diện tích thêm <= budget. (Gardeyn 2025, mục đơn giản hóa)
inline Poly simplifyOut(Poly p, double budget) {
    while (p.size() > 3) {
        size_t n = p.size();
        struct Cand { double a; size_t i; bool edge; Pt q; };
        std::vector<Cand> cs;
        for (size_t i = 0; i < n; i++) {
            Pt a = p[(i + n - 1) % n], b = p[i], c = p[(i + 1) % n], d = p[(i + 2) % n];
            double cb = cross(a, b, c), cc = cross(b, c, d);
            if (cb <= 1e-12) { cs.push_back({-cb / 2, i, false, {}}); continue; }
            Pt q;
            if (cc > 0 && n > 4 && lineX(a, b, d, c, q)) {
                bool f1 = (q.x - b.x) * (b.x - a.x) + (q.y - b.y) * (b.y - a.y) > 0, f2 = (q.x - c.x) * (c.x - d.x) + (q.y - c.y) * (c.y - d.y) > 0;
                if (f1 && f2) cs.push_back({std::abs(cross(b, q, c)) / 2, i, true, q});
            }
        }
        std::sort(cs.begin(), cs.end(), [](const Cand& a, const Cand& b) { return a.a < b.a; });
        bool done = true;
        for (auto& c : cs) {
            if (c.a > budget) break;
            Poly r = p;
            if (c.edge) { r[c.i] = c.q; r.erase(r.begin() + (c.i + 1) % n); } else r.erase(r.begin() + c.i);
            if (!isSimple(r)) continue;
            budget -= c.a; p = r; done = false;
            break;
        }
        if (done) break;
    }
    return p;
}

// Nới ra ngoài khoảng d bằng góc miter, góc quá nhọn thì vát. Trả về rỗng nếu kết quả không đạt (tự kiểm tra).
inline Poly offsetOut(const Poly& p, double d) {
    size_t n = p.size();
    struct Line { Pt a, b; };
    std::vector<Line> ls;
    for (size_t i = 0; i < n; i++) {
        Pt a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
        double l = dist(a, b), l2 = dist(b, c);
        Pt u{(b.x - a.x) / l, (b.y - a.y) / l}, v{(c.x - b.x) / l2, (c.y - b.y) / l2};
        ls.push_back({{a.x + u.y * d, a.y - u.x * d}, {b.x + u.y * d, b.y - u.x * d}});
        if (u.x * v.x + u.y * v.y < 0 && u.x * v.y - u.y * v.x > 0) {  // góc nhọn: thêm cạnh vát vuông góc phân giác
            Pt m{u.x - v.x, u.y - v.y};
            double lm = std::hypot(m.x, m.y);
            m = {m.x / lm, m.y / lm};
            Pt o{b.x + m.x * d, b.y + m.y * d};
            ls.push_back({{o.x + m.y * l, o.y - m.x * l}, {o.x - m.y * l, o.y + m.x * l}});
            if (cross({0, 0}, {ls.back().b.x - ls.back().a.x, ls.back().b.y - ls.back().a.y}, v) < 0) std::swap(ls.back().a, ls.back().b);
        }
    }
    Poly r;
    for (size_t i = 0; i < ls.size(); i++) {
        Pt q;
        const Line &a = ls[i], &b = ls[(i + 1) % ls.size()];
        r.push_back(lineX(a.a, a.b, b.a, b.b, q) ? q : a.b);
    }
    if (!isSimple(r)) return {};
    for (auto& v : p) if (!inside(r, v)) return {};
    for (size_t i = 0; i < r.size(); i++)
        for (size_t j = 0; j < n; j++) if (segSegDist(r[i], r[(i + 1) % r.size()], p[j], p[(j + 1) % n]) < d - 1e-7) return {};
    return r;
}

struct Pole { double x, y, r; };

// Các hình tròn nội tiếp lớn dần nhỏ, gần như phủ kín mảnh (poles of inaccessibility).
inline std::vector<Pole> makePoles(const Poly& p, size_t maxN) {
    double x0 = 1e18, y0 = 1e18, x1 = -1e18, y1 = -1e18;
    for (auto& v : p) { x0 = std::min(x0, v.x); x1 = std::max(x1, v.x); y0 = std::min(y0, v.y); y1 = std::max(y1, v.y); }
    std::vector<Pole> ps;
    auto edgeDist = [&](Pt q) {
        if (!inside(p, q)) return -1.0;
        double d = 1e18;
        for (size_t i = 0; i < p.size(); i++) d = std::min(d, ptSegDist(q, p[i], p[(i + 1) % p.size()]));
        return d;
    };
    auto poleDist = [&](Pt q, double d) {
        for (auto& c : ps) d = std::min(d, dist(q, {c.x, c.y}) - c.r);
        return d;
    };
    double area = polyArea(p), cov = 0;
    const int G = 40;
    std::vector<std::pair<Pt, double>> grid;  // khoảng cách tới biên chỉ tính một lần
    for (int i = 0; i < G; i++)
        for (int j = 0; j < G; j++) {
            Pt q{x0 + (i + .5) / G * (x1 - x0), y0 + (j + .5) / G * (y1 - y0)};
            double d = edgeDist(q);
            if (d > 0) grid.push_back({q, d});
        }
    while (ps.size() < maxN && (cov < 0.92 * area || ps.size() < 4)) {
        Pt b{0, 0};
        double bs = -1;
        for (auto& [q, d] : grid) {
            double v = poleDist(q, d);
            if (v > bs) { bs = v; b = q; }
        }
        if (bs <= 0) { if (ps.empty()) ps.push_back({p[0].x, p[0].y, 0.5}); break; }
        for (double st = std::max(x1 - x0, y1 - y0) / G; st > 1e-3;) {
            bool ok = false;
            for (int k = 0; k < 8; k++) {
                Pt q{b.x + st * std::cos(k * PI / 4), b.y + st * std::sin(k * PI / 4)};
                double s = poleDist(q, edgeDist(q));
                if (s > bs) { bs = s; b = q; ok = true; }
            }
            if (!ok) st /= 2;
        }
        if (!ps.empty() && bs < 0.03 * ps[0].r) break;
        ps.push_back({b.x, b.y, bs});
        cov += PI * bs * bs;
    }
    return ps;
}
