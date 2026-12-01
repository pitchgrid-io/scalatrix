// Pattern and Strip (pattern.hpp) against MOS and against the strip
// itself. MOS is the reference for single-period scales; for multi-period
// scales the reference is the membership the tuning affine gives.

#include "catch2/catch_test_macros.hpp"
#include "catch2/matchers/catch_matchers_floating_point.hpp"
#include "scalatrix/mos.hpp"
#include "scalatrix/pattern.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

using namespace scalatrix;
using Catch::Matchers::WithinAbs;

namespace {

struct Core { int a, b; };
const Core kCores[] = {{1, 1}, {2, 1}, {1, 2}, {3, 2}, {2, 3}, {5, 2}, {2, 5}, {3, 4}, {4, 3},
                       {5, 3}, {3, 5}, {7, 2}, {2, 7}, {5, 7}, {7, 5}, {4, 7}, {12, 7}, {7, 12}};

// A generator inside the range of the MOS (a, b), at fraction f of it.
double generatorFor(const Pattern& p, double f) {
    const double lo = static_cast<double>(p.gb) / p.b;
    const double hi = static_cast<double>(p.ga) / p.a;
    return lo + f * (hi - lo);
}

} // namespace

TEST_CASE("Pattern agrees with MOS and with the strip", "[pattern]") {
    int compared = 0;
    for (const Core& core : kCores) {
        for (int periods = 1; periods <= 3; ++periods) {
            for (double f : {0.2, 0.8}) {
                for (int mode = 0; mode < core.a + core.b; ++mode) {
                    const Pattern shape = Pattern::make(core.a, core.b, mode, periods);
                    const double g = generatorFor(shape, f);
                    MOS mos = MOS::fromParams(core.a, core.b, mode, 1.0, g, periods);
                    REQUIRE(mos.repetitions == periods);
                    const Pattern p = Pattern::fromMOS(mos);
                    REQUIRE(p.ga == mos.v_gen.x);
                    REQUIRE(p.gb == mos.v_gen.y);
                    REQUIRE(p.ga * p.b - p.gb * p.a == 1);
                    REQUIRE(p.notesPerEquave() == mos.n);
                    const Strip strip = p.strip(Tuning {1.0, g});

                    for (int x = -9; x <= 9; ++x) {
                        for (int y = -9; y <= 9; ++y) {
                            const Vector2i steps(x, y);
                            const Vector2i node = p.fromSteps(steps);
                            REQUIRE(p.toSteps(node) == steps);

                            const Vector2d truth = mos.impliedAffine * steps;
                            const Vector2d mine = strip.A * node;
                            REQUIRE_THAT(mine.x, WithinAbs(truth.x, 1e-9));
                            REQUIRE_THAT(mine.y, WithinAbs(truth.y, 1e-9));

                            const Address a = p.address(node);
                            const bool inStrip = truth.y >= 0.0 && truth.y < 1.0;
                            REQUIRE(a.inScale == inStrip);
                            REQUIRE(p.inScale(node) == inStrip);
                            REQUIRE(mos.nodeInScale(steps) == inStrip);
                            REQUIRE(a.period * p.notesPerPeriod() + a.degree == mos.nodeScaleDegree(steps));
                            REQUIRE(a.equave == mos.nodeEquaveNr(steps));
                            REQUIRE(a.alter == mos.nodeAccidental(steps));
                            REQUIRE(a.ups == 0);
                            REQUIRE(p.node(a) == node);
                            ++compared;
                        }
                    }
                }
            }
        }
    }
    // The sweep ran, and it saw both orientations of the large step.
    REQUIRE(compared > 100000);
}

TEST_CASE("Pattern: lattice vectors", "[pattern]") {
    const Pattern dia = Pattern::make(5, 2, 1);
    // Fifth and octave in (generator, period): the whole tone is two
    // fifths less an octave, the semitone three octaves less five fifths.
    CHECK(dia.largeStep() == Vector2i(2, -1));
    CHECK(dia.smallStep() == Vector2i(-5, 3));
    CHECK(dia.chroma() == Vector2i(7, -4));
    CHECK(dia.equave() == Vector2i(0, 1));
    CHECK(dia.neutralMode() == 1);

    // a and b with a common factor: it goes into periods.
    const Pattern four = Pattern::make(4, 4, 0);
    CHECK(four.a == 1);
    CHECK(four.b == 1);
    CHECK(four.periods == 4);
    CHECK(four.notesPerEquave() == 8);
    CHECK(four.equave() == Vector2i(0, 4));
}

TEST_CASE("Pattern: the scale generator of a long path", "[pattern]") {
    struct Pair { int a, b; };
    for (const Pair& c : {Pair {1, 66}, Pair {1, 100}, Pair {70, 1}, Pair {34, 55}, Pair {89, 55}, Pair {1, 30}, Pair {30, 1}}) {
        INFO(c.a << "," << c.b);
        const Pattern p = Pattern::make(c.a, c.b);
        REQUIRE(p.ga * p.b - p.gb * p.a == 1);
        REQUIRE(p.ga >= 1);
        REQUIRE(p.ga <= p.a);
        // The Stern-Brocot walk of MOS gives the same vector.
        const double g = generatorFor(p, 0.5);
        const MOS mos = MOS::fromParams(c.a, c.b, 0, 1.0, g);
        REQUIRE(p.ga == mos.v_gen.x);
        REQUIRE(p.gb == mos.v_gen.y);
    }
}

