// The C API of the three levels (c_api.h) against the C++ library: the
// same answers on every MOS of every EDO from 5 to 53.

#include "catch2/catch_test_macros.hpp"
#include "scalatrix/c_api.h"
#include "scalatrix/edo.hpp"

#include <cmath>
#include <string>
#include <vector>

using namespace scalatrix;

namespace {

bool same(const scalatrix_pattern& c, const Pattern& p) {
    return c.a == p.a && c.b == p.b && c.periods == p.periods && c.mode == p.mode
        && c.division == p.division && c.shift == p.shift && (c.large_is_a != 0) == p.largeIsA
        && c.ga == p.ga && c.gb == p.gb;
}
bool same(const scalatrix_edo_mos& c, const EdoMos& e) {
    return (c.valid != 0) == e.valid && c.N == e.N && c.nL == e.nL && c.ns == e.ns && c.L == e.L && c.s == e.s
        && c.kind == static_cast<int>(e.kind) && c.depth == e.depth && same(c.pattern, e.pattern)
        && c.period_steps == e.periodSteps && c.generator_steps == e.generatorSteps;
}
bool same(const scalatrix_address& c, const Address& a) {
    return c.equave == a.equave && c.period == a.period && c.degree == a.degree && c.alter == a.alter
        && c.ups == a.ups && (c.in_scale != 0) == a.inScale;
}
bool same(scalatrix_vec2i c, Vector2i v) { return c.x == v.x && c.y == v.y; }

} // namespace

TEST_CASE("C API: every MOS of every EDO answers as the library", "[c_api]") {
    int rows = 0;
    for (int N = 5; N <= 53; ++N) {
        const std::vector<EdoMos> list = mosInEdo(N);
        // The count first, then the rows.
        const int count = scalatrix_mos_in_edo(N, 22, 7, nullptr, 0);
        REQUIRE(count == static_cast<int>(list.size()));
        std::vector<scalatrix_edo_mos> c(static_cast<size_t>(count));
        REQUIRE(scalatrix_mos_in_edo(N, 22, 7, c.data(), count) == count);
        for (int i = 0; i < count; ++i) {
            const EdoMos& e = list[static_cast<size_t>(i)];
            const scalatrix_edo_mos& ce = c[static_cast<size_t>(i)];
            INFO(N << "EDO " << e.nL << "L" << e.ns << "s " << e.L << ":" << e.s);
            REQUIRE(same(ce, e));
            // A row is what make() gives from its numbers: the struct
            // carries no state of its own.
            REQUIRE(same(scalatrix_edo_mos_make(ce.N, ce.nL, ce.ns, ce.L, ce.s, ce.pattern.mode), e));
            REQUIRE(same(scalatrix_edo_mos_comma(ce), e.comma()));
            REQUIRE(same(scalatrix_edo_mos_up(ce), e.up()));
            const scalatrix_tuning t = scalatrix_edo_mos_tuning(ce, 1.0);
            REQUIRE(t.generator == e.tuning(1.0).generator);

            std::vector<int> pitches(static_cast<size_t>(e.nL + e.ns));
            REQUIRE(scalatrix_edo_mos_scale_pitches(ce, pitches.data(), e.nL + e.ns) == e.nL + e.ns);
            REQUIRE(pitches == e.scalePitches());
            for (int pc = 0; pc < N; ++pc) {
                const scalatrix_group g = scalatrix_edo_mos_group(ce, pc);
                const Group want = e.group(pc);
                REQUIRE(g.kind == static_cast<int>(want.kind));
                REQUIRE(g.offset == want.offset);
                REQUIRE(g.size == want.size);
            }

            const Pattern& p = e.pattern;
            REQUIRE(scalatrix_pattern_neutral_mode(ce.pattern) == p.neutralMode());
            REQUIRE(same(scalatrix_pattern_large_step(ce.pattern), p.largeStep()));
            REQUIRE(same(scalatrix_pattern_small_step(ce.pattern), p.smallStep()));
            REQUIRE(same(scalatrix_pattern_chroma(ce.pattern), p.chroma()));
            REQUIRE(same(scalatrix_pattern_scale_generator(ce.pattern), p.scaleGenerator()));
            REQUIRE(same(scalatrix_pattern_equave(ce.pattern), p.equave()));
            for (int x = -N; x <= N; ++x) {
                for (int y = -2; y <= 2; ++y) {
                    const Vector2i node{x, y};
                    const scalatrix_vec2i cn{x, y};
                    REQUIRE(scalatrix_edo_mos_pitch(ce, cn) == e.pitch(node));
                    REQUIRE(scalatrix_edo_mos_pitch_class(ce, cn) == e.pitchClass(node));
                    const Address a = e.address(node);
                    const scalatrix_address ca = scalatrix_edo_mos_address(ce, cn);
                    REQUIRE(same(ca, a));
                    REQUIRE(same(scalatrix_edo_mos_node(ce, ca), e.node(a)));
                    char text[256];
                    const std::string label = e.label(a, true);
                    REQUIRE(scalatrix_edo_mos_label(ce, ca, 1, text, sizeof text) == static_cast<int>(label.size()));
                    REQUIRE(label == text);
                    REQUIRE((scalatrix_pattern_on_scale_lattice(ce.pattern, cn) != 0) == p.onScaleLattice(node));
                    REQUIRE((scalatrix_pattern_in_scale(ce.pattern, cn) != 0) == p.inScale(node));
                    if (p.onScaleLattice(node)) {
                        REQUIRE(same(scalatrix_pattern_to_steps(ce.pattern, cn), p.toSteps(node)));
                        REQUIRE(same(scalatrix_pattern_to_scale_lattice(ce.pattern, cn), p.toScaleLattice(node)));
                        const scalatrix_address pa = scalatrix_pattern_address(ce.pattern, cn);
                        REQUIRE(same(pa, p.address(node)));
                        REQUIRE(same(scalatrix_pattern_node(ce.pattern, pa), node));
                        REQUIRE(same(scalatrix_pattern_from_steps(ce.pattern, scalatrix_pattern_to_steps(ce.pattern, cn)), node));
                    }
                }
            }
            ++rows;
        }
    }
    CHECK(rows > 2000);
}

