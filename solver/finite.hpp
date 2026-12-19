// Giai đoạn B: cắt mẫu tuần hoàn thành tấm vải hữu hạn, đếm số bộ đủ, kiểm tra hình học double, ghi kết quả.
#pragma once
#include <cstdio>
#include <filesystem>
#include "periodic.hpp"

struct Item { int type; Pose pose; Poly q; double x0, x1, y0, y1; };

inline void bbox(Item& it) {
    it.x0 = it.y0 = 1e18; it.x1 = it.y1 = -1e18;
    for (auto& v : it.q) { it.x0 = std::min(it.x0, v.x); it.x1 = std::max(it.x1, v.x); it.y0 = std::min(it.y0, v.y); it.y1 = std::max(it.y1, v.y); }
}

inline Item makeItem(const Instance& in, int type, Pose p) {
    Item it{type, p, placed(in.sh[type], p), 0, 0, 0, 0};
    bbox(it);
    if (in.sh[type].radius > 0) { double r = in.sh[type].radius; it.x0 -= r; it.x1 += r; it.y0 -= r; it.y1 += r; }
    return it;
}

// Khoảng cách chính xác giữa hai mảnh đã đặt (âm/0 nếu chồng nhau).
inline double itemGap(const Instance& in, const Item& a, const Item& b) {
    const Shape &s = in.sh[a.type], &t = in.sh[b.type];
    if (s.radius > 0 && t.radius > 0) return dist(a.q[0], b.q[0]) - s.radius - t.radius;
    if (s.radius > 0 || t.radius > 0) {
        const Item &c = s.radius > 0 ? a : b, &p = s.radius > 0 ? b : a;
        double m = 1e18;
        for (size_t i = 0; i < p.q.size(); i++) m = std::min(m, ptSegDist(c.q[0], p.q[i], p.q[(i + 1) % p.q.size()]));
        return (inside(p.q, c.q[0]) ? 0 : m) - in.sh[c.type].radius;
    }
    return polyDist(a.q, b.q);
}

// true nếu khe giữa hai đa giác < need. Chính xác như polyDist(a, b) < need nhưng bỏ qua cặp cạnh có hộp bao cách nhau >= need
// (khoảng cách hai cạnh không thể nhỏ hơn khoảng cách hộp bao theo từng trục), nhanh hơn hàng chục lần với đa giác nhiều đỉnh.
inline bool polyCloser(const Poly& a, const Poly& b, double need) {
    if (inside(a, b[0]) || inside(b, a[0])) return true;
    const size_t n = a.size(), m = b.size();
    std::vector<Pt> bl(m), bh(m);  // hộp bao từng cạnh của b
    double X0 = 1e18, Y0 = 1e18, X1 = -1e18, Y1 = -1e18;
    for (size_t j = 0; j < m; j++) {
        const Pt &r = b[j], &s = b[(j + 1) % m];
        bl[j] = {std::min(r.x, s.x), std::min(r.y, s.y)}; bh[j] = {std::max(r.x, s.x), std::max(r.y, s.y)};
        X0 = std::min(X0, bl[j].x); Y0 = std::min(Y0, bl[j].y); X1 = std::max(X1, bh[j].x); Y1 = std::max(Y1, bh[j].y);
    }
    for (size_t i = 0; i < n; i++) {
        const Pt &p = a[i], &q = a[(i + 1) % n];
        const double lx = std::min(p.x, q.x) - need, hx = std::max(p.x, q.x) + need, ly = std::min(p.y, q.y) - need, hy = std::max(p.y, q.y) + need;
        if (hx < X0 || lx > X1 || hy < Y0 || ly > Y1) continue;
        for (size_t j = 0; j < m; j++)
            if (!(bh[j].x < lx || bl[j].x > hx || bh[j].y < ly || bl[j].y > hy) && segSegDist(p, q, b[j], b[(j + 1) % m]) < need) return true;
    }
    return false;
}

// Loại bỏ mảnh vi phạm (khe < GAP hoặc ra ngoài tấm vải); trả về số mảnh bị loại.
inline int dropViolations(const Instance& in, std::vector<Item>& v, double need = GAP + 1e-7) {
    std::vector<char> bad(v.size(), 0);
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].x0 < 0 || v[i].y0 < 0 || v[i].x1 > in.L || v[i].y1 > in.W) bad[i] = 1;
    std::vector<size_t> ord(v.size());
    for (size_t i = 0; i < ord.size(); i++) ord[i] = i;
    std::sort(ord.begin(), ord.end(), [&](size_t a, size_t b) { return v[a].x0 < v[b].x0; });
    for (size_t ai = 0; ai < ord.size(); ai++) {
        size_t a = ord[ai];
        for (size_t bi = ai + 1; bi < ord.size(); bi++) {
            size_t b = ord[bi];
            if (v[b].x0 > v[a].x1 + need) break;
            if (bad[a] || bad[b] || v[b].y0 > v[a].y1 + need || v[a].y0 > v[b].y1 + need) continue;
            const bool circ = in.sh[v[a].type].radius > 0 || in.sh[v[b].type].radius > 0;
            if (circ ? itemGap(in, v[a], v[b]) < need : polyCloser(v[a].q, v[b].q, need)) bad[std::max(a, b)] = 1;
        }
    }
    int k = 0;
    std::vector<Item> r;
    for (size_t i = 0; i < v.size(); i++) if (bad[i]) k++; else r.push_back(std::move(v[i]));
    v = std::move(r);
    return k;
}

