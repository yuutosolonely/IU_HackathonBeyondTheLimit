// Dùng:  solve input.json output.json [giây=90] [luồng=tự động, tối đa 4]
// Biến môi trường (chỉ để đo/thử, đều có tiền tố NESTX_): NESTX_FRAC (tỉ lệ thời gian cho giai đoạn A), NESTX_CFG="k:p2,..." (cấu hình từng luồng), NESTX_SLICE (giây mỗi lần khởi động lại).
// Luôn có sẵn một file kết quả hợp lệ: ghi danh sách rỗng ngay từ đầu, rồi ghi đè (nguyên tử) mỗi khi có bố cục tốt hơn.
// Nên sập/treo/bị dừng giữa chừng thì file vẫn là bản tốt nhất đã kiểm tra; luồng canh giờ tự thoát sau (giây + 15).
#include <cstdio>
#include <thread>
#include "finite.hpp"
#include "refine.hpp"

static std::string baseName(const std::string& p) { size_t k = p.find_last_of("/\\"); return k == std::string::npos ? p : p.substr(k + 1); }

// Quá hạn thì thoát hẳn; kết quả tốt nhất đã nằm sẵn trong file nên không mất gì.
static void startWatchdog(Clock::time_point t0, double hard) {
    std::thread([=] {
        while (since(t0) < hard) std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::fflush(stdout);
        std::_Exit(0);
    }).detach();
}

static int run(int argc, char** argv, bool& wrote) {
    auto t0 = Clock::now();
    Instance in = loadInstance(argv[1]);
    writeSolution(in, {}, argv[2]);  // bản rỗng hợp lệ (n = 0): chỗ dựa cuối cùng nếu mọi thứ sau đó hỏng
    wrote = true;
    const double sec = argc > 3 ? std::atof(argv[3]) : 90;
    startWatchdog(t0, sec + 15);
    int T = argc > 4 ? std::atoi(argv[4]) : int(std::min(4u, std::max(1u, std::thread::hardware_concurrency())));
    T = std::max(1, T);
    std::vector<std::pair<int, int>> cs;
    if (const char* c = std::getenv("NESTX_CFG")) {
        std::string cfg = c;
        for (size_t i = 0; i < cfg.size();) { int k = std::atoi(cfg.c_str() + i), p = cfg[cfg.find(':', i) + 1] - '0'; cs.push_back({k, p}); size_t e = cfg.find(',', i); i = e == std::string::npos ? cfg.size() : e + 1; }
        T = int(cs.size());
    } else
        for (int t = 0; t < T; t++) cs.push_back(t % 3 == 2 ? std::make_pair(1, 0) : std::make_pair(2, 1));  // phần lớn luồng dùng k=2 + bản xoay 180° (tốt nhất khi đo), 1 trên 3 luồng dùng k=1 cho đa dạng
    const double frac = envd("FRAC", 0.7);  // phần thời gian cho giai đoạn A; phần còn lại để lấp hai đầu
    std::vector<PeriodicResult> res(cs.size());  // mẫu mật độ cao nhất của từng luồng
    std::vector<std::thread> th;
    // Giai đoạn A hội tụ sau ~15–30 s, kết quả dao động theo hạt giống → khởi động lại vài lần, giữ tốt nhất.
    for (size_t i = 0; i < cs.size(); i++)
        th.emplace_back([&, i] {
            try {
                const double budget = sec * frac, slice = envd("SLICE", 10 + 5.0 * cs[i].first);
                const int ns = std::max(1, int(budget / slice + 0.5));
                for (int s = 0; s < ns; s++) {
                    PeriodicResult r = periodicSearch(in, cs[i].first, cs[i].second, budget * (s + 1) / ns, 1000 + 131 * s + i, nullptr, t0);
                    if (r.density > res[i].density) res[i] = std::move(r);
                }
            } catch (...) {}  // ngoại lệ ở luồng con sẽ làm cả chương trình sập: bỏ luồng này, các luồng khác vẫn chạy
        });
    for (auto& t : th) t.join();
    // Giai đoạn B: cắt cửa sổ từ mẫu tốt nhất của từng luồng, giữ cửa sổ có nhiều bộ nhất.
    std::vector<Item> best;
    int nWin = 0;
    double dBest = 0;
    std::string log;
    for (size_t i = 0; i < cs.size(); i++) {
        if (res[i].density <= 0) continue;
        int n0; auto items = windowOf(in, res[i], &n0);
        dropViolations(in, items);
        int n = countSets(in, items);
        char b[96]; std::snprintf(b, sizeof b, " k%d:p%d d=%.3f P=%.0f n=%d", cs[i].first, cs[i].second, res[i].density, res[i].P, n); log += b;
        dBest = std::max(dBest, res[i].density);
        if (n > nWin || best.empty()) { nWin = n; best = std::move(items); }
    }
    writeSolution(in, best, argv[2]);  // lưu sớm: giai đoạn C chỉ cải thiện thêm
    int tries = 0;
    // Thêm 1 bộ cần mật độ cao hơn mẫu tuần hoàn tốt nhất quá 0,5% thì gần như chắc chắn vô ích: dừng sớm, đỡ tốn giờ chạy.
    const bool futile = nWin > 0 && (nWin + 1) * in.setArea / (in.L * in.W) > dBest + 0.005;
    if (frac < 1 && !futile) best = improve(in, std::move(best), T, sec - 0.5, t0, 77, &tries, [&](const std::vector<Item>& v) { writeSolution(in, v, argv[2]); });
    int n = writeSolution(in, best, argv[2]);
    std::printf("%s n=%d ub=%d util=%.4f |%s | win=%d tries=%d%s | %.0fs\n", baseName(argv[1]).c_str(), n, int(in.L * in.W / in.setArea), n * in.setArea / (in.L * in.W), log.c_str(), nWin, tries, futile ? " futile" : "", since(t0));
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 3) { std::fprintf(stderr, "solve input.json output.json [giây] [luồng]\n"); return 2; }
    bool wrote = false;
    try { return run(argc, argv, wrote); }
    catch (const std::exception& e) { std::fprintf(stderr, "LỖI: %s\n", e.what()); }
    catch (...) { std::fprintf(stderr, "LỖI không rõ\n"); }
    if (!wrote) if (FILE* f = std::fopen(argv[2], "wb")) { std::fputs("{\"placements\":[]}\n", f); std::fclose(f); }
    return 0;
}
