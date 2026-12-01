"""The three levels of scalatrix: strip, pattern, EDO.

Diatonic in 24EDO is the 12EDO diatonic on the lattice of half a fifth.
Run after `pip install .` in the repository root.
"""
import scalatrix as sx

# Level 2: a MOS in an EDO. 5 large steps of 4 and 2 small steps of 2.
e = sx.EdoMos.make(24, 5, 2, 4, 2)
assert e.valid
print(f"{e.N}EDO {e.nL}L{e.ns}s {e.L}:{e.s}: periods {e.periods()}, "
      f"division {e.division()}, shift {e.shift()}, home EDO {e.homeEdo()}")

# Lattice nodes are (generator, period). The lattice generator is half a
# fifth: every second node is a note of the 12EDO lattice.
for i in range(-3, 4):
    node = sx.Vector2i(i, 0)
    address = e.address(node)
    print(f"  node ({i}, 0): step {e.pitchClass(node):2d}  {e.label(address, True)}")

# Where each EDO step sits relative to the scale.
groups = sorted({e.group(step) for step in range(e.N)})
print("groups:", [(g.kind.name, g.offset, g.size) for g in groups])

# Level 1: the pattern, in integers. LsLsLsLs is the pattern Ls four times.
p = sx.Pattern.make(4, 4)
print(f"4L4s: a {p.a}, b {p.b}, periods {p.periods}, notes per equave {p.notesPerEquave()}")

# Level 0: the strip of a pattern at a tuning, and the walk along it.
strip = p.strip(sx.Tuning(1.0, 0.6))
print("walk:", [(v.x, v.y) for v in strip.walk(9, 0)])

# The finder lists.
print("5L2s in:", [(m.N, m.L, m.s) for m in sx.edosForMos(5, 2, 5, 31)])
print("MOS scales in 12EDO:", len(sx.mosInEdo(12)))