inline int countSets(const Instance& in, const std::vector<Item>& v) {
    std::vector<int> c(in.sh.size(), 0);
    for (auto& it : v) c[it.type]++;
    int n = 1 << 30;
    for (size_t t = 0; t < in.sh.size(); t++) n = std::min(n, c[t] / in.sh[t].qty);
    return n;
}

// Cắt tấm vải [s, s+L) khỏi mẫu lặp vô hạn; chọn độ lệch s cho nhiều bộ nhất.
inline std::vector<Item> windowOf(const Instance& in, const PeriodicResult& r, int* nOut) {
    std::vector<Item> base;
    for (size_t i = 0; i < r.type.size(); i++) {
        base.push_back(makeItem(in, r.type[i], r.pose[i]));
        if (r.p2) base.push_back(makeItem(in, r.type[i], {r.P - r.pose[i].x, in.W - r.pose[i].y, r.pose[i].t + PI}));
    }
    std::vector<double> cand;
    for (auto& b : base) {
        // Điểm sự kiện (mảnh chạm mép đúng): dời 1e-6 mm vào phía trong để sai số làm tròn không loại oan mảnh.
        cand.push_back(std::fmod(std::fmod(b.x0 - 1e-6, r.P) + r.P, r.P));
        cand.push_back(std::fmod(std::fmod(b.x1 - in.L + 1e-6, r.P) + 2 * r.P, r.P));
    }
    for (int i = 0; i < 400; i++) cand.push_back(r.P * i / 400);
    int M = int(in.L / r.P) + 3, bestN = -1;
    double bestS = 0;
    std::vector<int> cnt(in.sh.size());
    for (double s : cand) {
        std::fill(cnt.begin(), cnt.end(), 0);
        for (auto& b : base)
            for (int m = -1; m <= M; m++) {
                double dx = m * r.P - s;
                if (b.x0 + dx >= 0 && b.x1 + dx <= in.L && b.y0 >= 0 && b.y1 <= in.W) cnt[b.type]++;
            }
        int n = 1 << 30;
        for (size_t t = 0; t < cnt.size(); t++) n = std::min(n, cnt[t] / in.sh[t].qty);
        if (n > bestN) { bestN = n; bestS = s; }
    }
    std::vector<Item> out;
    for (auto& b : base)
        for (int m = -1; m <= M; m++) {
            double dx = m * r.P - bestS;
            if (b.x0 + dx >= 0 && b.x1 + dx <= in.L && b.y0 >= 0 && b.y1 <= in.W) {
                Item it = makeItem(in, b.type, {b.pose.x + dx, b.pose.y, b.pose.t});
                out.push_back(std::move(it));
            }
        }
    *nOut = bestN;
    return out;
}

// Ghi kết quả: chỉ những bộ đủ mảnh. Trả về n.
// Ghi vào file tạm rồi đổi tên: bị dừng giữa chừng (hết giờ, sập) thì file kết quả vẫn là bản trọn vẹn gần nhất, không bao giờ bị cụt.
// Không tạo được file tạm (thư mục chỉ cho ghi đúng tên file kết quả) thì ghi thẳng.
inline int writeSolution(const Instance& in, const std::vector<Item>& v, const char* path) {
    int n = countSets(in, v);
    std::vector<int> used(in.sh.size(), 0);
    const std::string tmp = path ? std::string(path) + ".tmp" : std::string();
    FILE* f = path ? std::fopen(tmp.c_str(), "wb") : nullptr;
    const bool viaTmp = f != nullptr;
    if (!f && path) f = std::fopen(path, "wb");
    if (f) std::fputs("{\"placements\":[", f);
    bool first = true;
    for (auto& it : v) {
        const Shape& s = in.sh[it.type];
        int k = used[it.type]++;
        if (k >= n * s.qty) continue;  // mảnh thừa, không thuộc bộ đủ
        if (!f) continue;
        std::fprintf(f, "%s{\"set_id\":%d,\"piece_id\":\"%s\",", first ? "" : ",", k / s.qty, s.id.c_str());
        first = false;
        if (s.radius > 0) std::fprintf(f, "\"center\":[%.9f,%.9f]}", it.q[0].x, it.q[0].y);
        else {
            std::fputs("\"vertices\":[", f);
            for (size_t i = 0; i < it.q.size(); i++) std::fprintf(f, "%s[%.9f,%.9f]", i ? "," : "", it.q[i].x, it.q[i].y);
            std::fputs("]}", f);
        }
    }
    if (f) { std::fputs("]}\n", f); std::fclose(f); }
    if (f && viaTmp) {
        std::error_code ec;
        std::filesystem::rename(tmp, path, ec);
        if (ec) { std::filesystem::remove(path, ec); std::filesystem::rename(tmp, path, ec); }
    }
    return n;
}
