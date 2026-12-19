// Đọc bài toán và chuẩn bị dữ liệu cho từng loại mảnh.
#pragma once
#include <fstream>
#include <sstream>
#include "json.hpp"
#include "layout.hpp"

struct Instance { double L, W, setArea = 0; int pieces = 0; std::vector<Shape> sh; };

constexpr double GAP = 1.0;

inline Shape makeShape(const Json& p) {
    Shape s;
    s.id = p["id"].str; s.qty = int(p["quantity"].num);
    Poly base, infl, hull;
    const double d = GAP / 2 + 2e-3;  // nửa khe + biên cho sai số float32 (tọa độ vài nghìn mm có sai số ~3e-4)
    if (p.has("radius")) {
        s.radius = p["radius"].num; s.area = PI * s.radius * s.radius;
        double rr = (s.radius + d) / std::cos(PI / 48);  // đa giác 48 cạnh ngoại tiếp
        for (int i = 0; i < 48; i++) infl.push_back({rr * std::cos(2 * PI * i / 48), rr * std::sin(2 * PI * i / 48)});
        hull = {{0, 0}};
    } else {
        for (auto& t : p["vertices"].arr) s.orig.push_back({t.arr[0].num, t.arr[1].num});
        base = s.orig;
        if (polyArea(base) < 0) std::reverse(base.begin(), base.end());
        s.area = polyArea(base);
        Poly cl;
        for (auto& q : base) if (cl.empty() || dist(cl.back(), q) > 1e-7) cl.push_back(q);
        while (cl.size() > 3 && dist(cl.back(), cl[0]) <= 1e-7) cl.pop_back();
        const double sm = envd("SIMP", 0.001);
        // Chọn mức đơn giản hóa nhỏ nhất cho ra tối đa NVT đỉnh (nhiều đỉnh làm kiểm tra va chạm chậm theo bình phương); không đạt thì lấy bản ít đỉnh nhất.
        const size_t NVT = size_t(envd("NVT", 80));
        Poly bestP;
        for (double a : {sm, 2 * sm, 4 * sm, 10 * sm, 30 * sm}) {
            Poly c = offsetOut(simplifyOut(cl, a * s.area), d);
            if (c.empty() || c.size() >= MAXV) continue;
            if (bestP.empty() || c.size() < bestP.size()) bestP = c;
            if (c.size() <= NVT) break;
        }
        infl = bestP;
        if (infl.empty()) infl = offsetOut(convexHull(cl), d);
        if (infl.empty() || infl.size() >= MAXV) {  // đường lùi cuối: hộp bao nới ra, luôn hợp lệ (chứa mảnh gốc, cách mảnh gốc >= d)
            double x0 = 1e18, y0 = 1e18, x1 = -1e18, y1 = -1e18;
            for (auto& q : cl) { x0 = std::min(x0, q.x); x1 = std::max(x1, q.x); y0 = std::min(y0, q.y); y1 = std::max(y1, q.y); }
            infl = {{x0 - d, y0 - d}, {x1 + d, y0 - d}, {x1 + d, y1 + d}, {x0 - d, y1 + d}};
        }
        hull = convexHull(cl);
        s.c = {0, 0};  // tâm: lặp thu về tâm đường tròn bao nhỏ nhất
        for (auto& q : infl) { s.c.x += q.x / infl.size(); s.c.y += q.y / infl.size(); }
        for (int it = 1; it <= 2000; it++) {
            Pt f = s.c;
            for (auto& q : infl) if (dist(q, s.c) > dist(f, s.c)) f = q;
            s.c.x += (f.x - s.c.x) / (it + 1); s.c.y += (f.y - s.c.y) / (it + 1);
        }
    }
    auto rel = [&](Pt q) { return Pt{q.x - s.c.x, q.y - s.c.y}; };
    for (auto& q : infl) q = rel(q);
    s.nv = int(infl.size());
    for (int i = 0; i < s.nv; i++) { s.vx[i] = float(infl[i].x); s.vy[i] = float(infl[i].y); s.R = std::max(s.R, std::hypot(infl[i].x, infl[i].y)); }
    s.R += 1e-3;
    s.minW = 1e18;  // bề rộng nhỏ nhất theo x trên 180 góc (chỉ cần xét 180° vì đối xứng)
    for (int k = 0; k < 180; k++) {
        double c = std::cos(k * PI / 180), sn = std::sin(k * PI / 180), lo = 1e18, hi = -1e18;
        for (auto& q : infl) { double x = c * q.x - sn * q.y; lo = std::min(lo, x); hi = std::max(hi, x); }
        s.minW = std::min(s.minW, hi - lo);
    }
    for (auto& a : infl) for (auto& b : infl) s.diam = std::max(s.diam, dist(a, b));
    for (auto& q : hull) { Pt t = rel(q); s.hx.push_back(float(t.x)); s.hy.push_back(float(t.y)); }
    s.nh = int(hull.size());
    s.pen = std::pow(std::sqrt(polyArea(convexHull(infl))), envd("PENP", 1.0));  // phạt hình dạng: càng to/lõm càng khó gỡ (sparrow Eq. 6)
    auto ps = makePoles(infl, MAXP);
    s.np = int(ps.size());
    for (int i = 0; i < MAXP; i++) {  // chỗ trống: pole bán kính 0 trùng pole đầu
        s.px[i] = float(i < s.np ? ps[i].x : ps[0].x); s.py[i] = float(i < s.np ? ps[i].y : ps[0].y); s.pr[i] = float(i < s.np ? ps[i].r : 0);
    }
    return s;
}

inline Instance loadInstance(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("không mở được " + path);
    std::stringstream ss; ss << f.rdbuf();
    Json j = Json::parse(ss.str());
    Instance in;
    in.L = j["L"].num; in.W = j["W"].num;
    for (auto& p : j["pieces"].arr) { in.sh.push_back(makeShape(p)); in.setArea += in.sh.back().area * in.sh.back().qty; in.pieces += in.sh.back().qty; }
    return in;
}
