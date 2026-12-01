//! Raw FFI bindings to the scalatrix C library.
//!
//! These are low-level, unsafe bindings. Prefer the safe `scalatrix` crate.

#![allow(non_camel_case_types)]

use std::os::raw::{c_char, c_int};

/// Opaque MOS handle.
#[repr(C)]
pub struct scalatrix_mos_t {
    _opaque: [u8; 0],
}

/// Opaque Scale handle.
#[repr(C)]
pub struct scalatrix_scale_t {
    _opaque: [u8; 0],
}

/// Integer 2D vector (lattice coordinates).
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct scalatrix_vec2i {
    pub x: c_int,
    pub y: c_int,
}

/// Double-precision 2D vector.
#[repr(C)]
#[derive(Debug, Clone, Copy)]
pub struct scalatrix_vec2d {
    pub x: f64,
    pub y: f64,
}

/// Scale node data.
#[repr(C)]
#[derive(Debug, Clone, Copy)]
pub struct scalatrix_node {
    pub natural_coord: scalatrix_vec2i,
    pub tuning_coord: scalatrix_vec2d,
    pub pitch: f64,
}

/// Where a node sits in the scale. `in_scale` is 0 or 1.
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct scalatrix_address {
    pub equave: c_int,
    pub period: c_int,
    pub degree: c_int,
    pub alter: c_int,
    pub ups: c_int,
    pub in_scale: c_int,
}

#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct scalatrix_tuning {
    pub equave: f64,
    pub generator: f64,
}

/// The affine map of a strip.
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct scalatrix_strip {
    pub a: f64,
    pub b: f64,
    pub c: f64,
    pub d: f64,
    pub tx: f64,
    pub ty: f64,
}

#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct scalatrix_pattern {
    pub a: c_int,
    pub b: c_int,
    pub periods: c_int,
    pub mode: c_int,
    pub division: c_int,
    pub shift: c_int,
    pub large_is_a: c_int,
    pub ga: c_int,
    pub gb: c_int,
}

pub const SCALATRIX_GROUP_ON_SCALE: c_int = 0;
pub const SCALATRIX_GROUP_IN_LARGE: c_int = 1;
pub const SCALATRIX_GROUP_IN_SMALL: c_int = 2;

#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct scalatrix_group {
    pub kind: c_int,
    pub offset: c_int,
    pub size: c_int,
}

pub const SCALATRIX_EDO_REGULAR: c_int = 0;
pub const SCALATRIX_EDO_EQUALIZED: c_int = 1;
pub const SCALATRIX_EDO_COLLAPSED: c_int = 2;

#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct scalatrix_edo_mos {
    pub valid: c_int,
    #[allow(non_snake_case)]
    pub N: c_int,
    #[allow(non_snake_case)]
    pub nL: c_int,
    pub ns: c_int,
    #[allow(non_snake_case)]
    pub L: c_int,
    pub s: c_int,
    pub kind: c_int,
    pub depth: c_int,
    pub pattern: scalatrix_pattern,
    pub period_steps: c_int,
    pub generator_steps: c_int,
}

