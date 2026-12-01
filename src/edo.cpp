#include "scalatrix/edo.hpp"

#include <algorithm>
#include <cstdlib>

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

struct Cost {
    int signs, largest, arrows;
    bool operator<(const Cost& o) const {
        if (signs != o.signs) return signs < o.signs;
        if (largest != o.largest) return largest < o.largest;
        return arrows < o.arrows;
    }
    bool operator==(const Cost& o) const {
        return signs == o.signs && largest == o.largest && arrows == o.arrows;
    }
};

Cost costOf(const Address& a) {
    const int alter = std::abs(a.alter);
    const int ups = std::abs(a.ups);
    return {alter + ups, std::max(alter, ups), ups};
}

int pathDepth(int a, int b) {
    int depth = 0;
    while (a > 1 || b > 1) {
        if (a > b) a -= b;
        else       b -= a;
        ++depth;
    }
    return depth;
}

// L:s as a sort key; collapsed last.
bool ratioLess(const EdoMos& x, const EdoMos& y) {
    if (x.s == 0 || y.s == 0) return y.s == 0 && x.s != 0;
    return x.L * y.s < y.L * x.s;
}

} // namespace

EdoMos EdoMos::make(int N, int nL, int ns, int L, int s, int mode) {
    EdoMos out;
    if (N < 1 || N > kMaxEdo || nL <= 0 || ns <= 0 || L <= 0 || s < 0 || L < s
        || nL > Pattern::kMaxCount || ns > Pattern::kMaxCount || L > kMaxEdo
        || static_cast<long long>(nL) * L + static_cast<long long>(ns) * s != N)
        return out;
    out.N = N;
    out.nL = nL;
    out.ns = ns;
    out.L = L;
    out.s = s;
    out.kind = s == 0 ? Collapsed : (L == s ? Equalized : Regular);

    const int r = gcdInt(nL, ns);
    const int k = gcdInt(L, s);
    const int p0 = N / (r * k);          // the period in steps of the home EDO

    // The scale's own lattice in both orientations: large steps on the
    // first axis, or on the second. Their generators are g and P - g.
    Pattern onFirst = Pattern::make(nL / r, ns / r, 0, r, 1, 0, true);
    Pattern onSecond = Pattern::make(ns / r, nL / r, 0, r, 1, 0, false);
    const int gFirst = onFirst.ga * (L / k) + onFirst.gb * (s / k);
    const int gSecond = onSecond.ga * (s / k) + onSecond.gb * (L / k);
    // The bright generator is the one above half a period.
    const bool useSecond = 2 * gSecond > p0 && !(2 * gFirst > p0);
    Pattern p = useSecond ? onSecond : onFirst;
    const int g0 = useSecond ? gSecond : gFirst;

    int m = 0;
    while (m < k && gcdInt(g0 + m * p0, k) != 1)
        ++m;
    if (m == k)
        return out;   // cannot happen: g0 and p0 are coprime

    p.division = k;
    p.shift = m;
    if (mode >= p.a + p.b)
        return out;   // a mode is 0 … notes per period - 1
    p.mode = mode < 0 ? p.neutralMode() : mode;
    out.pattern = p;
    out.depth = pathDepth(p.a, p.b);
    out.periodSteps = k * p0;
    out.generatorSteps = g0 + m * p0;
    out.valid = true;
    return out;
}

Tuning EdoMos::tuning(double equave) const {
    Tuning t;
    t.equave = equave;
    if (valid)
        t.generator = static_cast<double>(generatorSteps) / periodSteps;
    return t;
}

int EdoMos::pitch(Vector2i node) const {
    return node.x * generatorSteps + node.y * periodSteps;
}

int EdoMos::pitchClass(Vector2i node) const {
    if (!valid) return 0;
    return floorMod(pitch(node), N);
}

Vector2i EdoMos::comma() const {
    return {periodSteps, -generatorSteps};
}

