// EdoMos (edo.hpp): every MOS in every EDO from 5 to 53, checked against
// the integers that define it and against the strip walk.

#include "catch2/catch_test_macros.hpp"
#include "scalatrix/edo.hpp"

#include <algorithm>
#include <cstdlib>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <vector>

using namespace scalatrix;

namespace {

// The label of every EDO step, from the nodes of the band that shows each
// step once and holds the scale's generators in its middle.
std::vector<std::string> labels(const EdoMos& e, bool letters) {
    const int classes = e.periodSteps;
    const int below = (classes - e.division() * e.pattern.notesPerPeriod()) / 2
                    + e.division() * e.pattern.mode;
    std::vector<std::string> out(static_cast<size_t>(e.N));
    for (int i = -below; i < classes - below; ++i) {
        for (int j = -60; j <= 60; ++j) {
            const int pitch = e.pitch({i, j});
            if (pitch < 0 || pitch >= e.N) continue;
            out[static_cast<size_t>(pitch)] = e.label(e.address({i, j}), letters);
        }
    }
    return out;
}

std::string joined(const std::vector<std::string>& v, size_t count) {
    std::string out;
    for (size_t i = 0; i < count && i < v.size(); ++i)
        out += (i ? " " : "") + v[i];
    return out;
}

std::map<Group, int> groupCounts(const EdoMos& e) {
    std::map<Group, int> out;
    for (int pc = 0; pc < e.N; ++pc)
        ++out[e.group(pc)];
    return out;
}

} // namespace

TEST_CASE("EdoMos: the two gcds", "[edo]") {
    const EdoMos lsls = EdoMos::make(12, 4, 4, 2, 1, 0);
    REQUIRE(lsls.valid);
    CHECK(lsls.periods() == 4);
    CHECK(lsls.division() == 1);
    CHECK(lsls.pattern.a == 1);
    CHECK(lsls.pattern.b == 1);
    CHECK(lsls.periodSteps == 3);
    CHECK(lsls.scalePitches() == std::vector<int> {0, 2, 3, 5, 6, 8, 9, 11});

    const EdoMos dia24 = EdoMos::make(24, 5, 2, 4, 2);
    REQUIRE(dia24.valid);
    CHECK(dia24.periods() == 1);
    CHECK(dia24.division() == 2);
    CHECK(dia24.shift() == 0);
    CHECK(dia24.homeEdo() == 12);
    CHECK(dia24.generatorSteps == 7);    // half a fifth: 350 ct
    CHECK(dia24.scalePitches() == std::vector<int> {0, 4, 8, 10, 14, 18, 22});

    // 35EDO: five 7EDOs at the equalized end, seven 5EDOs at the collapsed end.
    const EdoMos five = EdoMos::make(35, 5, 2, 5, 5);
    const EdoMos seven = EdoMos::make(35, 5, 2, 7, 0);
    REQUIRE(five.valid);
    REQUIRE(seven.valid);
    CHECK(five.division() == 5);
    CHECK(five.homeEdo() == 7);
    CHECK(five.kind == EdoMos::Equalized);
    CHECK(seven.division() == 7);
    CHECK(seven.homeEdo() == 5);
    CHECK(seven.kind == EdoMos::Collapsed);

    // 2L2s with 4:2 in 12EDO: half the large step stays in 6EDO, so the
    // generator alone cannot be divided; one period more can.
    const EdoMos two = EdoMos::make(12, 2, 2, 4, 2);
    REQUIRE(two.valid);
    CHECK(two.periods() == 2);
    CHECK(two.division() == 2);
    CHECK(two.shift() == 1);

    CHECK_FALSE(EdoMos::make(12, 5, 2, 2, 2).valid);   // 14, not 12
    CHECK_FALSE(EdoMos::make(12, 5, 2, 1, 2).valid);   // L < s
}

