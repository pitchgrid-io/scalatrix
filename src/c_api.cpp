#include "scalatrix/c_api.h"
#include "scalatrix/mos.hpp"
#include "scalatrix/scale.hpp"
#include "scalatrix/pattern.hpp"
#include "scalatrix/edo.hpp"

#include <cstring>
#include <string>
#include <vector>

using namespace scalatrix;

/* ── helpers ───────────────────────────────────────────────────────── */

static scalatrix_vec2i to_c(Vector2i v) { return {v.x, v.y}; }
static Vector2i from_c(scalatrix_vec2i v) { return {v.x, v.y}; }

/* ── MOS lifecycle ─────────────────────────────────────────────────── */

scalatrix_mos_t* scalatrix_mos_from_params(
    int a, int b, int mode, double equave, double generator, int repetitions)
{
    auto* mos = new MOS(a * repetitions, b * repetitions, mode, equave, generator);
    return reinterpret_cast<scalatrix_mos_t*>(mos);
}

scalatrix_mos_t* scalatrix_mos_from_g(
    int depth, int mode, double generator, double equave, int repetitions)
{
    auto* mos = new MOS(MOS::fromG(depth, mode, generator, equave, repetitions));
    return reinterpret_cast<scalatrix_mos_t*>(mos);
}

void scalatrix_mos_free(scalatrix_mos_t* mos) {
    delete reinterpret_cast<MOS*>(mos);
}

/* ── MOS accessors ─────────────────────────────────────────────────── */

#define MOS_PTR(p) reinterpret_cast<const MOS*>(p)
#define MOS_MUT(p) reinterpret_cast<MOS*>(p)

int    scalatrix_mos_a(const scalatrix_mos_t* m)           { return MOS_PTR(m)->a; }
int    scalatrix_mos_b(const scalatrix_mos_t* m)           { return MOS_PTR(m)->b; }
int    scalatrix_mos_n(const scalatrix_mos_t* m)           { return MOS_PTR(m)->n; }
int    scalatrix_mos_a0(const scalatrix_mos_t* m)          { return MOS_PTR(m)->a0; }
int    scalatrix_mos_b0(const scalatrix_mos_t* m)          { return MOS_PTR(m)->b0; }
int    scalatrix_mos_n0(const scalatrix_mos_t* m)          { return MOS_PTR(m)->n0; }
int    scalatrix_mos_mode(const scalatrix_mos_t* m)        { return MOS_PTR(m)->mode; }
int    scalatrix_mos_nL(const scalatrix_mos_t* m)          { return MOS_PTR(m)->nL; }
int    scalatrix_mos_nS(const scalatrix_mos_t* m)          { return MOS_PTR(m)->nS; }
int    scalatrix_mos_depth(const scalatrix_mos_t* m)       { return MOS_PTR(m)->depth; }
int    scalatrix_mos_repetitions(const scalatrix_mos_t* m) { return MOS_PTR(m)->repetitions; }
double scalatrix_mos_equave(const scalatrix_mos_t* m)      { return MOS_PTR(m)->equave; }
double scalatrix_mos_period(const scalatrix_mos_t* m)      { return MOS_PTR(m)->period; }
double scalatrix_mos_generator(const scalatrix_mos_t* m)   { return MOS_PTR(m)->generator; }
double scalatrix_mos_structure_generator(const scalatrix_mos_t* m) { return MOS_PTR(m)->structure_generator; }
double scalatrix_mos_L_fr(const scalatrix_mos_t* m)        { return MOS_PTR(m)->L_fr; }
double scalatrix_mos_s_fr(const scalatrix_mos_t* m)        { return MOS_PTR(m)->s_fr; }
double scalatrix_mos_chroma_fr(const scalatrix_mos_t* m)   { return MOS_PTR(m)->chroma_fr; }

