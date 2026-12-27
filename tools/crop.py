"""crop.py out.png x0 y0 x1 y1 scale a.png b.png ...: the same region of each picture side by side, enlarged."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); import png
out, x0, y0, x1, y1, k = sys.argv[1], *map(int, sys.argv[2:7]); files = sys.argv[7:]
cw, ch = (x1 - x0) * k, (y1 - y0) * k; W = cw * len(files) + 4 * (len(files) - 1)
o = bytearray(W * ch * 3)
for i, f in enumerate(files):
    w, h, a = png.read(f)
    for y in range(ch):
        for x in range(cw):
            s = ((y0 + y // k) * w + x0 + x // k) * 3; d = (y * W + i * (cw + 4) + x) * 3; o[d:d + 3] = a[s:s + 3]
png.write(out, W, ch, bytes(o))
