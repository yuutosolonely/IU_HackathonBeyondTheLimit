// Chạy mọi mảnh trong các file đầu vào qua bước tiền xử lý và kiểm tra tính đúng.
#include <cstdio>
#include <fstream>
#include <sstream>
#include "geometry.hpp"
#include "json.hpp"
int main(int c, char** v) {
    int n = 0, fb = 0, v0 = 0, v1 = 0; double a0 = 0, a1 = 0, as = 0, per = 0; size_t np = 0; double cov = 0;
    for (int f = 1; f < c; f++) {
        std::ifstream in(v[f]); std::stringstream ss; ss << in.rdbuf(); Json j = Json::parse(ss.str());
        for (auto& p : j["pieces"].arr) {
            Poly q; for (auto& t : p["vertices"].arr) q.push_back({t.arr[0].num, t.arr[1].num});
            Poly s = simplifyOut(q, 0.001 * polyArea(q)), o = offsetOut(s, 0.5);
            n++; v0 += q.size(); if (o.empty()) { fb++; printf("fallback %s %s\n", v[f], p["id"].str.c_str()); continue; }
            double m = 1e18; for (size_t i = 0; i < o.size(); i++) for (size_t k = 0; k < q.size(); k++) m = std::min(m, segSegDist(o[i], o[(i + 1) % o.size()], q[k], q[(k + 1) % q.size()]));
            if (m < 0.5 - 1e-6) printf("BAD offset %g %s %s\n", m, v[f], p["id"].str.c_str());
            v1 += o.size(); a0 += polyArea(q); as += polyArea(s); a1 += polyArea(o);
            for (size_t i = 0; i < q.size(); i++) per += dist(q[i], q[(i + 1) % q.size()]);
            auto ps = makePoles(o, 16); np += ps.size(); double t = 0; for (auto& x : ps) t += PI * x.r * x.r; cov += t / polyArea(o);
        }
    }
    printf("types %d fallback %d  verts %.1f -> %.1f  area +%.3f%% (simplify) +%.3f%% (offset, theory %.3f%%)  poles %.1f cover %.3f\n", n, fb, v0 / (double)n, v1 / (double)n,
           100 * (as / a0 - 1), 100 * (a1 / a0 - 1), 50 * per / a0, np / (double)n, cov / n);
}