scalatrix_vec2i scalatrix_mos_L_vec(const scalatrix_mos_t* m)      { return to_c(MOS_PTR(m)->L_vec); }
scalatrix_vec2i scalatrix_mos_s_vec(const scalatrix_mos_t* m)      { return to_c(MOS_PTR(m)->s_vec); }
scalatrix_vec2i scalatrix_mos_chroma_vec(const scalatrix_mos_t* m) { return to_c(MOS_PTR(m)->chroma_vec); }
scalatrix_vec2i scalatrix_mos_v_gen(const scalatrix_mos_t* m)      { return to_c(MOS_PTR(m)->v_gen); }

/* ── MOS mutation ──────────────────────────────────────────────────── */

void scalatrix_mos_adjust_params(
    scalatrix_mos_t* mos,
    int a, int b, int mode, double equave, double generator, int repetitions)
{
    MOS_MUT(mos)->adjustParams(a, b, mode, equave, generator, repetitions);
}


void scalatrix_mos_adjust_tuning_g(
    scalatrix_mos_t* mos, int depth, int mode, double generator, double equave, int repetitions)
{
    MOS_MUT(mos)->adjustTuningG(depth, mode, generator, equave, repetitions);
}

/* ── MOS queries ───────────────────────────────────────────────────── */

int scalatrix_mos_node_in_scale(const scalatrix_mos_t* m, scalatrix_vec2i v) {
    return MOS_PTR(m)->nodeInScale(from_c(v)) ? 1 : 0;
}

int scalatrix_mos_node_scale_degree(const scalatrix_mos_t* m, scalatrix_vec2i v) {
    return MOS_PTR(m)->nodeScaleDegree(from_c(v));
}

int scalatrix_mos_node_equave_nr(const scalatrix_mos_t* m, scalatrix_vec2i v) {
    return MOS_PTR(m)->nodeEquaveNr(from_c(v));
}

int scalatrix_mos_node_accidental(const scalatrix_mos_t* m, scalatrix_vec2i v) {
    return MOS_PTR(m)->nodeAccidental(from_c(v));
}

double scalatrix_mos_pitch_height(scalatrix_mos_t* mos, double x, double y) {
    return MOS_MUT(mos)->pitchHeight(x, y);
}

double scalatrix_mos_coord_to_freq(
    scalatrix_mos_t* mos, double x, double y, double base_freq)
{
    return MOS_MUT(mos)->coordToFreq(x, y, base_freq);
}

scalatrix_vec2i scalatrix_mos_map_from_mos(
    scalatrix_mos_t* mos, scalatrix_mos_t* other, scalatrix_vec2i v)
{
    return to_c(MOS_MUT(mos)->mapFromMOS(*MOS_MUT(other), from_c(v)));
}

/* ── Scale generation ──────────────────────────────────────────────── */

scalatrix_scale_t* scalatrix_mos_generate_mapped_scale(
    const scalatrix_mos_t* mos,
    int steps, double offset, double base_freq, int n_nodes, int root)
{
    auto scale = MOS_PTR(mos)->generateMappedScale(steps, offset, base_freq, n_nodes, root);
    return reinterpret_cast<scalatrix_scale_t*>(new Scale(std::move(scale)));
}

scalatrix_scale_t* scalatrix_mos_generate_scale(
    scalatrix_mos_t* mos, double base_freq, int n_nodes, int root)
{
    auto scale = MOS_MUT(mos)->generateScaleFromMOS(base_freq, n_nodes, root);
    return reinterpret_cast<scalatrix_scale_t*>(new Scale(std::move(scale)));
}

/* ── Scale lifecycle and access ────────────────────────────────────── */

#define SCALE_PTR(p) reinterpret_cast<const Scale*>(p)

void scalatrix_scale_free(scalatrix_scale_t* scale) {
    delete reinterpret_cast<Scale*>(scale);
}

int scalatrix_scale_node_count(const scalatrix_scale_t* s) {
    return static_cast<int>(SCALE_PTR(s)->getNodes().size());
}

int scalatrix_scale_root_idx(const scalatrix_scale_t* s) {
    return SCALE_PTR(s)->getRootIdx();
}

