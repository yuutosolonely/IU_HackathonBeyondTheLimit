"""Sinh đề thử ngoài tập train, đúng định dạng đề (để kiểm tra các đường mã train không chạm tới).

  python tools/make_synth.py circles out.json      # có hình tròn lẫn đa giác lõm
  python tools/make_synth.py bigpoly out.json      # 30 loại, đa giác 256 đỉnh, tối đa 40 mảnh/bộ
  python tools/make_synth.py huge out.json         # bộ rất lớn: chỉ vừa 1–3 bộ trên tấm
"""
import json, math, random, sys


def star(nv, r0, r1, rnd):
    """Đa giác sao ngược chiều kim đồng hồ (đơn giản vì góc tăng dần quanh tâm), dịch về góc dương."""
    ang = sorted(rnd.uniform(0, 2 * math.pi) for _ in range(nv))
    pts = [[(r0 + (r1 - r0) * rnd.random() ** 2) * math.cos(a), (r0 + (r1 - r0) * rnd.random() ** 2) * math.sin(a)] for a in ang]
    mx = min(p[0] for p in pts); my = min(p[1] for p in pts)
    return [[round(p[0] - mx, 6), round(p[1] - my, 6)] for p in pts]


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    mode, out = sys.argv[1], sys.argv[2]
    rnd = random.Random(7)
    pieces = []
    if mode == "circles":
        for i in range(10):
            if i % 3 == 0:
                pieces.append({"id": f"piece{i}", "quantity": rnd.randint(1, 3), "radius": rnd.randint(15, 60)})
            else:
                pieces.append({"id": f"piece{i}", "quantity": rnd.randint(1, 3), "vertices": star(rnd.randint(8, 40), 40, 150, rnd)})
    elif mode == "bigpoly":  # 30 loại (giới hạn đề), 40 mảnh/bộ (giới hạn đề), mỗi đa giác 256 đỉnh (giới hạn đề)
        for i in range(30):
            pieces.append({"id": f"piece{i}", "quantity": 2 if i < 10 else 1, "vertices": star(256, 40, 100, rnd)})
    elif mode == "huge":
        for i in range(8):
            pieces.append({"id": f"piece{i}", "quantity": 1, "vertices": star(rnd.randint(20, 60), 150, 330, rnd)})
    json.dump({"L": 6000, "W": 1500, "pieces": pieces}, open(out, "w"))
    print(mode, "->", out, sum(p["quantity"] for p in pieces), "mảnh/bộ,", len(pieces), "loại")


main()