TEST_CASE("EdoMos: every row of every EDO up to 53", "[edo]") {
    int rows = 0, divided = 0;
    std::map<int, int> shifts;
    for (int N = 5; N <= 53; ++N) {
        const std::vector<EdoMos> list = mosInEdo(N);
        REQUIRE_FALSE(list.empty());
        for (const EdoMos& e : list) {
            INFO(N << "EDO " << e.nL << "L" << e.ns << "s " << e.L << ":" << e.s);
            ++rows;
            REQUIRE(e.valid);
            REQUIRE(e.nL * e.L + e.ns * e.s == N);
            REQUIRE(e.nL + e.ns <= 22);
            REQUIRE(e.depth <= 7);
            REQUIRE(e.periods() == std::gcd(e.nL, e.ns));
            REQUIRE(e.division() == std::gcd(e.L, e.s));
            REQUIRE(e.periodSteps * e.periods() == N);
            REQUIRE(std::gcd(e.generatorSteps, e.periodSteps) == 1);
            REQUIRE(e.pattern.mode == e.pattern.neutralMode());

            // The shift is the smallest that reaches every EDO step, and
            // the generator divided is the bright one.
            const int k = e.division();
            const int p0 = e.periodSteps / k;
            const int g0 = e.generatorSteps - e.shift() * p0;
            REQUIRE(e.shift() >= 0);
            REQUIRE(e.shift() < k);
            REQUIRE(g0 >= 0);
            REQUIRE(g0 <= p0);
            if (p0 > 2) REQUIRE(2 * g0 > p0);
            for (int m = 0; m < e.shift(); ++m)
                REQUIRE(std::gcd(g0 + m * p0, k) != 1);
            if (k > 1) {
                ++divided;
                ++shifts[e.shift()];
            }

            REQUIRE(e.pitch(e.up()) == 1);
            REQUIRE(e.pitch(e.comma()) == 0);
            REQUIRE(e.pitch(e.pattern.equave()) == N);
            REQUIRE(e.pitch(e.pattern.largeStep()) == e.L);
            REQUIRE(e.pitch(e.pattern.smallStep()) == e.s);
            REQUIRE(e.pitch(e.pattern.chroma()) == e.sharpSteps());

            // The scale: nL steps of L and ns steps of s, in pitch order.
            const std::vector<int> scale = e.scalePitches();
            REQUIRE(scale.size() == static_cast<size_t>(e.nL + e.ns));
            REQUIRE(scale.front() == 0);
            int largeSteps = 0, smallSteps = 0;
            for (size_t i = 0; i < scale.size(); ++i) {
                const int next = i + 1 < scale.size() ? scale[i + 1] : N;
                const int step = next - scale[i];
                if (step == e.L) ++largeSteps;
                else if (step == e.s) ++smallSteps;
                else FAIL("a step of " << step);
            }
            if (e.L != e.s) {
                REQUIRE(largeSteps == e.nL);
                REQUIRE(smallSteps == e.ns);
            }

            // The lattice reaches every EDO step, and every node has a
            // spelling that names its own pitch and leads back to it.
            std::set<int> reached;
            for (int i = -e.periodSteps; i < 2 * e.periodSteps; ++i) {
                for (int j = -1; j <= e.periods(); ++j) {
                    const Vector2i node(i, j);
                    if (i >= 0 && i < e.periodSteps && j >= 0 && j < e.periods())
                        reached.insert(e.pitchClass(node));
                    const Address a = e.address(node);
                    REQUIRE(e.node(a) == node);
                    Address base = a;
                    base.ups = 0;
                    REQUIRE(e.pattern.onScaleLattice(e.pattern.node(base)));
                    REQUIRE(e.pitch(e.pattern.node(base)) + a.ups == e.pitch(node));
                    REQUIRE(a.inScale == e.pattern.inScale(node));
                }
            }
            REQUIRE(reached.size() == static_cast<size_t>(N));

            // Scale notes spell as themselves.
            for (int i = -e.pattern.mode; i < e.pattern.notesPerPeriod() - e.pattern.mode; ++i) {
                const Address a = e.address({i * k, 0});
                REQUIRE(a.ups == 0);
                REQUIRE(a.alter == 0);
                REQUIRE(a.inScale);
            }

            // Colour groups: the scale, L-1 groups inside the large
            // steps, s-1 inside the small ones; together every EDO step.
            // A collapsed scale has two notes on one step, so its own group
            // is smaller than its number of notes.
            const std::map<Group, int> groups = groupCounts(e);
            for (const auto& [group, count] : groups) {
                REQUIRE(count == group.size);
                if (group.kind == Group::InLarge) REQUIRE(count == e.nL);
                if (group.kind == Group::InSmall) REQUIRE(count == e.ns);
            }
            if (e.kind == EdoMos::Collapsed) {
                REQUIRE(groups.size() == static_cast<size_t>(e.L));
                REQUIRE(groups.begin()->second == e.nL);
            } else {
                REQUIRE(groups.size() == static_cast<size_t>(1 + (e.L - 1) + (e.s - 1)));
                REQUIRE(groups.begin()->second == e.nL + e.ns);
            }

            // The band of every EDO step, walked: step n has pitch n.
            // A collapsed scale can have more notes than the EDO has steps.
            const int below = std::min(e.division() * e.pattern.mode, e.periodSteps - 1);
            const Strip full = e.fullStrip(below);
            const int count = 2 * N + 1;
            const std::vector<Vector2i> walked = full.walk(count, N);
            for (int n = 0; n < count; ++n) {
                REQUIRE(e.pitch(walked[static_cast<size_t>(n)]) == n - N);
                REQUIRE(walked[static_cast<size_t>(n)].x >= -below);
                REQUIRE(walked[static_cast<size_t>(n)].x < e.periodSteps - below);
            }
        }
    }
    // Counted independently (Python) before this code existed.
    CHECK(divided == 3863);
    CHECK(shifts[0] == 2884);
    CHECK(shifts[1] == 941);
    CHECK(shifts[2] == 11);
    CHECK(shifts[3] == 27);
    CHECK(shifts.size() == 4);
    REQUIRE(rows > divided);
}

