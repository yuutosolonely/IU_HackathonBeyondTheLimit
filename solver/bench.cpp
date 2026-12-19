// Đo độ kín của mẫu tuần hoàn: bench file.json k p2 giây seed [tỉ lệ góc vuông]
#include <cstdio>
#include <fstream>
#include <sstream>
#include "json.hpp"
#include "instance.hpp"
#include "periodic.hpp"
int main(int c, char** v) {
    Instance in = loadInstance(v[1]);
    auto t = Clock::now();
    PeriodicResult r = periodicSearch(in, atoi(v[2]), atoi(v[3]), atof(v[4]), atoi(v[5]), nullptr, t, c > 6 ? atof(v[6]) : 0.5);
    if (r.pose.empty()) { printf("không có mẫu khả thi (density=0) sau %.0fs\n", since(t)); return 0; }
    printf("gap=%.4f ", periodicMinGap(in, r));
    printf("%s k=%s p2=%s seed=%s pieces=%zu  P=%.1f density=%.4f  (A/LW=%.4f) evals=%.1fM in %.0fs\n", v[1] + std::string(v[1]).size() - 15, v[2], v[3], v[5], r.type.size(), r.P, r.density, in.setArea / (in.L * in.W), r.evals / 1e6, since(t));
}
