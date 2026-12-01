#ifndef SCALATRIX_EDO_HPP
#define SCALATRIX_EDO_HPP

#include "scalatrix/pattern.hpp"

#include <string>
#include <vector>

namespace scalatrix {

// Level 2: a MOS in an EDO. The scale has nL large steps of L EDO steps
// and ns small steps of s EDO steps: N = nL·L + ns·s.
//
// The equation has two gcds.
//   gcd(nL, ns) = periods: the pattern repeats that often per equave.
//   gcd(L, s)   = division: the scale reaches only every division-th EDO
//                 step. The lattice is then refined so it reaches all of
//                 them: its generator is (g + shift·P) / division, with g
//                 the bright generator of the scale, P the period, and
//                 shift the smallest value >= 0 that works.
//
// Nodes are (generator, period) coordinates of that lattice, as in Pattern.

// Where an EDO step sits relative to the scale: on a scale note, or
// inside a large or a small step, `offset` EDO steps above the scale note
// below it. Steps with the same kind and offset form one group; `size` is
// how many EDO steps per equave the group has.
struct Group {
    enum Kind { OnScale, InLarge, InSmall };
    Kind kind = OnScale;
    int offset = 0;
    int size = 0;

    bool operator==(const Group& o) const { return kind == o.kind && offset == o.offset; }
    bool operator<(const Group& o) const { return kind != o.kind ? kind < o.kind : offset < o.offset; }
};

struct EdoMos {
    enum Kind { Regular, Equalized, Collapsed };   // L > s > 0, L == s, s == 0

    bool valid = false;
    int N = 0;
    int nL = 0, ns = 0;
    int L = 0, s = 0;
    Kind kind = Regular;
    int depth = 0;             // Stern-Brocot depth of the scale in one period
    Pattern pattern;           // periods, division, shift, mode, orientation
    int periodSteps = 0;       // the period in EDO steps
    int generatorSteps = 0;    // the lattice generator in EDO steps

    // mode < 0 takes the neutral mode, the one without accidentals; a
    // mode beyond the notes of a period is not valid, and neither is an
    // EDO above kMaxEdo. Check `valid`: the other members are only
    // meaningful then, and an EdoMos that is not valid answers every
    // question below with zeros and empty lists.
    static constexpr int kMaxEdo = 1 << 15;
    static constexpr int kMaxListEdo = 4096;   // mosInEdo, edosForMos
    static constexpr int kMaxSigns = 64;       // per sign in a label
    static EdoMos make(int N, int nL, int ns, int L, int s, int mode = -1);

    int periods() const { return pattern.periods; }
    int division() const { return pattern.division; }
    int shift() const { return pattern.shift; }
    int homeEdo() const { return N / pattern.division; }   // the EDO the scale itself lives in
    int sharpSteps() const { return L - s; }

    Tuning tuning(double equave = 1.0) const;
    int pitch(Vector2i node) const;        // EDO steps above the root
    int pitchClass(Vector2i node) const;   // 0 … N-1
    Vector2i comma() const;                // the lattice vector of pitch 0
    // The lattice vector of pitch one EDO step with the fewest generators.
    Vector2i up() const;

    // The spelling of a node: a node of the scale's own lattice plus or
    // minus ups. Among all such spellings the one with the fewest signs
    // (accidentals plus arrows), then the smallest largest count, then
    // the fewest arrows, then the one whose letter lies below the node.
    Address address(Vector2i node) const;
    // Every spelling that is equal to address() in the first three.
    std::vector<Address> spellings(Vector2i node) const;
    Vector2i node(const Address& address) const;
    // "^C♯", "v3♭": arrows, then the degree, then the accidentals. The
    // degree is a 1-based number, or with letters a letter of the first n,
    // C for degree 0; scales of fewer than 3 or more than 26 notes keep
    // numbers. At most kMaxSigns arrows and kMaxSigns accidentals.
    std::string label(const Address& address, bool letters) const;

    Group group(int pitchClass) const;
    // The EDO steps of the scale notes in one equave, from the root.
    std::vector<int> scalePitches() const;

    // The band that shows every EDO step once: N / periods lattice
    // generators per period, `below` of them under the root.
    Strip fullStrip(int below, double equave = 1.0) const;
};

// Every MOS in N-EDO with at most maxNotes notes per equave and a
// Stern-Brocot depth of at most maxDepth, in the neutral mode. Sorted by
// nL descending, ns ascending, then L:s ascending. Nothing for an N above
// EdoMos::kMaxListEdo.
std::vector<EdoMos> mosInEdo(int N, int maxNotes = 22, int maxDepth = 7);
// Every EDO in [minEdo, maxEdo] that holds nL large and ns small steps.
// Sorted by N, then L:s ascending. maxEdo is at most EdoMos::kMaxListEdo.
std::vector<EdoMos> edosForMos(int nL, int ns, int minEdo = 5, int maxEdo = 53, int maxDepth = 7);

} // namespace scalatrix

#endif // SCALATRIX_EDO_HPP
