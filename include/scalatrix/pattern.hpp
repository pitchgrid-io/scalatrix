#ifndef SCALATRIX_PATTERN_HPP
#define SCALATRIX_PATTERN_HPP

#include "scalatrix/affine_transform.hpp"
#include "scalatrix/scale.hpp"

#include <vector>

namespace scalatrix {

class MOS;

// The library has three levels. Each adds one piece of data to the level
// below and derives its structure from it.
//
//   Strip    a pitch form and a band of the lattice. No equave, no generator.
//   Pattern  the band is parallel to a lattice vector, the equave. Integers
//            only: a MOS, how often it repeats, and how the lattice refines it.
//   EdoMos   the pitch form is integer valued: an EDO. See edo.hpp.
//
// Lattice coordinates at the Pattern level are (generator, period): the
// node (i, j) is i lattice generators plus j periods. They do not change
// with the MOS, the mode or the tuning.

// ── Level 0 ──────────────────────────────────────────────────────────

// x is the pitch (log2 of the frequency ratio), y the strip coordinate.
// The notes are the lattice nodes with 0 <= y < 1, ordered by x.
struct Strip {
    AffineTransform A;

    bool contains(Vector2i v) const;
    double pitch(Vector2i v) const;
    // The two lattice vectors of the three-gap theorem: every step along
    // the strip is r, s or r + s.
    std::pair<Vector2i, Vector2i> steps() const;
    // The N nodes around the origin, in pitch order; the origin is at root.
    // root is brought into 0 … N-1 and N to at most kMaxWalk. Nothing for
    // N < 1 or a band no walk can follow (not finite, or of no width).
    static constexpr int kMaxWalk = 1 << 20;
    std::vector<Vector2i> walk(int N, int root) const;
    Scale scale(double base_freq, int N, int root) const;
};

// ── Level 1 ──────────────────────────────────────────────────────────

// Where a node sits in the scale: which equave and period, which scale
// degree in the period, and how many sharps (alter > 0) or flats it
// carries. ups is 0 at this level; EdoMos fills it.
struct Address {
    int equave = 0;
    int period = 0;    // 0 … periods-1
    int degree = 0;    // 0 … a+b-1, inside the period
    int alter = 0;
    int ups = 0;       // EDO steps above (below, if negative) the spelled note
    bool inScale = false;

    bool operator==(const Address& o) const {
        return equave == o.equave && period == o.period && degree == o.degree
            && alter == o.alter && ups == o.ups && inScale == o.inScale;
    }
};

// Log2 size of the equave, and the lattice generator as a fraction of
// the period.
struct Tuning {
    double equave = 1.0;
    double generator = 0.5;
};

struct Pattern {
    // The scale: a steps along the first axis and b along the second per
    // period, coprime. Read these, build with make().
    int a = 1, b = 1;
    int periods = 1;       // periods per equave. LsLsLsLs is {1, 1, periods 4}
    int mode = 0;          // scale generators below the root, 0 … a+b-1
    // The lattice may be finer than the scale's own. Its generator h is
    // (g + shift·P) / division, with g the scale generator and P the
    // period. division 1, shift 0 is the scale's own lattice.
    int division = 1;
    int shift = 0;
    bool largeIsA = true;  // which axis carries the large step
    int ga = 1, gb = 0;    // the scale generator: ga a-steps and gb b-steps

    // a and b need not be coprime: their gcd goes into periods. Each of a,
    // b, periods and division is brought into 1 … kMaxCount.
    static constexpr int kMaxCount = 1 << 15;
    static Pattern make(int a, int b, int mode = 0, int periods = 1,
                        int division = 1, int shift = 0, bool largeIsA = true);
    // The MOS the generator g (fraction of the period, of the scale
    // generator) has at this depth of the Stern-Brocot tree. Same walk as
    // MOS::fromG, which stops here once the scale has kMaxCount notes.
    static Pattern fromGenerator(double g, int depth, int mode = 0, int periods = 1);
    static Pattern fromMOS(const MOS& mos);

    int notesPerPeriod() const { return a + b; }
    int notesPerEquave() const { return (a + b) * periods; }
    // The mode whose notes carry no accidental.
    int neutralMode() const;

    Vector2i generator() const { return {1, 0}; }
    Vector2i period() const { return {0, 1}; }
    Vector2i equave() const { return {0, periods}; }
    Vector2i scaleGenerator() const { return {division, -shift}; }
    Vector2i largeStep() const;
    Vector2i smallStep() const;
    Vector2i chroma() const;   // large step minus small step: one sharp

    // A node of the scale's own lattice has a generator count divisible
    // by division. Only those have step coordinates and an address of
    // their own; a node between two rows answers toSteps, toScaleLattice
    // and address as the row below it.
    bool onScaleLattice(Vector2i node) const;
    bool inScale(Vector2i node) const;
    // Step coordinates: (a-steps, b-steps) from the root, as MOS uses.
    Vector2i toSteps(Vector2i node) const;
    Vector2i fromSteps(Vector2i steps) const;
    // Scale generators and periods of a scale-lattice node.
    Vector2i toScaleLattice(Vector2i node) const;

    Address address(Vector2i node) const;
    // Inverse of address for ups == 0.
    Vector2i node(const Address& address) const;

    // The band of the scale. With division > 1 it also holds the lattice
    // nodes between two scale generators: division shifted copies of the
    // scale, of which inScale() names the scale itself.
    Strip strip(const Tuning& tuning) const;
    // A band of `classes` consecutive lattice generators per period, the
    // lowest `below` generators under the root.
    Strip strip(const Tuning& tuning, int classes, int below) const;
};

} // namespace scalatrix

#endif // SCALATRIX_PATTERN_HPP