TEST_CASE("C API: spellings, a short label buffer, the EDO list of a MOS", "[c_api]") {
    const EdoMos e = EdoMos::make(24, 5, 2, 4, 2);
    const scalatrix_edo_mos ce = scalatrix_edo_mos_make(24, 5, 2, 4, 2, -1);
    REQUIRE(same(ce, e));
    for (int x = -12; x <= 12; ++x) {
        const std::vector<Address> want = e.spellings({x, 0});
        scalatrix_address got[16];
        const int n = scalatrix_edo_mos_spellings(ce, {x, 0}, got, 16);
        REQUIRE(n == static_cast<int>(want.size()));
        REQUIRE(n <= 16);
        for (int i = 0; i < n; ++i)
            REQUIRE(same(got[i], want[static_cast<size_t>(i)]));
        // No room: the count still comes back and nothing is written.
        REQUIRE(scalatrix_edo_mos_spellings(ce, {x, 0}, nullptr, 0) == n);
    }
    // "vE" needs 2 bytes; a buffer of 2 holds one and the 0.
    const scalatrix_address third = scalatrix_edo_mos_address(ce, {1, 0});
    char small[2] = {'x', 'x'};
    REQUIRE(scalatrix_edo_mos_label(ce, third, 1, small, 2) == 2);
    REQUIRE(std::string(small) == "v");
    REQUIRE(scalatrix_edo_mos_label(ce, third, 1, nullptr, 0) == 2);
    // A cut never lands inside a character: "C♯" is 1 + 3 bytes.
    const EdoMos twelve = EdoMos::make(12, 5, 2, 2, 1);
    const scalatrix_edo_mos c12 = scalatrix_edo_mos_make(12, 5, 2, 2, 1, -1);
    Address sharp;
    sharp.alter = 1;
    REQUIRE(twelve.label(sharp, true) == "C\xE2\x99\xAF");
    for (int capacity = 2; capacity <= 4; ++capacity) {
        char cut[8] = "xxxxxxx";
        REQUIRE(scalatrix_edo_mos_label(c12, {0, 0, 0, 1, 0, 0}, 1, cut, capacity) == 4);
        REQUIRE(std::string(cut) == "C");
    }
    char whole[5];
    REQUIRE(scalatrix_edo_mos_label(c12, {0, 0, 0, 1, 0, 0}, 1, whole, 5) == 4);
    REQUIRE(std::string(whole) == "C\xE2\x99\xAF");

    const std::vector<EdoMos> list = edosForMos(5, 2);
    std::vector<scalatrix_edo_mos> c(list.size());
    REQUIRE(scalatrix_edos_for_mos(5, 2, 5, 53, 7, c.data(), static_cast<int>(c.size())) == static_cast<int>(list.size()));
    for (size_t i = 0; i < list.size(); ++i)
        REQUIRE(same(c[i], list[i]));
    // Fewer than there are: the first ones are written, the count is whole.
    std::vector<scalatrix_edo_mos> two(3);
    two[2].N = -7;
    REQUIRE(scalatrix_edos_for_mos(5, 2, 5, 53, 7, two.data(), 2) == static_cast<int>(list.size()));
    REQUIRE(same(two[1], list[1]));
    REQUIRE(two[2].N == -7);
}