TEST_CASE("EdoMos: diatonic labels", "[edo][labels]") {
    CHECK(joined(labels(EdoMos::make(12, 5, 2, 2, 1), true), 12)
          == "C C♯ D E♭ E F F♯ G G♯ A B♭ B");
    CHECK(joined(labels(EdoMos::make(17, 5, 2, 3, 1), true), 7)
          == "C D♭ C♯ D E♭ D♯ E");
    // Double accidentals give way to one arrow.
    CHECK(joined(labels(EdoMos::make(31, 5, 2, 5, 3), true), 11)
          == "C ^C C♯ D♭ vD D ^D D♯ E♭ vE E");
    // The odd steps of 24EDO are off the diatonic lattice.
    CHECK(joined(labels(EdoMos::make(24, 5, 2, 4, 2), true), 9)
          == "C ^C C♯ vD D ^D E♭ vE E");

    // ^C in 31EDO is the node twelve fifths down: D double flat.
    const EdoMos e31 = EdoMos::make(31, 5, 2, 5, 3);
    CHECK(e31.up() == Vector2i(-12, 7));
    const Address upC = e31.address({-12, 7});
    CHECK(upC.degree == 0);
    CHECK(upC.alter == 0);
    CHECK(upC.ups == 1);
    CHECK_FALSE(upC.inScale);
    // C sharp and D flat are different nodes, and both keep their names.
    CHECK(e31.label(e31.address({7, -4}), true) == "C♯");
    CHECK(e31.label(e31.address({-5, 3}), true) == "D♭");

    // 22EDO, the node ten fifths down (E double flat, two steps above C):
    // two signs either way, and one flat with one arrow beats two flats.
    const EdoMos e22 = EdoMos::make(22, 5, 2, 4, 1);
    REQUIRE(e22.pitch({-10, 6}) == 2);
    CHECK(e22.label(e22.address({-10, 6}), true) == "^D♭");

    // 14EDO as two 7EDOs: the step between E and F is as far from one as
    // from the other. Both spellings are listed; the one from below is taken.
    const EdoMos e14 = EdoMos::make(14, 5, 2, 2, 2);
    Vector2i between;
    bool found = false;
    for (int i = 0; i < e14.periodSteps && !found; ++i) {
        for (int j = -20; j <= 20 && !found; ++j) {
            if (e14.pitch({i, j}) == 5) {
                between = {i, j};
                found = true;
            }
        }
    }
    REQUIRE(found);
    const std::vector<Address> both = e14.spellings(between);
    REQUIRE(both.size() == 2);
    CHECK(e14.label(both[0], true) == "^E");
    CHECK(e14.label(both[1], true) == "vF");
    CHECK(e14.address(between) == both[0]);

    // 44EDO, 8:2, five steps above D: D sharp lowered or F flat raised.
    // The letter below the node wins, whichever way its arrow points.
    const EdoMos e44 = EdoMos::make(44, 5, 2, 8, 2);
    found = false;
    for (int i = 0; i < e44.periodSteps && !found; ++i) {
        for (int j = -40; j <= 40 && !found; ++j) {
            if (e44.pitch({i, j}) == 13 && e44.spellings({i, j}).size() == 2) {
                between = {i, j};
                found = true;
            }
        }
    }
    REQUIRE(found);
    CHECK(e44.label(e44.spellings(between)[0], true) == "vD♯");
    CHECK(e44.label(e44.spellings(between)[1], true) == "^F♭");
}