double scalatrix_scale_base_freq(const scalatrix_scale_t* s) {
    return SCALE_PTR(s)->getBaseFreq();
}

int scalatrix_scale_get_node(
    const scalatrix_scale_t* s, int index, scalatrix_node* out)
{
    const auto& nodes = SCALE_PTR(s)->getNodes();
    if (index < 0 || index >= static_cast<int>(nodes.size()))
        return -1;
    const Node& n = nodes[index];
    out->natural_coord = to_c(n.natural_coord);
    out->tuning_coord  = {n.tuning_coord.x, n.tuning_coord.y};
    out->pitch         = n.pitch;
    return 0;
}


/* ── The three levels ──────────────────────────────────────────────── */

static Strip from_c(scalatrix_strip s) {
    Strip out;
    out.A = AffineTransform(s.a, s.b, s.c, s.d, s.tx, s.ty);
    return out;
}
static scalatrix_strip to_c(const Strip& s) {
    return {s.A.a, s.A.b, s.A.c, s.A.d, s.A.tx, s.A.ty};
}
static Address from_c(scalatrix_address a) {
    Address out;
    out.equave = a.equave;
    out.period = a.period;
    out.degree = a.degree;
    out.alter = a.alter;
    out.ups = a.ups;
    out.inScale = a.in_scale != 0;
    return out;
}
static scalatrix_address to_c(const Address& a) {
    return {a.equave, a.period, a.degree, a.alter, a.ups, a.inScale ? 1 : 0};
}
static Pattern from_c(scalatrix_pattern p) {
    // Through make(), so a struct filled by hand cannot divide by zero.
    return Pattern::make(p.a < 1 ? 1 : p.a, p.b < 1 ? 1 : p.b, p.mode, p.periods < 1 ? 1 : p.periods,
                         p.division < 1 ? 1 : p.division, p.shift, p.large_is_a != 0);
}
static scalatrix_pattern to_c(const Pattern& p) {
    return {p.a, p.b, p.periods, p.mode, p.division, p.shift, p.largeIsA ? 1 : 0, p.ga, p.gb};
}
static Tuning from_c(scalatrix_tuning t) { return Tuning{t.equave, t.generator}; }
static scalatrix_edo_mos to_c(const EdoMos& e) {
    return {e.valid ? 1 : 0, e.N, e.nL, e.ns, e.L, e.s, static_cast<int>(e.kind), e.depth,
            to_c(e.pattern), e.periodSteps, e.generatorSteps};
}
static EdoMos from_c(scalatrix_edo_mos e) {
    // Built again from its numbers: every derived member is the library's.
    if (!e.valid)
        return EdoMos{};
    return EdoMos::make(e.N, e.nL, e.ns, e.L, e.s, e.pattern.mode);
}
template <typename T, typename C, typename F>
static int copy_out(const std::vector<T>& from, C* out, int capacity, F convert) {
    const int n = static_cast<int>(from.size());
    if (out != nullptr)
        for (int i = 0; i < n && i < capacity; ++i)
            out[i] = convert(from[static_cast<size_t>(i)]);
    return n;
}

int scalatrix_strip_contains(scalatrix_strip s, scalatrix_vec2i v) { return from_c(s).contains(from_c(v)) ? 1 : 0; }
double scalatrix_strip_pitch(scalatrix_strip s, scalatrix_vec2i v) { return from_c(s).pitch(from_c(v)); }
void scalatrix_strip_steps(scalatrix_strip s, scalatrix_vec2i* first, scalatrix_vec2i* second) {
    const auto steps = from_c(s).steps();
    if (first != nullptr) *first = to_c(steps.first);
    if (second != nullptr) *second = to_c(steps.second);
}
int scalatrix_strip_walk(scalatrix_strip s, int n, int root, scalatrix_vec2i* out, int capacity) {
    return copy_out(from_c(s).walk(n, root), out, capacity, [](Vector2i v) { return to_c(v); });
}
scalatrix_scale_t* scalatrix_strip_scale(scalatrix_strip s, double base_freq, int n, int root) {
    return reinterpret_cast<scalatrix_scale_t*>(new Scale(from_c(s).scale(base_freq, n, root)));
}