TEST_CASE("C API: strips, and an invalid EDO MOS answers nothing", "[c_api]") {
    const Pattern p = Pattern::make(4, 4);
    const scalatrix_pattern cp = scalatrix_pattern_make(4, 4, 0, 1, 1, 0, 1);
    REQUIRE(same(cp, p));
    REQUIRE(cp.periods == 4);
    const Strip s = p.strip(Tuning{1.0, 0.6});
    const scalatrix_strip cs = scalatrix_pattern_strip(cp, {1.0, 0.6});
    scalatrix_vec2i first, second;
    scalatrix_strip_steps(cs, &first, &second);
    REQUIRE(same(first, s.steps().first));
    REQUIRE(same(second, s.steps().second));
    const std::vector<Vector2i> walk = s.walk(17, 4);
    std::vector<scalatrix_vec2i> cw(17);
    REQUIRE(scalatrix_strip_walk(cs, 17, 4, cw.data(), 17) == 17);
    for (size_t i = 0; i < walk.size(); ++i) {
        REQUIRE(same(cw[i], walk[i]));
        REQUIRE(scalatrix_strip_contains(cs, cw[i]) == 1);
        REQUIRE(scalatrix_strip_pitch(cs, cw[i]) == s.pitch(walk[i]));
    }
    scalatrix_scale_t* scale = scalatrix_strip_scale(cs, 440.0, 17, 4);
    REQUIRE(scalatrix_scale_node_count(scale) == 17);
    scalatrix_scale_free(scale);

    const scalatrix_strip of = scalatrix_pattern_strip_of(cp, {1.0, 0.6}, 3, 1);
    const Strip wantOf = p.strip(Tuning{1.0, 0.6}, 3, 1);
    REQUIRE(of.c == wantOf.A.c);
    REQUIRE(of.ty == wantOf.A.ty);

    const scalatrix_pattern fromG = scalatrix_pattern_from_generator(7.0 / 12, 5, 1, 1);
    REQUIRE(same(fromG, Pattern::fromGenerator(7.0 / 12, 5, 1, 1)));
    scalatrix_mos_t* mos = scalatrix_mos_from_params(5, 2, 1, 1.0, 7.0 / 12, 1);
    REQUIRE(same(scalatrix_pattern_from_mos(mos), Pattern::make(5, 2, 1)));
    scalatrix_mos_free(mos);

    // 5L2s with L 3 and s 2 is 19 steps, not 17.
    const scalatrix_edo_mos bad = scalatrix_edo_mos_make(17, 5, 2, 3, 2, -1);
    REQUIRE(bad.valid == 0);
    REQUIRE(scalatrix_edo_mos_pitch(bad, {3, 1}) == 0);
    REQUIRE(scalatrix_edo_mos_spellings(bad, {3, 1}, nullptr, 0) == 0);
    REQUIRE(scalatrix_edo_mos_scale_pitches(bad, nullptr, 0) == 0);
    char text[8] = "x";
    REQUIRE(scalatrix_edo_mos_label(bad, {0, 0, 0, 0, 0, 0}, 1, text, 8) == 0);
    REQUIRE(std::string(text).empty());
    // A struct filled by hand with zeros divides by nothing.
    const scalatrix_pattern zero = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    REQUIRE(scalatrix_pattern_in_scale(zero, {0, 0}) == 1);
    REQUIRE(scalatrix_pattern_neutral_mode(zero) >= 0);
}