Vector2i EdoMos::up() const {
    if (!valid) return {0, 0};
    const int p = periodSteps;
    int i = 0;
    while (i < p && floorMod(i * generatorSteps, p) != floorMod(1, p))
        ++i;
    if (2 * i > p)
        i -= p;
    return {i, (1 - i * generatorSteps) / p};
}

std::vector<Address> EdoMos::spellings(Vector2i node) const {
    std::vector<Address> best;
    if (!valid) return best;
    const Vector2i u = up();
    Cost bestCost {0, 0, 0};
    // By growing number of arrows. A spelling has at least as many signs
    // as arrows, so the search ends once the arrows alone exceed the best.
    for (int arrows = 0; best.empty() || arrows <= bestCost.signs; ++arrows) {
        for (int sign = 1; sign >= -1; sign -= 2) {
            if (arrows == 0 && sign < 0) continue;
            const int ups = sign * arrows;
            const Vector2i base(node.x - ups * u.x, node.y - ups * u.y);
            if (!pattern.onScaleLattice(base))
                continue;
            Address a = pattern.address(base);
            a.ups = ups;
            a.inScale = a.inScale && ups == 0;
            const Cost c = costOf(a);
            if (best.empty() || c < bestCost) {
                best.clear();
                bestCost = c;
            }
            if (c == bestCost)
                best.push_back(a);
        }
    }
    // Among equal costs: first the spellings whose letter lies below the
    // node in pitch, then the nearer letter, then the fewer arrows.
    const int sharp = sharpSteps();
    std::sort(best.begin(), best.end(), [sharp](const Address& x, const Address& y) {
        const int dx = x.alter * sharp + x.ups, dy = y.alter * sharp + y.ups;
        if ((dx >= 0) != (dy >= 0)) return dx >= 0;
        if (std::abs(dx) != std::abs(dy)) return std::abs(dx) < std::abs(dy);
        if (std::abs(x.ups) != std::abs(y.ups)) return std::abs(x.ups) < std::abs(y.ups);
        return x.alter > y.alter;
    });
    return best;
}

Address EdoMos::address(Vector2i node) const {
    const std::vector<Address> all = spellings(node);
    return all.empty() ? Address() : all.front();
}

Vector2i EdoMos::node(const Address& address) const {
    Address base = address;
    base.ups = 0;
    const Vector2i b = pattern.node(base);
    const Vector2i u = up();
    return {b.x + address.ups * u.x, b.y + address.ups * u.y};
}

std::string EdoMos::label(const Address& address, bool letters) const {
    std::string out;
    // At most kMaxSigns of a sign: an address from elsewhere cannot ask
    // for a string of any length.
    const auto signs = [](int count) { return count > kMaxSigns ? kMaxSigns : count; };
    for (int i = 0; i < signs(address.ups); ++i) out += "^";
    for (int i = 0; i < signs(-address.ups); ++i) out += "v";
    const int n = pattern.notesPerEquave();
    const int degree = address.period * pattern.notesPerPeriod() + address.degree;
    if (letters && n >= 3 && n <= 26)
        out += std::string(1, static_cast<char>('A' + (degree + 2) % n));
    else
        out += std::to_string(degree + 1);
    for (int i = 0; i < signs(address.alter); ++i) out += "\xe2\x99\xaf";    // ♯
    for (int i = 0; i < signs(-address.alter); ++i) out += "\xe2\x99\xad";   // ♭
    return out;
}

std::vector<int> EdoMos::scalePitches() const {
    std::vector<int> out;
    if (!valid) return out;
    const int n0 = pattern.notesPerPeriod();
    for (int period = 0; period < pattern.periods; ++period) {
        for (int degree = 0; degree < n0; ++degree) {
            // The scale note of this degree in the current mode.
            const int c = floorMod(-pattern.a * degree + pattern.mode, n0) - pattern.mode;
            const int q = (degree - c * (pattern.ga + pattern.gb)) / n0 + period;
            out.push_back(pitch({pattern.division * c, q - pattern.shift * c}));
        }
    }
    return out;
}