scalatrix_pattern scalatrix_pattern_make(
    int a, int b, int mode, int periods, int division, int shift, int large_is_a)
{
    if (a < 1) a = 1;
    if (b < 1) b = 1;
    if (periods < 1) periods = 1;
    if (division < 1) division = 1;
    return to_c(Pattern::make(a, b, mode, periods, division, shift, large_is_a != 0));
}
scalatrix_pattern scalatrix_pattern_from_generator(double g, int depth, int mode, int periods) {
    return to_c(Pattern::fromGenerator(g, depth, mode, periods < 1 ? 1 : periods));
}
scalatrix_pattern scalatrix_pattern_from_mos(const scalatrix_mos_t* mos) {
    return to_c(Pattern::fromMOS(*MOS_PTR(mos)));
}

int scalatrix_pattern_neutral_mode(scalatrix_pattern p) { return from_c(p).neutralMode(); }
scalatrix_vec2i scalatrix_pattern_scale_generator(scalatrix_pattern p) { return to_c(from_c(p).scaleGenerator()); }
scalatrix_vec2i scalatrix_pattern_equave(scalatrix_pattern p) { return to_c(from_c(p).equave()); }
scalatrix_vec2i scalatrix_pattern_large_step(scalatrix_pattern p) { return to_c(from_c(p).largeStep()); }
scalatrix_vec2i scalatrix_pattern_small_step(scalatrix_pattern p) { return to_c(from_c(p).smallStep()); }
scalatrix_vec2i scalatrix_pattern_chroma(scalatrix_pattern p) { return to_c(from_c(p).chroma()); }

int scalatrix_pattern_on_scale_lattice(scalatrix_pattern p, scalatrix_vec2i node) {
    return from_c(p).onScaleLattice(from_c(node)) ? 1 : 0;
}
int scalatrix_pattern_in_scale(scalatrix_pattern p, scalatrix_vec2i node) {
    return from_c(p).inScale(from_c(node)) ? 1 : 0;
}
scalatrix_vec2i scalatrix_pattern_to_steps(scalatrix_pattern p, scalatrix_vec2i node) {
    return to_c(from_c(p).toSteps(from_c(node)));
}
scalatrix_vec2i scalatrix_pattern_to_scale_lattice(scalatrix_pattern p, scalatrix_vec2i node) {
    return to_c(from_c(p).toScaleLattice(from_c(node)));
}
scalatrix_address scalatrix_pattern_address(scalatrix_pattern p, scalatrix_vec2i node) {
    return to_c(from_c(p).address(from_c(node)));
}
scalatrix_vec2i scalatrix_pattern_from_steps(scalatrix_pattern p, scalatrix_vec2i steps) {
    return to_c(from_c(p).fromSteps(from_c(steps)));
}
scalatrix_vec2i scalatrix_pattern_node(scalatrix_pattern p, scalatrix_address address) {
    return to_c(from_c(p).node(from_c(address)));
}
scalatrix_strip scalatrix_pattern_strip(scalatrix_pattern p, scalatrix_tuning tuning) {
    return to_c(from_c(p).strip(from_c(tuning)));
}
scalatrix_strip scalatrix_pattern_strip_of(scalatrix_pattern p, scalatrix_tuning tuning, int classes, int below) {
    return to_c(from_c(p).strip(from_c(tuning), classes < 1 ? 1 : classes, below));
}

