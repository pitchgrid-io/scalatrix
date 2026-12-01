#include "scalatrix/pattern.hpp"
#include "scalatrix/lattice.hpp"
#include "scalatrix/mos.hpp"

#include <cassert>
#include <cmath>

namespace scalatrix {

namespace {

int gcdInt(int x, int y) {
    if (x < 0) x = -x;
    if (y < 0) y = -y;
    while (y != 0) {
        const int t = x % y;
        x = y;
        y = t;
    }
    return x;
}

int floorDiv(int x, int m) {
    int q = x / m;
    if ((x % m != 0) && ((x < 0) != (m < 0))) --q;
    return q;
}

int floorMod(int x, int m) { return x - floorDiv(x, m) * m; }

// The scale generator in step coordinates: what the Stern-Brocot walk
// from (1, 1) to (a, b) makes of (1, 0). It is the one solution of
// ga·b - gb·a = 1 with 1 <= ga <= a, so no path has to be stored.
void scaleGeneratorSteps(int a, int b, int& ga, int& gb) {
    ga = 1;
    while (ga < a && (ga * b - 1) % a != 0)
        ++ga;
    gb = (ga * b - 1) / a;
}

} // namespace

// ── Strip ────────────────────────────────────────────────────────────

namespace {

// A band a walk can follow: finite numbers and a map that can be inverted.
bool usable(const AffineTransform& A) {
    const double values[] = {A.a, A.b, A.c, A.d, A.tx, A.ty};
    for (const double v : values)
        if (!std::isfinite(v)) return false;
    return std::abs(A.a * A.d - A.b * A.c) > 1e-7;
}

} // namespace

bool Strip::contains(Vector2i v) const {
    const double y = (A * v).y;
    return y >= 0.0 && y < 1.0;
}

double Strip::pitch(Vector2i v) const {
    return (A * v).x;
}

std::pair<Vector2i, Vector2i> Strip::steps() const {
    if (!usable(A)) return {};
    AffineTransform M(A);
    M.tx = 0;
    M.ty = 0;
    return findClosestWithinStrip(M);
}

std::vector<Vector2i> Strip::walk(int N, int root) const {
    if (N < 1 || !usable(A)) return {};
    if (N > kMaxWalk) N = kMaxWalk;
    if (root < 0) root = 0;
    if (root > N - 1) root = N - 1;
    return Scale::naturalCoordsFromAffine(A, N, root);
}

Scale Strip::scale(double base_freq, int N, int root) const {
    if (N < 1 || !usable(A)) return Scale(base_freq, 0, 0);
    if (N > kMaxWalk) N = kMaxWalk;
    if (root < 0) root = 0;
    if (root > N - 1) root = N - 1;
    return Scale::fromAffine(A, base_freq, N, root);
}

// ── Pattern ──────────────────────────────────────────────────────────

Pattern Pattern::make(int a, int b, int mode, int periods, int division, int shift, bool largeIsA) {
    // Bad input still gives a pattern that divides by nothing and whose
    // products fit an int: every count is brought into 1 … kMaxCount.
    const auto count = [](int v) { return v < 1 ? 1 : (v > kMaxCount ? kMaxCount : v); };
    a = count(a);
    b = count(b);
    periods = count(periods);
    division = count(division);
    Pattern p;
    const int r = gcdInt(a, b);
    p.a = a / r;
    p.b = b / r;
    p.periods = periods * r;
    p.mode = mode;
    p.division = division;
    p.shift = shift;
    p.largeIsA = largeIsA;
    scaleGeneratorSteps(p.a, p.b, p.ga, p.gb);
    return p;
}

Pattern Pattern::fromGenerator(double g, int depth, int mode, int periods) {
    // MOS::adjustG, the walk and its nudge off the exact rationals.
    const double sg = g + (g < 0.5 ? 1e-6 : -1e-6);
    int a0 = 1, b0 = 1;
    double aLen = sg, bLen = 1.0 - sg;
    for (int i = 0; i < depth; ++i) {
        // No deeper than kMaxCount notes: the walk stops there.
        if (a0 + b0 > kMaxCount) break;
        if (aLen > bLen) { b0 += a0; aLen -= bLen; }
        else             { a0 += b0; bLen -= aLen; }
    }
    Pattern p = make(a0, b0, mode, periods);
    // Sizes of the two steps in periods, at the generator given. At an
    // exactly equalized generator they differ by rounding only; the nudge
    // of the walk decides then.
    double sizeA = p.b * g - p.gb;
    double sizeB = p.ga - p.a * g;
    const double difference = sizeA - sizeB;
    if (difference < 1e-9 && difference > -1e-9) {
        sizeA = p.b * sg - p.gb;
        sizeB = p.ga - p.a * sg;
    }
    p.largeIsA = sizeA > sizeB;
    return p;
}

Pattern Pattern::fromMOS(const MOS& mos) {
    return make(mos.a0, mos.b0, mos.mode, mos.repetitions, 1, 0, mos.structure_L_vec.x == 1);
}

int Pattern::neutralMode() const {
    return largeIsA ? 1 : a + b - 2;
}

Vector2i Pattern::largeStep() const { return fromSteps(largeIsA ? Vector2i(1, 0) : Vector2i(0, 1)); }
Vector2i Pattern::smallStep() const { return fromSteps(largeIsA ? Vector2i(0, 1) : Vector2i(1, 0)); }

Vector2i Pattern::chroma() const {
    const Vector2i l = largeStep();
    const Vector2i s = smallStep();
    return {l.x - s.x, l.y - s.y};
}

bool Pattern::onScaleLattice(Vector2i node) const {
    return floorMod(node.x, division) == 0;
}

Vector2i Pattern::toScaleLattice(Vector2i node) const {
    // A node between two rows of the scale's lattice answers as the row
    // below it.
    const int c = floorDiv(node.x, division);
    return {c, node.y + shift * c};
}

bool Pattern::inScale(Vector2i node) const {
    if (!onScaleLattice(node)) return false;
    const int d = node.x / division + mode;
    return d >= 0 && d < a + b;
}

Vector2i Pattern::toSteps(Vector2i node) const {
    const Vector2i cq = toScaleLattice(node);
    return {cq.x * ga + cq.y * a, cq.x * gb + cq.y * b};
}

Vector2i Pattern::fromSteps(Vector2i steps) const {
    const int c = steps.x * b - steps.y * a;
    const int q = ga * steps.y - gb * steps.x;
    return {division * c, q - shift * c};
}

Address Pattern::address(Vector2i node) const {
    const int n0 = a + b;
    const Vector2i cq = toScaleLattice(node);
    const int t = cq.x * (ga + gb) + cq.y * n0;   // scale steps above the root
    const int periodNr = floorDiv(t, n0);
    Address out;
    out.degree = floorMod(t, n0);
    out.equave = floorDiv(periodNr, periods);
    out.period = floorMod(periodNr, periods);
    out.alter = (largeIsA ? 1 : -1) * floorDiv(cq.x + neutralMode(), n0);
    out.ups = 0;
    out.inScale = onScaleLattice(node) && cq.x + mode >= 0 && cq.x + mode < n0;
    return out;
}

Vector2i Pattern::node(const Address& address) const {
    const int n0 = a + b;
    const int neutral = neutralMode();
    // (ga + gb)·a is -1 modulo n0, so the natural of a degree sits at
    // -a·degree generators, taken into the neutral mode's window.
    int c = floorMod(-a * address.degree + neutral, n0) - neutral;
    c += (largeIsA ? 1 : -1) * address.alter * n0;
    const int t = (address.equave * periods + address.period) * n0 + address.degree;
    const int q = (t - c * (ga + gb)) / n0;
    return {division * c, q - shift * c};
}

Strip Pattern::strip(const Tuning& tuning) const {
    // One row per lattice generator, division rows per scale generator.
    // Every row has its centre inside the band, so no node sits on its edge.
    return strip(tuning, division * (a + b), division * mode);
}

Strip Pattern::strip(const Tuning& tuning, int classes, int below) const {
    const double periodSize = tuning.equave / periods;
    Strip s;
    s.A = AffineTransform(tuning.generator * periodSize, periodSize,
                          1.0 / classes, 0.0,
                          0.0, (below + 0.5) / classes);
    return s;
}

} // namespace scalatrix
