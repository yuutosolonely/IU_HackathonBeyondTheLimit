"""Checker nội bộ, bám theo mô tả trong đề (không phải checker chính thức của BTC).

Dùng:  python tools/checker.py input.json output.json
Trả về n, WA và danh sách vi phạm. Có vi phạm hình học => cả bài bị coi là không hợp lệ (n = 0).
"""
import json, math, sys
from collections import Counter, defaultdict

from shapely import STRtree, distance, prepare
from shapely.geometry import Point, Polygon

EPS = 1e-6
GAP = 1.0


def fit_error(P, Q):
    """Sai lệch lớn nhất của Q so với bản xoay + dời (không lật) khớp nhất của P."""
    p = [complex(*v) for v in P]; q = [complex(*v) for v in Q]
    mp = sum(p) / len(p); mq = sum(q) / len(q)
    s = sum((b - mq) * (a - mp).conjugate() for a, b in zip(p, q))
    if abs(s) == 0:
        return math.inf
    r = s / abs(s)
    return max(abs((b - mq) - r * (a - mp)) for a, b in zip(p, q))


def set_area(inst):
    a = 0.0
    for p in inst["pieces"]:
        a += p["quantity"] * (math.pi * p["radius"] ** 2 if "radius" in p else Polygon(p["vertices"]).area)
    return a


def check(inst, sol):
    L, W = inst["L"], inst["W"]
    types = {p["id"]: p for p in inst["pieces"]}
    err, shapes, rads, tags = [], [], [], []
    sets = defaultdict(Counter)
    for k, pl in enumerate(sol["placements"]):
        pid = pl["piece_id"]; tag = f"#{k} set {pl['set_id']} {pid}"
        t = types.get(pid)
        if t is None:
            err.append(f"{tag}: piece_id lạ"); continue
        if "radius" in t:
            (x, y), r = pl["center"], t["radius"]
            box = (x - r, y - r, x + r, y + r); shp = Point(x, y)
        else:
            V, r = pl["vertices"], 0.0
            if len(V) != len(t["vertices"]):
                err.append(f"{tag}: sai số đỉnh"); continue
            e = fit_error(t["vertices"], V)
            if e > EPS:
                err.append(f"{tag}: không phải phép xoay + dời (lệch {e:.2e})")
            xs = [v[0] for v in V]; ys = [v[1] for v in V]
            box = (min(xs), min(ys), max(xs), max(ys)); shp = Polygon(V)
        if box[0] < -EPS or box[1] < -EPS or box[2] > L + EPS or box[3] > W + EPS:
            err.append(f"{tag}: ra ngoài tấm vải {box}")
        sets[pl["set_id"]][pid] += 1
        shapes.append(shp); rads.append(r); tags.append(tag)
    min_gap = math.inf
    if shapes:
        tree = STRtree(shapes); rmax = max(rads)
        for i, s in enumerate(shapes):
            prepare(s)
            for j in tree.query(s, predicate="dwithin", distance=GAP + 0.5 + rads[i] + rmax):
                if j <= i:
                    continue
                d = distance(s, shapes[j]) - rads[i] - rads[j]
                min_gap = min(min_gap, d)
                if d < GAP - EPS:
                    err.append(f"{tags[i]} & {tags[j]}: khe {d:.6f} mm")
    need = Counter({p["id"]: p["quantity"] for p in inst["pieces"]})
    full = [s for s, c in sets.items() if c == need]
    for s, c in sets.items():
        if c != need:
            err.append(f"set {s}: thiếu/thừa mảnh")
    n = 0 if err else len(full)
    return {"n": n, "WA": L * W - n * set_area(inst), "valid": not err, "min_gap": min_gap, "errors": err}


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    inst, sol = (json.load(open(a, encoding="utf-8")) for a in sys.argv[1:3])
    r = check(inst, sol)
    ub = int(inst["L"] * inst["W"] // set_area(inst))
    print(f"valid={r['valid']} n={r['n']} (cận trên diện tích {ub}) WA={r['WA']:.2f} "
          f"dùng vải={r['n'] * set_area(inst) / (inst['L'] * inst['W']):.2%} khe nhỏ nhất={r['min_gap']:.6f}")
    for e in r["errors"][:20]:
        print("  -", e)
    sys.exit(0 if r["valid"] else 1)
