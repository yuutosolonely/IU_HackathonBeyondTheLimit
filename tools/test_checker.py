"""Kiểm tra checker bằng các ca đúng/sai dựng tay:  python tools/test_checker.py"""
import copy, math, sys
from checker import check

sys.stdout.reconfigure(encoding="utf-8")
A = [[0, 0], [100, 0], [100, 50], [40, 50], [40, 20], [0, 20]]      # mảnh lõm
inst = {"L": 1000, "W": 500, "pieces": [{"id": "a", "quantity": 1, "vertices": A}, {"id": "c", "quantity": 1, "radius": 30}]}


def pose(V, t, x, y):
    c, s = math.cos(t), math.sin(t)
    return [[x + c * a - s * b, y + s * a + c * b] for a, b in V]


def sol(v, c, sid=0):
    return {"placements": [{"set_id": sid, "piece_id": "a", "vertices": v}, {"set_id": sid, "piece_id": "c", "center": c}]}


ok = sol(pose(A, 0, 0, 0), [131, 30])                                # chạm mép, khe đúng 1 mm
cases = [("chạm mép + khe đúng 1 mm", ok, 1), ("xoay tự do", sol(pose(A, 1.234, 300, 200), [600, 250]), 1),
         ("rỗng", {"placements": []}, 0), ("khe 0.999", sol(pose(A, 0, 0, 0), [130.999, 30]), 0),
         ("hình tròn ra ngoài", sol(pose(A, 0, 0, 0), [131, 29.9]), 0),
         ("lật gương", sol([[200 - x, y] for x, y in A], [400, 100]), 0),
         ("tròn lồng trong đa giác", sol(pose(A, 0, 300, 200), [370, 235]), 0),
         ("thiếu mảnh", {"placements": ok["placements"][:1]}, 0)]
bad = copy.deepcopy(ok); bad["placements"][0]["vertices"][2][0] += 1e-4
cases.append(("méo 1 đỉnh", bad, 0))
for name, s, n in cases:
    r = check(inst, s)
    assert r["n"] == n and (r["valid"] or n == 0), (name, r)
    print("ok ", name)
