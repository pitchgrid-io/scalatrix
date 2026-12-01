#ifndef SCALATRIX_C_API_H
#define SCALATRIX_C_API_H

#ifdef __cplusplus
extern "C" {
#endif

/* ── Opaque handles ────────────────────────────────────────────────── */

typedef struct scalatrix_mos   scalatrix_mos_t;
typedef struct scalatrix_scale scalatrix_scale_t;

/* ── Plain-data types (C-compatible) ───────────────────────────────── */

typedef struct { int x, y; }       scalatrix_vec2i;
typedef struct { double x, y; }    scalatrix_vec2d;

typedef struct {
    scalatrix_vec2i natural_coord;
    scalatrix_vec2d tuning_coord;
    double          pitch;         /* frequency in Hz */
} scalatrix_node;

/* ── MOS lifecycle ─────────────────────────────────────────────────── */

scalatrix_mos_t* scalatrix_mos_from_params(
    int a, int b, int mode, double equave, double generator, int repetitions);

scalatrix_mos_t* scalatrix_mos_from_g(
    int depth, int mode, double generator, double equave, int repetitions);

void scalatrix_mos_free(scalatrix_mos_t* mos);

/* ── MOS accessors ─────────────────────────────────────────────────── */

int    scalatrix_mos_a(const scalatrix_mos_t* mos);
int    scalatrix_mos_b(const scalatrix_mos_t* mos);
int    scalatrix_mos_n(const scalatrix_mos_t* mos);
int    scalatrix_mos_a0(const scalatrix_mos_t* mos);
int    scalatrix_mos_b0(const scalatrix_mos_t* mos);
int    scalatrix_mos_n0(const scalatrix_mos_t* mos);
int    scalatrix_mos_mode(const scalatrix_mos_t* mos);
int    scalatrix_mos_nL(const scalatrix_mos_t* mos);
int    scalatrix_mos_nS(const scalatrix_mos_t* mos);
int    scalatrix_mos_depth(const scalatrix_mos_t* mos);
int    scalatrix_mos_repetitions(const scalatrix_mos_t* mos);
double scalatrix_mos_equave(const scalatrix_mos_t* mos);
double scalatrix_mos_period(const scalatrix_mos_t* mos);
double scalatrix_mos_generator(const scalatrix_mos_t* mos);
double scalatrix_mos_structure_generator(const scalatrix_mos_t* mos);
double scalatrix_mos_L_fr(const scalatrix_mos_t* mos);
double scalatrix_mos_s_fr(const scalatrix_mos_t* mos);
double scalatrix_mos_chroma_fr(const scalatrix_mos_t* mos);
scalatrix_vec2i scalatrix_mos_L_vec(const scalatrix_mos_t* mos);
scalatrix_vec2i scalatrix_mos_s_vec(const scalatrix_mos_t* mos);
scalatrix_vec2i scalatrix_mos_chroma_vec(const scalatrix_mos_t* mos);
scalatrix_vec2i scalatrix_mos_v_gen(const scalatrix_mos_t* mos);

/* ── MOS mutation ──────────────────────────────────────────────────── */

void scalatrix_mos_adjust_params(
    scalatrix_mos_t* mos,
    int a, int b, int mode, double equave, double generator, int repetitions);


void scalatrix_mos_adjust_tuning_g(
    scalatrix_mos_t* mos, int depth, int mode, double generator, double equave, int repetitions);

/* ── MOS queries ───────────────────────────────────────────────────── */

int  scalatrix_mos_node_in_scale(const scalatrix_mos_t* mos, scalatrix_vec2i v);
int  scalatrix_mos_node_scale_degree(const scalatrix_mos_t* mos, scalatrix_vec2i v);
int  scalatrix_mos_node_equave_nr(const scalatrix_mos_t* mos, scalatrix_vec2i v);
int  scalatrix_mos_node_accidental(const scalatrix_mos_t* mos, scalatrix_vec2i v);

double scalatrix_mos_pitch_height(scalatrix_mos_t* mos, double x, double y);
double scalatrix_mos_coord_to_freq(
    scalatrix_mos_t* mos, double x, double y, double base_freq);

scalatrix_vec2i scalatrix_mos_map_from_mos(
    scalatrix_mos_t* mos, scalatrix_mos_t* other, scalatrix_vec2i v);

/* ── Scale generation ──────────────────────────────────────────────── */

scalatrix_scale_t* scalatrix_mos_generate_mapped_scale(
    const scalatrix_mos_t* mos,
    int steps, double offset, double base_freq, int n_nodes, int root);

scalatrix_scale_t* scalatrix_mos_generate_scale(
    scalatrix_mos_t* mos, double base_freq, int n_nodes, int root);

/* ── Scale lifecycle and access ────────────────────────────────────── */

void   scalatrix_scale_free(scalatrix_scale_t* scale);
int    scalatrix_scale_node_count(const scalatrix_scale_t* scale);
int    scalatrix_scale_root_idx(const scalatrix_scale_t* scale);
double scalatrix_scale_base_freq(const scalatrix_scale_t* scale);

/* Copies node data into caller-provided struct. Returns 0 on success, -1 on out-of-range. */
int scalatrix_scale_get_node(
    const scalatrix_scale_t* scale, int index, scalatrix_node* out);

/* ── The three levels: strip, pattern, EDO (pattern.hpp, edo.hpp) ──── */

/* Plain data, passed by value. Lattice nodes are (generator, period)
 * coordinates. Build a pattern with scalatrix_pattern_make and an EDO MOS
 * with scalatrix_edo_mos_make; read the fields, do not write them. */

typedef struct {
    int equave, period, degree, alter, ups;
    int in_scale;                 /* 0 or 1 */
} scalatrix_address;

typedef struct { double equave, generator; } scalatrix_tuning;

/* The affine map of a strip: x' = a·x + b·y + tx, y' = c·x + d·y + ty.
 * x' is the pitch (log2), and the notes are the nodes with 0 <= y' < 1. */
typedef struct { double a, b, c, d, tx, ty; } scalatrix_strip;

typedef struct {
    int a, b;
    int periods;
    int mode;
    int division, shift;
    int large_is_a;               /* 0 or 1 */
    int ga, gb;
} scalatrix_pattern;

enum { SCALATRIX_GROUP_ON_SCALE = 0, SCALATRIX_GROUP_IN_LARGE = 1, SCALATRIX_GROUP_IN_SMALL = 2 };
typedef struct { int kind, offset, size; } scalatrix_group;

enum { SCALATRIX_EDO_REGULAR = 0, SCALATRIX_EDO_EQUALIZED = 1, SCALATRIX_EDO_COLLAPSED = 2 };
typedef struct {
    int valid;                    /* 0 or 1; the rest only means something if 1 */
    int N, nL, ns, L, s;
    int kind;
    int depth;
    scalatrix_pattern pattern;
    int period_steps, generator_steps;
} scalatrix_edo_mos;

/* Strip */
int    scalatrix_strip_contains(scalatrix_strip strip, scalatrix_vec2i v);
double scalatrix_strip_pitch(scalatrix_strip strip, scalatrix_vec2i v);
void   scalatrix_strip_steps(scalatrix_strip strip, scalatrix_vec2i* first, scalatrix_vec2i* second);
/* Writes up to `capacity` nodes and returns how many the walk has: n, or 0
 * for n < 1 or a strip no walk can follow. root is brought into 0 … n-1. */
int    scalatrix_strip_walk(scalatrix_strip strip, int n, int root, scalatrix_vec2i* out, int capacity);
scalatrix_scale_t* scalatrix_strip_scale(scalatrix_strip strip, double base_freq, int n, int root);

/* Pattern */
scalatrix_pattern scalatrix_pattern_make(
    int a, int b, int mode, int periods, int division, int shift, int large_is_a);
scalatrix_pattern scalatrix_pattern_from_generator(double g, int depth, int mode, int periods);
scalatrix_pattern scalatrix_pattern_from_mos(const scalatrix_mos_t* mos);

int scalatrix_pattern_neutral_mode(scalatrix_pattern p);
scalatrix_vec2i scalatrix_pattern_scale_generator(scalatrix_pattern p);
scalatrix_vec2i scalatrix_pattern_equave(scalatrix_pattern p);
scalatrix_vec2i scalatrix_pattern_large_step(scalatrix_pattern p);
scalatrix_vec2i scalatrix_pattern_small_step(scalatrix_pattern p);
scalatrix_vec2i scalatrix_pattern_chroma(scalatrix_pattern p);

int scalatrix_pattern_on_scale_lattice(scalatrix_pattern p, scalatrix_vec2i node);
int scalatrix_pattern_in_scale(scalatrix_pattern p, scalatrix_vec2i node);
/* For a node of the scale's own lattice (on_scale_lattice). A node between
 * two of its rows answers as the row below it. */
scalatrix_vec2i   scalatrix_pattern_to_steps(scalatrix_pattern p, scalatrix_vec2i node);
scalatrix_vec2i   scalatrix_pattern_to_scale_lattice(scalatrix_pattern p, scalatrix_vec2i node);
scalatrix_address scalatrix_pattern_address(scalatrix_pattern p, scalatrix_vec2i node);
scalatrix_vec2i   scalatrix_pattern_from_steps(scalatrix_pattern p, scalatrix_vec2i steps);
scalatrix_vec2i   scalatrix_pattern_node(scalatrix_pattern p, scalatrix_address address);

scalatrix_strip scalatrix_pattern_strip(scalatrix_pattern p, scalatrix_tuning tuning);
scalatrix_strip scalatrix_pattern_strip_of(
    scalatrix_pattern p, scalatrix_tuning tuning, int classes, int below);

/* EDO. mode < 0 takes the mode without accidentals. */
scalatrix_edo_mos scalatrix_edo_mos_make(int N, int nL, int ns, int L, int s, int mode);

scalatrix_tuning scalatrix_edo_mos_tuning(scalatrix_edo_mos e, double equave);
int scalatrix_edo_mos_pitch(scalatrix_edo_mos e, scalatrix_vec2i node);
int scalatrix_edo_mos_pitch_class(scalatrix_edo_mos e, scalatrix_vec2i node);
scalatrix_vec2i scalatrix_edo_mos_comma(scalatrix_edo_mos e);
scalatrix_vec2i scalatrix_edo_mos_up(scalatrix_edo_mos e);
scalatrix_address scalatrix_edo_mos_address(scalatrix_edo_mos e, scalatrix_vec2i node);
/* Writes up to `capacity` spellings and returns how many there are. */
int scalatrix_edo_mos_spellings(
    scalatrix_edo_mos e, scalatrix_vec2i node, scalatrix_address* out, int capacity);
scalatrix_vec2i scalatrix_edo_mos_node(scalatrix_edo_mos e, scalatrix_address address);
/* UTF-8, 0-terminated, cut between characters to fit `capacity` bytes.
 * Returns the bytes the whole label needs, without the 0. */
int scalatrix_edo_mos_label(
    scalatrix_edo_mos e, scalatrix_address address, int letters, char* out, int capacity);
scalatrix_group scalatrix_edo_mos_group(scalatrix_edo_mos e, int pitch_class);
/* Writes up to `capacity` EDO steps and returns how many notes the scale has. */
int scalatrix_edo_mos_scale_pitches(scalatrix_edo_mos e, int* out, int capacity);
scalatrix_strip scalatrix_edo_mos_full_strip(scalatrix_edo_mos e, int below, double equave);

/* The finder lists. Each writes up to `capacity` rows and returns how
 * many there are; call with capacity 0 to ask for the count. */
int scalatrix_mos_in_edo(int N, int max_notes, int max_depth, scalatrix_edo_mos* out, int capacity);
int scalatrix_edos_for_mos(
    int nL, int ns, int min_edo, int max_edo, int max_depth, scalatrix_edo_mos* out, int capacity);

#ifdef __cplusplus
}
#endif

#endif /* SCALATRIX_C_API_H */