scalatrix_edo_mos scalatrix_edo_mos_make(int N, int nL, int ns, int L, int s, int mode) {
    return to_c(EdoMos::make(N, nL, ns, L, s, mode));
}
scalatrix_tuning scalatrix_edo_mos_tuning(scalatrix_edo_mos e, double equave) {
    const EdoMos m = from_c(e);
    if (!m.valid) return {equave, 0.5};
    const Tuning t = m.tuning(equave);
    return {t.equave, t.generator};
}
int scalatrix_edo_mos_pitch(scalatrix_edo_mos e, scalatrix_vec2i node) {
    const EdoMos m = from_c(e);
    return m.valid ? m.pitch(from_c(node)) : 0;
}
int scalatrix_edo_mos_pitch_class(scalatrix_edo_mos e, scalatrix_vec2i node) {
    const EdoMos m = from_c(e);
    return m.valid ? m.pitchClass(from_c(node)) : 0;
}
scalatrix_vec2i scalatrix_edo_mos_comma(scalatrix_edo_mos e) {
    const EdoMos m = from_c(e);
    return m.valid ? to_c(m.comma()) : scalatrix_vec2i{0, 0};
}
scalatrix_vec2i scalatrix_edo_mos_up(scalatrix_edo_mos e) {
    const EdoMos m = from_c(e);
    return m.valid ? to_c(m.up()) : scalatrix_vec2i{0, 0};
}
scalatrix_address scalatrix_edo_mos_address(scalatrix_edo_mos e, scalatrix_vec2i node) {
    const EdoMos m = from_c(e);
    return m.valid ? to_c(m.address(from_c(node))) : scalatrix_address{0, 0, 0, 0, 0, 0};
}
int scalatrix_edo_mos_spellings(scalatrix_edo_mos e, scalatrix_vec2i node, scalatrix_address* out, int capacity) {
    const EdoMos m = from_c(e);
    if (!m.valid) return 0;
    return copy_out(m.spellings(from_c(node)), out, capacity, [](const Address& a) { return to_c(a); });
}
scalatrix_vec2i scalatrix_edo_mos_node(scalatrix_edo_mos e, scalatrix_address address) {
    const EdoMos m = from_c(e);
    return m.valid ? to_c(m.node(from_c(address))) : scalatrix_vec2i{0, 0};
}
int scalatrix_edo_mos_label(scalatrix_edo_mos e, scalatrix_address address, int letters, char* out, int capacity) {
    const EdoMos m = from_c(e);
    const std::string label = m.valid ? m.label(from_c(address), letters != 0) : std::string();
    if (out != nullptr && capacity > 0) {
        size_t n = label.size() < static_cast<size_t>(capacity - 1) ? label.size() : static_cast<size_t>(capacity - 1);
        // Not inside a character: UTF-8 continuation bytes are 10xxxxxx.
        while (n > 0 && n < label.size() && (static_cast<unsigned char>(label[n]) & 0xC0) == 0x80)
            --n;
        std::memcpy(out, label.data(), n);
        out[n] = 0;
    }
    return static_cast<int>(label.size());
}
scalatrix_group scalatrix_edo_mos_group(scalatrix_edo_mos e, int pitch_class) {
    const EdoMos m = from_c(e);
    if (!m.valid) return {0, 0, 0};
    const Group g = m.group(pitch_class);
    return {static_cast<int>(g.kind), g.offset, g.size};
}
int scalatrix_edo_mos_scale_pitches(scalatrix_edo_mos e, int* out, int capacity) {
    const EdoMos m = from_c(e);
    if (!m.valid) return 0;
    return copy_out(m.scalePitches(), out, capacity, [](int v) { return v; });
}
scalatrix_strip scalatrix_edo_mos_full_strip(scalatrix_edo_mos e, int below, double equave) {
    const EdoMos m = from_c(e);
    return m.valid ? to_c(m.fullStrip(below, equave)) : scalatrix_strip{1, 0, 0, 1, 0, 0};
}

int scalatrix_mos_in_edo(int N, int max_notes, int max_depth, scalatrix_edo_mos* out, int capacity) {
    return copy_out(mosInEdo(N, max_notes, max_depth), out, capacity, [](const EdoMos& e) { return to_c(e); });
}
int scalatrix_edos_for_mos(int nL, int ns, int min_edo, int max_edo, int max_depth, scalatrix_edo_mos* out, int capacity) {
    return copy_out(edosForMos(nL, ns, min_edo, max_edo, max_depth), out, capacity, [](const EdoMos& e) { return to_c(e); });
}