namespace {

bool same(const scalatrix_strip& c, const Strip& s) {
    return c.a == s.A.a && c.b == s.A.b && c.c == s.A.c && c.d == s.A.d && c.tx == s.A.tx && c.ty == s.A.ty;
}

} // namespace

TEST_CASE("C API: every mode, and every argument of every call counts", "[c_api]") {
    // Every mode of every MOS in four EDOs: the struct is rebuilt from its
    // numbers on each call, the mode among them.
    int modes = 0;
    for (const int N : {12, 22, 24, 31}) {
        for (const EdoMos& neutral : mosInEdo(N)) {
            for (int mode = 0; mode < neutral.pattern.notesPerPeriod(); ++mode) {
                const EdoMos e = EdoMos::make(N, neutral.nL, neutral.ns, neutral.L, neutral.s, mode);
                const scalatrix_edo_mos ce = scalatrix_edo_mos_make(N, neutral.nL, neutral.ns, neutral.L, neutral.s, mode);
                INFO(N << "EDO " << e.nL << "L" << e.ns << "s " << e.L << ":" << e.s << " mode " << mode);
                REQUIRE(e.valid);
                REQUIRE(same(ce, e));
                REQUIRE(ce.pattern.mode == mode);
                std::vector<int> pitches(static_cast<size_t>(e.nL + e.ns));
                scalatrix_edo_mos_scale_pitches(ce, pitches.data(), e.nL + e.ns);
                REQUIRE(pitches == e.scalePitches());
                for (int pc = 0; pc < N; ++pc) {
                    const scalatrix_group g = scalatrix_edo_mos_group(ce, pc);
                    const Group want = e.group(pc);
                    REQUIRE(g.kind == static_cast<int>(want.kind));
                    REQUIRE(g.offset == want.offset);
                }
                for (int x = -N; x <= N; ++x) {
                    const scalatrix_address ca = scalatrix_edo_mos_address(ce, {x, 1});
                    REQUIRE(same(ca, e.address({x, 1})));
                    REQUIRE((scalatrix_pattern_in_scale(ce.pattern, {x, 0}) != 0) == e.pattern.inScale({x, 0}));
                }
                modes += mode != e.pattern.neutralMode();
            }
            // One past the last mode is no MOS.
            REQUIRE(scalatrix_edo_mos_make(N, neutral.nL, neutral.ns, neutral.L, neutral.s, neutral.pattern.notesPerPeriod()).valid == 0);
        }
    }
    CHECK(modes > 1000);

    const EdoMos e = EdoMos::make(24, 5, 2, 4, 2);
    const scalatrix_edo_mos ce = scalatrix_edo_mos_make(24, 5, 2, 4, 2, -1);
    // The equave of a tuning and of the full strip.
    const double tritave = std::log2(3.0);
    REQUIRE(scalatrix_edo_mos_tuning(ce, tritave).equave == tritave);
    REQUIRE(scalatrix_edo_mos_tuning(ce, tritave).generator == e.tuning(tritave).generator);
    for (const int below : {0, 5, 11}) {
        REQUIRE(same(scalatrix_edo_mos_full_strip(ce, below, tritave), e.fullStrip(below, tritave)));
        REQUIRE(!same(scalatrix_edo_mos_full_strip(ce, below, tritave), e.fullStrip(below + 1, tritave)));
        REQUIRE(!same(scalatrix_edo_mos_full_strip(ce, below, tritave), e.fullStrip(below, 1.0)));
    }
    // Both strips of a pattern, every number of the map.
    const Tuning tuning{tritave, 0.29};
    REQUIRE(same(scalatrix_pattern_strip(ce.pattern, {tritave, 0.29}), e.pattern.strip(tuning)));
    REQUIRE(same(scalatrix_pattern_strip_of(ce.pattern, {tritave, 0.29}, 9, 4), e.pattern.strip(tuning, 9, 4)));
    REQUIRE(!same(scalatrix_pattern_strip_of(ce.pattern, {tritave, 0.29}, 9, 4), e.pattern.strip(Tuning{1.0, 0.29}, 9, 4)));
    REQUIRE(!same(scalatrix_pattern_strip_of(ce.pattern, {tritave, 0.29}, 9, 4), e.pattern.strip(Tuning{tritave, 0.3}, 9, 4)));
    // Periods of a pattern from its generator.
    REQUIRE(same(scalatrix_pattern_from_generator(0.6, 3, 2, 3), Pattern::fromGenerator(0.6, 3, 2, 3)));
    REQUIRE(scalatrix_pattern_from_generator(0.6, 3, 2, 3).periods == 3);
    REQUIRE(scalatrix_pattern_from_generator(0.6, 3, 2, 1).periods == 1);
    // Letters or numbers.
    const scalatrix_address third = scalatrix_edo_mos_address(ce, {1, 0});
    char text[16];
    scalatrix_edo_mos_label(ce, third, 1, text, sizeof text);
    REQUIRE(std::string(text) == "vE");
    scalatrix_edo_mos_label(ce, third, 0, text, sizeof text);
    REQUIRE(std::string(text) == "v3");
    // The limits of the two lists.
    for (const int depth : {2, 4, 7}) {
        const int want = static_cast<int>(edosForMos(5, 2, 5, 53, depth).size());
        REQUIRE(scalatrix_edos_for_mos(5, 2, 5, 53, depth, nullptr, 0) == want);
    }
    REQUIRE(edosForMos(5, 2, 5, 53, 2).size() < edosForMos(5, 2, 5, 53, 7).size());
    REQUIRE(scalatrix_edos_for_mos(5, 2, 12, 24, 7, nullptr, 0) == static_cast<int>(edosForMos(5, 2, 12, 24).size()));
    REQUIRE(edosForMos(5, 2, 12, 24).size() < edosForMos(5, 2, 5, 53).size());
    for (const int notes : {5, 9, 22}) {
        for (const int depth : {3, 7}) {
            const int want = static_cast<int>(mosInEdo(31, notes, depth).size());
            REQUIRE(scalatrix_mos_in_edo(31, notes, depth, nullptr, 0) == want);
        }
    }
    REQUIRE(mosInEdo(31, 5, 7).size() < mosInEdo(31, 22, 7).size());
    REQUIRE(mosInEdo(31, 22, 3).size() < mosInEdo(31, 22, 7).size());
}