TEST_CASE("EdoMos: colour groups of the diatonic scale", "[edo][groups]") {
    struct Case { int N, L, s; std::vector<int> sizes; };
    // The scale, then the groups inside the large steps, then the small.
    const Case cases[] = {
        {12, 2, 1, {7, 5}},
        {17, 3, 1, {7, 5, 5}},
        {19, 3, 2, {7, 5, 5, 2}},
        {22, 4, 1, {7, 5, 5, 5}},
        {24, 4, 2, {7, 5, 5, 5, 2}},
        {31, 5, 3, {7, 5, 5, 5, 5, 2, 2}},
        {35, 5, 5, {7, 5, 5, 5, 5, 2, 2, 2, 2}},
    };
    for (const Case& c : cases) {
        INFO(c.N << "EDO");
        const EdoMos e = EdoMos::make(c.N, 5, 2, c.L, c.s);
        REQUIRE(e.valid);
        std::vector<int> sizes;
        for (const auto& [group, count] : groupCounts(e))
            sizes.push_back(count);
        CHECK(sizes == c.sizes);
    }

    // 19EDO: C sharp and D flat are in different groups; E sharp, between
    // the small step, is in a third.
    const EdoMos e19 = EdoMos::make(19, 5, 2, 3, 2);
    CHECK(e19.group(1).kind == Group::InLarge);
    CHECK(e19.group(1).offset == 1);
    CHECK(e19.group(2).offset == 2);
    CHECK(e19.group(4) == e19.group(1));          // D sharp, with C sharp
    CHECK(e19.group(7).kind == Group::InSmall);   // E sharp
    CHECK(e19.group(19 + 3).kind == Group::OnScale);
}

TEST_CASE("edosForMos lists the same rows as mosInEdo", "[edo]") {
    const std::vector<EdoMos> dia = edosForMos(5, 2);
    REQUIRE_FALSE(dia.empty());
    std::vector<int> edos;
    for (const EdoMos& e : dia) {
        REQUIRE(e.valid);
        REQUIRE(e.nL == 5);
        REQUIRE(e.ns == 2);
        REQUIRE(e.N >= 5);
        REQUIRE(e.N <= 53);
        edos.push_back(e.N);
        bool found = false;
        for (const EdoMos& o : mosInEdo(e.N))
            found = found || (o.nL == 5 && o.ns == 2 && o.L == e.L && o.s == e.s);
        REQUIRE(found);
    }
    REQUIRE(std::is_sorted(edos.begin(), edos.end()));
    // 35 appears twice: 5:5 and 7:0.
    CHECK(std::count(edos.begin(), edos.end(), 35) == 2);
    CHECK(std::count(edos.begin(), edos.end(), 24) == 1);
    CHECK(std::count(edos.begin(), edos.end(), 12) == 1);

    int total = 0;
    for (int N = 5; N <= 53; ++N)
        for (const EdoMos& o : mosInEdo(N))
            total += o.nL == 5 && o.ns == 2;
    CHECK(total == static_cast<int>(dia.size()));
}