Group EdoMos::group(int pitchClass) const {
    Group out;
    if (!valid) return out;
    const int n0 = pattern.notesPerPeriod();
    const int x = floorMod(pitchClass, periodSteps);
    const std::vector<int> pitches = scalePitches();   // the first n0 are period 0
    // The EDO steps the scale takes: fewer than its notes when s is 0.
    for (int degree = 0; degree < n0; ++degree) {
        const int next = degree + 1 < n0 ? pitches[static_cast<size_t>(degree + 1)] : periodSteps;
        if (next != pitches[static_cast<size_t>(degree)])
            out.size += pattern.periods;
    }
    for (int degree = 0; degree < n0; ++degree) {
        const int low = pitches[static_cast<size_t>(degree)];
        const int high = degree + 1 < n0 ? pitches[static_cast<size_t>(degree + 1)] : periodSteps;
        if (x == low)
            return out;
        if (x > low && x < high) {
            // The size cannot tell the kinds apart when L == s: ask the
            // lattice. A step along the first axis adds b scale
            // generators, one along the second takes a away.
            const int c0 = floorMod(-pattern.a * degree + pattern.mode, n0) - pattern.mode;
            const int c1 = floorMod(-pattern.a * ((degree + 1) % n0) + pattern.mode, n0) - pattern.mode;
            const bool alongA = c1 - c0 == pattern.b;
            const bool isLarge = alongA == pattern.largeIsA;
            out.kind = isLarge ? Group::InLarge : Group::InSmall;
            out.offset = x - low;
            out.size = (isLarge ? nL : ns);
            return out;
        }
    }
    return out;
}

Strip EdoMos::fullStrip(int below, double equave) const {
    if (!valid) return Strip{};
    return pattern.strip(tuning(equave), periodSteps, below);
}

std::vector<EdoMos> mosInEdo(int N, int maxNotes, int maxDepth) {
    std::vector<EdoMos> out;
    if (N < 1 || N > EdoMos::kMaxListEdo) return out;
    if (maxNotes > Pattern::kMaxCount) maxNotes = Pattern::kMaxCount;
    for (int n = 2; n <= maxNotes; ++n) {
        for (int nL = 1; nL < n; ++nL) {
            const int ns = n - nL;
            for (int s = 0; ns * s < N; ++s) {
                const int rest = N - ns * s;
                if (rest % nL != 0) continue;
                const int L = rest / nL;
                if (L < s) continue;
                EdoMos e = EdoMos::make(N, nL, ns, L, s);
                if (e.valid && e.depth <= maxDepth)
                    out.push_back(e);
            }
        }
    }
    std::stable_sort(out.begin(), out.end(), [](const EdoMos& x, const EdoMos& y) {
        if (x.nL != y.nL) return x.nL > y.nL;
        if (x.ns != y.ns) return x.ns < y.ns;
        return ratioLess(x, y);
    });
    return out;
}

std::vector<EdoMos> edosForMos(int nL, int ns, int minEdo, int maxEdo, int maxDepth) {
    std::vector<EdoMos> out;
    if (nL <= 0 || ns <= 0 || nL > Pattern::kMaxCount || ns > Pattern::kMaxCount) return out;
    if (maxEdo > EdoMos::kMaxListEdo) maxEdo = EdoMos::kMaxListEdo;
    for (int L = 1; nL * L <= maxEdo; ++L) {
        for (int s = 0; s <= L; ++s) {
            const int N = nL * L + ns * s;
            if (N < minEdo || N > maxEdo) continue;
            EdoMos e = EdoMos::make(N, nL, ns, L, s);
            if (e.valid && e.depth <= maxDepth)
                out.push_back(e);
        }
    }
    std::stable_sort(out.begin(), out.end(), [](const EdoMos& x, const EdoMos& y) {
        if (x.N != y.N) return x.N < y.N;
        return ratioLess(x, y);
    });
    return out;
}

} // namespace scalatrix
