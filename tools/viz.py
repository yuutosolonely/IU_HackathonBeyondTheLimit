"""Vẽ sơ đồ cắt ra SVG (và PNG nếu có matplotlib).

Dùng:  python tools/viz.py input.json output.json out.svg [out.png]
- Trục y của đề hướng lên, SVG hướng xuống nên đảo y khi vẽ.
- Mỗi loại mảnh một màu (chưa tô theo bộ set_id).
"""
import colorsys
import json
import sys


def colors(n):
    return ["#%02x%02x%02x" % tuple(int(255 * c) for c in colorsys.hsv_to_rgb(i / max(n, 1), 0.45, 0.92)) for i in range(n)]


def build(inst, sol):
    L, W = inst["L"], inst["W"]
    ids = [p["id"] for p in inst["pieces"]]
    col = dict(zip(ids, colors(len(ids))))
    return L, W, col, sol["placements"]


def write_svg(inst, sol, path):
    L, W, col, pl = build(inst, sol)
    types = {p["id"]: p for p in inst["pieces"]}
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {L} {W}" width="{L // 4}" height="{W // 4}">',
           f'<rect width="{L}" height="{W}" fill="white" stroke="black" stroke-width="3"/>']
    for p in pl:
        c = col[p["piece_id"]]
        if "center" in p:
            x, y = p["center"]
            out.append(f'<circle cx="{x:.3f}" cy="{W - y:.3f}" r="{types[p["piece_id"]]["radius"]}" fill="{c}" stroke="#333" stroke-width="0.8"/>')
        else:
            pts = " ".join(f"{x:.3f},{W - y:.3f}" for x, y in p["vertices"])
            out.append(f'<polygon points="{pts}" fill="{c}" stroke="#333" stroke-width="0.8"/>')
    out.append("</svg>")
    open(path, "w", encoding="utf-8").write("\n".join(out))


def write_png(inst, sol, path):
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    from matplotlib.patches import Circle, Polygon
    L, W, col, pl = build(inst, sol)
    types = {p["id"]: p for p in inst["pieces"]}
    fig, ax = plt.subplots(figsize=(16, 4.2), dpi=110)
    for p in pl:
        c = col[p["piece_id"]]
        if "center" in p:
            ax.add_patch(Circle(p["center"], types[p["piece_id"]]["radius"], fc=c, ec="#333", lw=0.4))
        else:
            ax.add_patch(Polygon(p["vertices"], closed=True, fc=c, ec="#333", lw=0.4))
    ax.set_xlim(0, L); ax.set_ylim(0, W); ax.set_aspect("equal")
    n = len({p["set_id"] for p in pl})
    ax.set_title(f"{n} bộ, {len(pl)} mảnh trên tấm {L}x{W} mm")
    fig.tight_layout(); fig.savefig(path); plt.close(fig)


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    inst, sol = (json.load(open(a, encoding="utf-8")) for a in sys.argv[1:3])
    write_svg(inst, sol, sys.argv[3])
    if len(sys.argv) > 4:
        write_png(inst, sol, sys.argv[4])
    print("đã ghi", sys.argv[3], *(sys.argv[4:5]))