extern "C" {
    // ── MOS lifecycle ──────────────────────────────────────────────

    pub fn scalatrix_mos_from_params(
        a: c_int, b: c_int, mode: c_int,
        equave: f64, generator: f64, repetitions: c_int,
    ) -> *mut scalatrix_mos_t;

    pub fn scalatrix_mos_from_g(
        depth: c_int, mode: c_int,
        generator: f64, equave: f64, repetitions: c_int,
    ) -> *mut scalatrix_mos_t;

    pub fn scalatrix_mos_free(mos: *mut scalatrix_mos_t);

    // ── MOS accessors ──────────────────────────────────────────────

    pub fn scalatrix_mos_a(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_b(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_n(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_a0(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_b0(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_n0(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_mode(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_nL(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_nS(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_depth(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_repetitions(mos: *const scalatrix_mos_t) -> c_int;
    pub fn scalatrix_mos_equave(mos: *const scalatrix_mos_t) -> f64;
    pub fn scalatrix_mos_period(mos: *const scalatrix_mos_t) -> f64;
    pub fn scalatrix_mos_generator(mos: *const scalatrix_mos_t) -> f64;
    pub fn scalatrix_mos_structure_generator(mos: *const scalatrix_mos_t) -> f64;
    pub fn scalatrix_mos_L_fr(mos: *const scalatrix_mos_t) -> f64;
    pub fn scalatrix_mos_s_fr(mos: *const scalatrix_mos_t) -> f64;
    pub fn scalatrix_mos_chroma_fr(mos: *const scalatrix_mos_t) -> f64;
    pub fn scalatrix_mos_L_vec(mos: *const scalatrix_mos_t) -> scalatrix_vec2i;
    pub fn scalatrix_mos_s_vec(mos: *const scalatrix_mos_t) -> scalatrix_vec2i;
    pub fn scalatrix_mos_chroma_vec(mos: *const scalatrix_mos_t) -> scalatrix_vec2i;
    pub fn scalatrix_mos_v_gen(mos: *const scalatrix_mos_t) -> scalatrix_vec2i;

    // ── MOS mutation ───────────────────────────────────────────────

    pub fn scalatrix_mos_adjust_params(
        mos: *mut scalatrix_mos_t,
        a: c_int, b: c_int, mode: c_int,
        equave: f64, generator: f64, repetitions: c_int,
    );


    pub fn scalatrix_mos_adjust_tuning_g(
        mos: *mut scalatrix_mos_t,
        depth: c_int, mode: c_int, generator: f64, equave: f64, repetitions: c_int,
    );

    // ── MOS queries ────────────────────────────────────────────────

    pub fn scalatrix_mos_node_in_scale(
        mos: *const scalatrix_mos_t, v: scalatrix_vec2i,
    ) -> c_int;

    pub fn scalatrix_mos_node_scale_degree(
        mos: *const scalatrix_mos_t, v: scalatrix_vec2i,
    ) -> c_int;

    pub fn scalatrix_mos_node_equave_nr(
        mos: *const scalatrix_mos_t, v: scalatrix_vec2i,
    ) -> c_int;

    pub fn scalatrix_mos_node_accidental(
        mos: *const scalatrix_mos_t, v: scalatrix_vec2i,
    ) -> c_int;

    pub fn scalatrix_mos_pitch_height(
        mos: *mut scalatrix_mos_t, x: f64, y: f64,
    ) -> f64;

    pub fn scalatrix_mos_coord_to_freq(
        mos: *mut scalatrix_mos_t, x: f64, y: f64, base_freq: f64,
    ) -> f64;

    // ── Scale generation ───────────────────────────────────────────

    pub fn scalatrix_mos_generate_mapped_scale(
        mos: *const scalatrix_mos_t,
        steps: c_int, offset: f64, base_freq: f64, n_nodes: c_int, root: c_int,
    ) -> *mut scalatrix_scale_t;

    pub fn scalatrix_mos_generate_scale(
        mos: *mut scalatrix_mos_t,
        base_freq: f64, n_nodes: c_int, root: c_int,
    ) -> *mut scalatrix_scale_t;

    // ── Scale access ───────────────────────────────────────────────

    pub fn scalatrix_scale_free(scale: *mut scalatrix_scale_t);
    pub fn scalatrix_scale_node_count(scale: *const scalatrix_scale_t) -> c_int;
    pub fn scalatrix_scale_root_idx(scale: *const scalatrix_scale_t) -> c_int;
    pub fn scalatrix_scale_base_freq(scale: *const scalatrix_scale_t) -> f64;

    pub fn scalatrix_scale_get_node(
        scale: *const scalatrix_scale_t, index: c_int, out: *mut scalatrix_node,
    ) -> c_int;

    // ── The three levels: strip, pattern, EDO ──────────────────────

    pub fn scalatrix_strip_contains(strip: scalatrix_strip, v: scalatrix_vec2i) -> c_int;
    pub fn scalatrix_strip_pitch(strip: scalatrix_strip, v: scalatrix_vec2i) -> f64;
    pub fn scalatrix_strip_steps(
        strip: scalatrix_strip, first: *mut scalatrix_vec2i, second: *mut scalatrix_vec2i,
    );
    pub fn scalatrix_strip_walk(
        strip: scalatrix_strip, n: c_int, root: c_int, out: *mut scalatrix_vec2i, capacity: c_int,
    ) -> c_int;
    pub fn scalatrix_strip_scale(
        strip: scalatrix_strip, base_freq: f64, n: c_int, root: c_int,
    ) -> *mut scalatrix_scale_t;

    pub fn scalatrix_pattern_make(
        a: c_int, b: c_int, mode: c_int, periods: c_int, division: c_int, shift: c_int, large_is_a: c_int,
    ) -> scalatrix_pattern;
    pub fn scalatrix_pattern_from_generator(g: f64, depth: c_int, mode: c_int, periods: c_int) -> scalatrix_pattern;
    pub fn scalatrix_pattern_from_mos(mos: *const scalatrix_mos_t) -> scalatrix_pattern;
    pub fn scalatrix_pattern_neutral_mode(p: scalatrix_pattern) -> c_int;
    pub fn scalatrix_pattern_scale_generator(p: scalatrix_pattern) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_equave(p: scalatrix_pattern) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_large_step(p: scalatrix_pattern) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_small_step(p: scalatrix_pattern) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_chroma(p: scalatrix_pattern) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_on_scale_lattice(p: scalatrix_pattern, node: scalatrix_vec2i) -> c_int;
    pub fn scalatrix_pattern_in_scale(p: scalatrix_pattern, node: scalatrix_vec2i) -> c_int;
    pub fn scalatrix_pattern_to_steps(p: scalatrix_pattern, node: scalatrix_vec2i) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_to_scale_lattice(p: scalatrix_pattern, node: scalatrix_vec2i) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_address(p: scalatrix_pattern, node: scalatrix_vec2i) -> scalatrix_address;
    pub fn scalatrix_pattern_from_steps(p: scalatrix_pattern, steps: scalatrix_vec2i) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_node(p: scalatrix_pattern, address: scalatrix_address) -> scalatrix_vec2i;
    pub fn scalatrix_pattern_strip(p: scalatrix_pattern, tuning: scalatrix_tuning) -> scalatrix_strip;
    pub fn scalatrix_pattern_strip_of(
        p: scalatrix_pattern, tuning: scalatrix_tuning, classes: c_int, below: c_int,
    ) -> scalatrix_strip;

    pub fn scalatrix_edo_mos_make(
        n: c_int, n_large: c_int, n_small: c_int, large: c_int, small: c_int, mode: c_int,
    ) -> scalatrix_edo_mos;
    pub fn scalatrix_edo_mos_tuning(e: scalatrix_edo_mos, equave: f64) -> scalatrix_tuning;
    pub fn scalatrix_edo_mos_pitch(e: scalatrix_edo_mos, node: scalatrix_vec2i) -> c_int;
    pub fn scalatrix_edo_mos_pitch_class(e: scalatrix_edo_mos, node: scalatrix_vec2i) -> c_int;
    pub fn scalatrix_edo_mos_comma(e: scalatrix_edo_mos) -> scalatrix_vec2i;
    pub fn scalatrix_edo_mos_up(e: scalatrix_edo_mos) -> scalatrix_vec2i;
    pub fn scalatrix_edo_mos_address(e: scalatrix_edo_mos, node: scalatrix_vec2i) -> scalatrix_address;
    pub fn scalatrix_edo_mos_spellings(
        e: scalatrix_edo_mos, node: scalatrix_vec2i, out: *mut scalatrix_address, capacity: c_int,
    ) -> c_int;
    pub fn scalatrix_edo_mos_node(e: scalatrix_edo_mos, address: scalatrix_address) -> scalatrix_vec2i;
    pub fn scalatrix_edo_mos_label(
        e: scalatrix_edo_mos, address: scalatrix_address, letters: c_int, out: *mut c_char, capacity: c_int,
    ) -> c_int;
    pub fn scalatrix_edo_mos_group(e: scalatrix_edo_mos, pitch_class: c_int) -> scalatrix_group;
    pub fn scalatrix_edo_mos_scale_pitches(e: scalatrix_edo_mos, out: *mut c_int, capacity: c_int) -> c_int;
    pub fn scalatrix_edo_mos_full_strip(e: scalatrix_edo_mos, below: c_int, equave: f64) -> scalatrix_strip;

    pub fn scalatrix_mos_in_edo(
        n: c_int, max_notes: c_int, max_depth: c_int, out: *mut scalatrix_edo_mos, capacity: c_int,
    ) -> c_int;
    pub fn scalatrix_edos_for_mos(
        n_large: c_int, n_small: c_int, min_edo: c_int, max_edo: c_int, max_depth: c_int,
        out: *mut scalatrix_edo_mos, capacity: c_int,
    ) -> c_int;
}