TEST_CASE("EdoMos: every mode", "[edo][modes]") {
    int checked = 0;
    for (int N = 5; N <= 24; ++N) {
        for (const EdoMos& neutral : mosInEdo(N)) {
            const int n0 = neutral.pattern.notesPerPeriod();
            for (int mode = 0; mode < n0; ++mode) {
                INFO(N << "EDO " << neutral.nL << "L" << neutral.ns << "s " << neutral.L << ":" << neutral.s << " mode " << mode);
                const EdoMos e = EdoMos::make(N, neutral.nL, neutral.ns, neutral.L, neutral.s, mode);
                REQUIRE(e.valid);
                REQUIRE(e.pattern.mode == mode);
                const std::vector<int> scale = e.scalePitches();
                REQUIRE(scale.front() == 0);
                int largeSteps = 0;
                for (size_t i = 0; i < scale.size(); ++i) {
                    const int step = (i + 1 < scale.size() ? scale[i + 1] : N) - scale[i];
                    REQUIRE((step == e.L || step == e.s));
                    largeSteps += step == e.L;
                }
                if (e.L != e.s) REQUIRE(largeSteps == e.nL);
                for (const auto& [group, count] : groupCounts(e))
                    REQUIRE(count == group.size);
                // The notes of the mode are in the scale and carry no arrow.
                for (int c = -mode; c < n0 - mode; ++c) {
                    const Address a = e.address({c * e.division(), 0});
                    REQUIRE(a.ups == 0);
                    REQUIRE(a.inScale);
                }
                ++checked;
            }
            CHECK_FALSE(EdoMos::make(N, neutral.nL, neutral.ns, neutral.L, neutral.s, n0).valid);
        }
    }
    REQUIRE(checked > 10000);
}

TEST_CASE("EdoMos: a spelling has the fewest signs, however far the node", "[edo][labels]") {
    const EdoMos e = EdoMos::make(53, 5, 2, 9, 4);
    REQUIRE(e.valid);
    const Vector2i u = e.up();
    for (int x : {-3000, -700, -649, 0, 649, 700, 3000}) {
        INFO("node " << x);
        const Vector2i node(x, 0);
        const Address a = e.address(node);
        REQUIRE(e.node(a) == node);
        // Every spelling with up to 6000 arrows, by brute force.
        int fewest = -1;
        for (int ups = -6000; ups <= 6000; ++ups) {
            const Vector2i base(node.x - ups * u.x, node.y - ups * u.y);
            const int signs = std::abs(e.pattern.address(base).alter) + std::abs(ups);
            if (fewest < 0 || signs < fewest) fewest = signs;
        }
        REQUIRE(std::abs(a.alter) + std::abs(a.ups) == fewest);
    }
}

TEST_CASE("EdoMos: labels as numbers, and scales with other note counts", "[edo][labels]") {
    // LsLsLsLs in 12EDO: eight numbered degrees over four periods.
    CHECK(joined(labels(EdoMos::make(12, 4, 4, 2, 1), false), 12)
          == "1 2 2♯ 3 4 4♯ 5 6 6♯ 7 8 8♯");
    // Two notes: no letters.
    const EdoMos two = EdoMos::make(12, 1, 1, 7, 5);
    REQUIRE(two.valid);
    CHECK(two.label(two.address({0, 0}), true) == "1");
    CHECK(two.label(two.address({0, 1}), true) == "1");
    Address down;
    down.degree = 1;
    down.alter = -1;
    down.ups = -2;
    CHECK(two.label(down, false) == "vv2♭");
    // Seven notes: C is the root.
    const EdoMos dia = EdoMos::make(12, 5, 2, 2, 1);
    CHECK(dia.label(dia.address({0, 0}), true) == "C");
    CHECK(dia.label(dia.address({0, 0}), false) == "1");
}

TEST_CASE("EdoMos: a long path, and an invalid row", "[edo]") {
    // 1L70s has a Stern-Brocot depth of 69.
    const EdoMos deep = EdoMos::make(72, 1, 70, 2, 1);
    REQUIRE(deep.valid);
    CHECK(deep.depth == 69);
    CHECK(deep.pitch(deep.pattern.largeStep()) == 2);
    CHECK(deep.pitch(deep.pattern.smallStep()) == 1);
    CHECK(deep.pitch(deep.up()) == 1);

    const EdoMos none = EdoMos::make(12, 5, 2, 3, 1);
    REQUIRE_FALSE(none.valid);
    CHECK(none.up() == Vector2i(0, 0));
    CHECK(none.pitchClass({3, 1}) == 0);
    CHECK(none.spellings({3, 1}).empty());
    CHECK(none.group(5).size == 0);
}