TEST_CASE("C API: input that asks for too much is answered, not followed", "[c_api]") {
    const scalatrix_pattern p = scalatrix_pattern_make(5, 2, 1, 1, 1, 0, 1);
    const scalatrix_strip strip = scalatrix_pattern_strip(p, {1.0, 7.0 / 12});
    std::vector<scalatrix_vec2i> want(5), got(5);
    // A root past the notes is the last note, one before them the first.
    REQUIRE(scalatrix_strip_walk(strip, 5, 4, want.data(), 5) == 5);
    REQUIRE(scalatrix_strip_walk(strip, 5, 7, got.data(), 5) == 5);
    for (size_t i = 0; i < 5; ++i) REQUIRE(same(got[i], Vector2i{want[i].x, want[i].y}));
    REQUIRE(same(got[4], Vector2i{0, 0}));
    REQUIRE(scalatrix_strip_walk(strip, 5, 0, want.data(), 5) == 5);
    REQUIRE(scalatrix_strip_walk(strip, 5, -2, got.data(), 5) == 5);
    for (size_t i = 0; i < 5; ++i) REQUIRE(same(got[i], Vector2i{want[i].x, want[i].y}));
    REQUIRE(same(got[0], Vector2i{0, 0}));
    // No notes asked for: none.
    REQUIRE(scalatrix_strip_walk(strip, 0, 0, got.data(), 5) == 0);
    REQUIRE(scalatrix_strip_walk(strip, -1, 0, got.data(), 5) == 0);
    scalatrix_scale_t* scale = scalatrix_strip_scale(strip, 440.0, 5, 4000);
    REQUIRE(scalatrix_scale_node_count(scale) == 5);
    REQUIRE(scalatrix_scale_root_idx(scale) == 4);
    scalatrix_scale_free(scale);
    scale = scalatrix_strip_scale(strip, 440.0, -3, 0);
    REQUIRE(scalatrix_scale_node_count(scale) == 0);
    scalatrix_scale_free(scale);

    // A band of no width, and numbers that are none: no steps, no walk.
    for (const scalatrix_strip flat : {scalatrix_pattern_strip(p, {0.0, 7.0 / 12}),
                                       scalatrix_strip{0, 0, 0, 0, 0, 0},
                                       scalatrix_strip{std::nan(""), 1, 1, 0, 0, 0}}) {
        scalatrix_vec2i first{7, 7}, second{7, 7};
        scalatrix_strip_steps(flat, &first, &second);
        REQUIRE(same(first, Vector2i{0, 0}));
        REQUIRE(same(second, Vector2i{0, 0}));
        REQUIRE(scalatrix_strip_walk(flat, 5, 0, got.data(), 5) == 0);
        scale = scalatrix_strip_scale(flat, 440.0, 5, 0);
        REQUIRE(scalatrix_scale_node_count(scale) == 0);
        scalatrix_scale_free(scale);
    }

    // Numbers whose products do not fit an int make no MOS.
    REQUIRE(scalatrix_edo_mos_make(0, 65536, 1, 65536, 0, -1).valid == 0);
    REQUIRE(scalatrix_edo_mos_make(5, 5, 1 << 28, 1, 0, -1).valid == 0);
    REQUIRE(scalatrix_edo_mos_make(1 << 20, 1 << 19, 1, 2, 0, -1).valid == 0);
    REQUIRE(EdoMos::make(EdoMos::kMaxEdo, 1, 1, EdoMos::kMaxEdo - 1, 1).valid);
    REQUIRE(!EdoMos::make(EdoMos::kMaxEdo + 1, 1, 1, EdoMos::kMaxEdo, 1).valid);
    // A walk down the tree stops at kMaxCount notes; no count leaves an int.
    const scalatrix_pattern deep = scalatrix_pattern_from_generator(0.618033988749895, 60, 0, 1);
    REQUIRE(deep.a >= 1);
    REQUIRE(deep.b >= 1);
    REQUIRE(deep.a + deep.b <= 2 * Pattern::kMaxCount);
    REQUIRE(deep.ga * deep.b - deep.gb * deep.a == 1);
    const scalatrix_pattern huge = scalatrix_pattern_make(1 << 30, 3, 0, 1 << 30, 1 << 30, 0, 1);
    REQUIRE(huge.a <= Pattern::kMaxCount);
    REQUIRE(huge.periods <= Pattern::kMaxCount);
    REQUIRE(huge.division <= Pattern::kMaxCount);

    // A node between two rows of the scale's lattice answers as the row below.
    const scalatrix_edo_mos e = scalatrix_edo_mos_make(24, 5, 2, 4, 2, -1);
    REQUIRE(e.pattern.division == 2);
    for (const int x : {-5, -3, -1, 1, 3, 5}) {
        REQUIRE(scalatrix_pattern_on_scale_lattice(e.pattern, {x, 2}) == 0);
        REQUIRE(same(scalatrix_pattern_to_steps(e.pattern, {x, 2}),
                     Vector2i{scalatrix_pattern_to_steps(e.pattern, {x - 1, 2}).x, scalatrix_pattern_to_steps(e.pattern, {x - 1, 2}).y}));
        const scalatrix_address between = scalatrix_pattern_address(e.pattern, {x, 2});
        const scalatrix_address below = scalatrix_pattern_address(e.pattern, {x - 1, 2});
        REQUIRE(between.degree == below.degree);
        REQUIRE(between.alter == below.alter);
        REQUIRE(between.equave == below.equave);
        // But it is no note of the scale.
        REQUIRE(between.in_scale == 0);
    }

    // An address from elsewhere: a label of bounded length, a list of bounded run time.
    char text[8];
    const int length = scalatrix_edo_mos_label(e, {0, 0, 0, 2000000000, 2000000000, 0}, 1, text, sizeof text);
    REQUIRE(length == EdoMos::kMaxSigns + 1 + 3 * EdoMos::kMaxSigns);
    REQUIRE(scalatrix_edos_for_mos(1, 1, 5, 400000, 7, nullptr, 0)
            == static_cast<int>(edosForMos(1, 1, 5, EdoMos::kMaxListEdo).size()));
    REQUIRE(scalatrix_mos_in_edo(400000, 22, 7, nullptr, 0) == 0);
    REQUIRE(scalatrix_mos_in_edo(0, 22, 7, nullptr, 0) == 0);
    REQUIRE(scalatrix_mos_in_edo(-12, 22, 7, nullptr, 0) == 0);
}
