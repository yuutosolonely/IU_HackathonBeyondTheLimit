// Giai đoạn C: thử thêm 1 bộ vào tấm hữu hạn bằng cách cho chồng tạm rồi gỡ (Gardeyn & cs. 2025), lặp đến khi hết giờ.
#pragma once
#include <atomic>
#include <functional>
#include <numeric>
#include <thread>
#include "finite.hpp"

// Cố đạt `target` bộ đủ, xuất phát từ bố cục hợp lệ `cur`. true nếu thành công (kết quả hợp lệ ở `out`).
inline bool tryTarget(const Instance& in, const std::vector<Item>& cur, int target, double deadline, uint64_t seed, const std::atomic<bool>* stop, Clock::time_point t0, std::vector<Item>& out) {
    Rng r(seed);
    int T = int(in.sh.size());
    std::vector<size_t> ord(cur.size());
    std::iota(ord.begin(), ord.end(), size_t(0));
    auto key = [&](const Item& it) { return std::min(it.x0, in.L - it.x1); };  // mảnh gần mép vải bị bỏ trước khi thừa
    std::sort(ord.begin(), ord.end(), [&](size_t a, size_t b) { return key(cur[a]) > key(cur[b]); });
    std::vector<int> cnt(T, 0), ty;
    std::vector<Pose> po;
    for (size_t k : ord) {
        const Item& it = cur[k];
        if (cnt[it.type] >= target * in.sh[it.type].qty) continue;
        cnt[it.type]++; ty.push_back(it.type); po.push_back(it.pose);
    }
    size_t kept = ty.size();
    std::vector<int> add;
    for (int t = 0; t < T; t++) for (int q = cnt[t]; q < target * in.sh[t].qty; q++) add.push_back(t);
    std::sort(add.begin(), add.end(), [&](int a, int b) { return in.sh[a].area > in.sh[b].area; });
    for (int t : add) { ty.push_back(t); po.push_back({r.u(0, in.L), r.u(0, in.W), r.u(0, 2 * PI)}); }
    Layout a;
    a.t0 = t0; a.deadline = deadline; a.stop = stop;
    a.init(in.sh, ty, po, in.W, in.L, false, false);
    a.nDiv = 250; a.nFoc = 8; a.winX = 1e18;
    for (size_t i = kept; i < ty.size() && !a.timeUp(); i++) { a.relocate(int(i), r); a.relocate(int(i), r); }
    a.nDiv = 40; a.nFoc = 24; a.winX = 900;
    if (!a.separate(3, 150, r)) return false;
    out.clear();
    for (int i = 0; i < a.N(); i++) out.push_back(makeItem(in, a.type[i], a.pose[i]));
    dropViolations(in, out);
    return countSets(in, out) >= target;
}

// Lặp đến hết giờ: mỗi vòng cho các luồng thử đạt n + 1 bộ từ bố cục hiện có; luồng đầu tiên thành công thì dừng các luồng còn lại.
// onBetter được gọi (trên luồng chính) với mỗi bố cục mới đã kiểm tra, để người gọi ghi ngay ra file.
inline std::vector<Item> improve(const Instance& in, std::vector<Item> cur, int threads, double deadline, Clock::time_point t0, uint64_t seed, int* tries,
                                 const std::function<void(const std::vector<Item>&)>& onBetter) {
    int n = countSets(in, cur);
    while (since(t0) < deadline - 0.5) {
        std::atomic<bool> stop{false};
        std::vector<std::vector<Item>> outs(threads);
        std::vector<char> ok(threads, 0);
        std::vector<std::thread> th;
        for (int k = 0; k < threads; k++)
            th.emplace_back([&, k] {
                try { if (tryTarget(in, cur, n + 1, deadline, seed + 7919 * k, &stop, t0, outs[k])) { ok[k] = 1; stop = true; } }
                catch (...) {}  // ngoại lệ ở luồng con sẽ làm cả chương trình sập: coi như lần thử thất bại
            });
        for (auto& t : th) t.join();
        seed += 104729;
        if (tries) (*tries)++;
        for (int k = 0; k < threads; k++)
            if (ok[k]) { cur = std::move(outs[k]); n = countSets(in, cur); if (onBetter) onBetter(cur); break; }
    }
    return cur;
}