TEST_CASE("Pattern: a divided generator keeps the scale on its own lattice", "[pattern]") {
    // Diatonic on the lattice of half a fifth: the scale generator is two
    // lattice generators.
    for (int shift = 0; shift < 2; ++shift) {
        const Pattern fine = Pattern::make(5, 2, 1, 1, 2, shift);
        const Pattern coarse = Pattern::make(5, 2, 1);
        CHECK(fine.scaleGenerator() == Vector2i(2, -shift));
        int onLattice = 0;
        for (int i = -20; i <= 20; ++i) {
            for (int j = -6; j <= 6; ++j) {
                const Vector2i node(i, j);
                REQUIRE(fine.onScaleLattice(node) == (((i % 2) + 2) % 2 == 0));
                if (!fine.onScaleLattice(node)) {
                    REQUIRE_FALSE(fine.inScale(node));
                    continue;
                }
                ++onLattice;
                // Same step coordinates, so the same note of the scale.
                const Vector2i steps = fine.toSteps(node);
                REQUIRE(fine.fromSteps(steps) == node);
                REQUIRE(fine.address(node) == coarse.address(coarse.fromSteps(steps)));
                REQUIRE(fine.node(fine.address(node)) == node);
            }
        }
        REQUIRE(onLattice > 200);
    }
}

TEST_CASE("Pattern::fromGenerator is the Stern-Brocot walk of MOS::fromG", "[pattern]") {
    int compared = 0;
    for (int depth = 0; depth <= 7; ++depth) {
        for (int i = 1; i < 400; ++i) {
            const double g = i / 400.0 + 0.00037;
            if (g >= 1.0) continue;
            const MOS mos = MOS::fromG(depth, 0, g, 1.0);
            const Pattern p = Pattern::fromGenerator(g, depth);
            REQUIRE(p.a == mos.a);
            REQUIRE(p.b == mos.b);
            REQUIRE(p.largeIsA == (mos.structure_L_vec.x == 1));
            ++compared;
        }
    }
    REQUIRE(compared > 3000);

    // At an exactly equalized generator the two steps are equal. The
    // orientation is then the one just past it, on the side the walk is
    // nudged to; it does not depend on rounding.
    int exact = 0;
    for (int den = 2; den <= 24; ++den) {
        for (int num = 1; num < den; ++num) {
            const double g = static_cast<double>(num) / den;
            const double nudged = g + (g < 0.5 ? 1e-6 : -1e-6);
            for (int depth = 0; depth <= 7; ++depth) {
                const Pattern at = Pattern::fromGenerator(g, depth);
                const Pattern beside = Pattern::fromGenerator(nudged, depth);
                const MOS mos = MOS::fromG(depth, 0, g, 1.0);
                REQUIRE(at.a == mos.a);
                REQUIRE(at.b == mos.b);
                REQUIRE(at.a == beside.a);
                REQUIRE(at.b == beside.b);
                REQUIRE(at.largeIsA == beside.largeIsA);
                ++exact;
            }
        }
    }
    REQUIRE(exact > 2000);
}

TEST_CASE("Strip::walk is the lattice in the band, in pitch order", "[pattern][strip]") {
    struct Case { Pattern p; Tuning t; };
    const Case cases[] = {
        {Pattern::make(5, 2, 1), {1.0, 0.585}},
        {Pattern::make(1, 1, 0, 4), {1.0, 0.6}},
        {Pattern::make(5, 2, 3, 1, 2, 0), {1.0, 0.29}},
        {Pattern::make(3, 4, 2, 2), {1.2, 0.71}},
    };
    int index = 0;
    for (const Case& c : cases) {
        INFO("case " << index++);
        const Strip strip = c.p.strip(c.t);
        const int N = 61, root = 30;
        const std::vector<Vector2i> walked = strip.walk(N, root);
        REQUIRE(walked.size() == static_cast<size_t>(N));
        REQUIRE(walked[root] == Vector2i(0, 0));

        // Every lattice node in the band, by brute force.
        std::vector<Vector2i> all;
        for (int i = -200; i <= 200; ++i)
            for (int j = -200; j <= 200; ++j)
                if (strip.contains({i, j}))
                    all.push_back({i, j});
        std::sort(all.begin(), all.end(), [&](const Vector2i& x, const Vector2i& y) {
            return strip.pitch(x) < strip.pitch(y);
        });
        const auto origin = std::find(all.begin(), all.end(), Vector2i(0, 0));
        REQUIRE(origin != all.end());
        REQUIRE(origin - all.begin() >= root);
        REQUIRE(all.end() - origin > N - root);
        for (int n = 0; n < N; ++n)
            REQUIRE(walked[static_cast<size_t>(n)] == *(origin + (n - root)));
    }
}

TEST_CASE("MOS: multi-period scales", "[mos][multi-period]") {
    // LsLsLsLs, mode 1: the notes are the nodes in the band of the tuning.
    MOS mos = MOS::fromParams(1, 1, 1, 1.0, 0.6, 4);
    REQUIRE(mos.repetitions == 4);
    int inBand = 0;
    for (int x = -6; x <= 6; ++x) {
        for (int y = -6; y <= 6; ++y) {
            const double ty = (mos.impliedAffine * Vector2i(x, y)).y;
            const bool band = ty >= 0.0 && ty < 1.0;
            inBand += band;
            REQUIRE(mos.nodeInScale({x, y}) == band);
        }
    }
    REQUIRE(inBand > 10);

    // An octave up is the equave, not one period.
    MOS two = MOS::fromParams(5, 2, 1, 1.0, 0.585, 2);
    REQUIRE(two.repetitions == 2);
    const Vector2i up = two.mosCoordFromNotation(0, 0, 1);
    CHECK(up == Vector2i(two.a, two.b));
    CHECK(two.nodeEquaveNr(up) == 1);
    CHECK(two.nodeScaleDegree(up) == 0);
}
