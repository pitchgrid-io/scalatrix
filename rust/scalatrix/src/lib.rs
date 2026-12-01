//! Safe Rust bindings to the scalatrix microtonal scale library.
//!
//! Scalatrix provides Moment of Symmetry (MOS) scale generation and mapping,
//! the mathematical foundation of the PitchGrid framework.
//!
//! # Quick start
//!
//! ```rust
//! use scalatrix::{Mos, Vec2i};
//!
//! // Create a standard diatonic scale: 5 large + 2 small steps
//! let mos = Mos::from_params(5, 2, 0, 1.0, 0.583333, 1);
//!
//! // Generate MIDI-mapped scale (128 notes, root at index 60)
//! let scale = mos.generate_mapped_scale(12, 1.0, 261.63, 128, 60);
//!
//! // Access nodes
//! for node in scale.nodes() {
//!     println!("({}, {}) -> {:.2} Hz",
//!         node.natural_coord.x, node.natural_coord.y, node.pitch);
//! }
//! ```

use scalatrix_sys as ffi;

/// Integer 2D vector representing lattice coordinates.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Vec2i {
    pub x: i32,
    pub y: i32,
}

impl Vec2i {
    pub fn new(x: i32, y: i32) -> Self {
        Self { x, y }
    }
}

impl From<ffi::scalatrix_vec2i> for Vec2i {
    fn from(v: ffi::scalatrix_vec2i) -> Self {
        Self { x: v.x, y: v.y }
    }
}

impl From<Vec2i> for ffi::scalatrix_vec2i {
    fn from(v: Vec2i) -> Self {
        ffi::scalatrix_vec2i { x: v.x, y: v.y }
    }
}

/// Double-precision 2D vector.
#[derive(Debug, Clone, Copy)]
pub struct Vec2d {
    pub x: f64,
    pub y: f64,
}

impl From<ffi::scalatrix_vec2d> for Vec2d {
    fn from(v: ffi::scalatrix_vec2d) -> Self {
        Self { x: v.x, y: v.y }
    }
}

/// A scale node: lattice coordinate + tuning coordinate + pitch.
#[derive(Debug, Clone, Copy)]
pub struct Node {
    /// Integer coordinates in the scale's natural 2D lattice.
    pub natural_coord: Vec2i,
    /// Floating-point coordinates in tuning space.
    pub tuning_coord: Vec2d,
    /// Frequency in Hz.
    pub pitch: f64,
}

/// Moment of Symmetry scale system.
///
/// Defines a generalized diatonic scale on a 2D lattice, parameterized by:
/// - **(a, b)**: counts of large and small intervals (coprime pair)
/// - **mode**: rotation index within the scale
/// - **equave**: log2 frequency ratio of the interval of equivalence
/// - **generator**: generator interval as a fraction of the period (0..1)
pub struct Mos {
    ptr: *mut ffi::scalatrix_mos_t,
}

// SAFETY: The C++ MOS object has no thread-local state.
unsafe impl Send for Mos {}

impl Drop for Mos {
    fn drop(&mut self) {
        unsafe { ffi::scalatrix_mos_free(self.ptr) }
    }
}

impl Mos {
    /// Create a MOS from explicit structure parameters.
    ///
    /// - `a`, `b`: interval counts (coprime pair defining the scale structure)
    /// - `mode`: mode index (rotation)
    /// - `equave`: log2 frequency ratio of the equave (1.0 = octave)
    /// - `generator`: generator as fraction of period (e.g. 0.583 ≈ 7/12 for diatonic)
    /// - `repetitions`: number of period repetitions per equave
    pub fn from_params(a: i32, b: i32, mode: i32, equave: f64, generator: f64, repetitions: i32) -> Self {
        let ptr = unsafe {
            ffi::scalatrix_mos_from_params(a, b, mode, equave, generator, repetitions)
        };
        assert!(!ptr.is_null(), "scalatrix_mos_from_params returned null");
        Self { ptr }
    }

    /// Create a MOS by specifying depth in the coprime tree and a generator value.
    ///
    /// The (a, b) pair is determined by walking the Stern-Brocot tree to the
    /// given depth using the generator to choose left/right at each level.
    pub fn from_g(depth: i32, mode: i32, generator: f64, equave: f64, repetitions: i32) -> Self {
        let ptr = unsafe {
            ffi::scalatrix_mos_from_g(depth, mode, generator, equave, repetitions)
        };
        assert!(!ptr.is_null(), "scalatrix_mos_from_g returned null");
        Self { ptr }
    }

    // ── Accessors ──────────────────────────────────────────────────

    /// Number of intervals of type A.
    pub fn a(&self) -> i32 { unsafe { ffi::scalatrix_mos_a(self.ptr) } }
    /// Number of intervals of type B.
    pub fn b(&self) -> i32 { unsafe { ffi::scalatrix_mos_b(self.ptr) } }
    /// Total scale size (a + b).
    pub fn n(&self) -> i32 { unsafe { ffi::scalatrix_mos_n(self.ptr) } }
    /// Coprime A count (a / repetitions).
    pub fn a0(&self) -> i32 { unsafe { ffi::scalatrix_mos_a0(self.ptr) } }
    /// Coprime B count (b / repetitions).
    pub fn b0(&self) -> i32 { unsafe { ffi::scalatrix_mos_b0(self.ptr) } }
    /// Coprime scale size (n / repetitions).
    pub fn n0(&self) -> i32 { unsafe { ffi::scalatrix_mos_n0(self.ptr) } }
    /// Mode index.
    pub fn mode(&self) -> i32 { unsafe { ffi::scalatrix_mos_mode(self.ptr) } }
    /// Count of large intervals.
    pub fn n_large(&self) -> i32 { unsafe { ffi::scalatrix_mos_nL(self.ptr) } }
    /// Count of small intervals.
    pub fn n_small(&self) -> i32 { unsafe { ffi::scalatrix_mos_nS(self.ptr) } }
    /// Depth in coprime tree.
    pub fn depth(&self) -> i32 { unsafe { ffi::scalatrix_mos_depth(self.ptr) } }
    /// Number of period repetitions per equave.
    pub fn repetitions(&self) -> i32 { unsafe { ffi::scalatrix_mos_repetitions(self.ptr) } }
    /// log2 frequency ratio of equave.
    pub fn equave(&self) -> f64 { unsafe { ffi::scalatrix_mos_equave(self.ptr) } }
    /// log2 frequency ratio of period.
    pub fn period(&self) -> f64 { unsafe { ffi::scalatrix_mos_period(self.ptr) } }
    /// Generator (tuning) as fraction of period.
    pub fn generator(&self) -> f64 { unsafe { ffi::scalatrix_mos_generator(self.ptr) } }
    /// Structure generator (frozen when structure is locked).
    pub fn structure_generator(&self) -> f64 { unsafe { ffi::scalatrix_mos_structure_generator(self.ptr) } }
    /// log2 frequency ratio of the large interval.
    pub fn large_step_ratio(&self) -> f64 { unsafe { ffi::scalatrix_mos_L_fr(self.ptr) } }
    /// log2 frequency ratio of the small interval.
    pub fn small_step_ratio(&self) -> f64 { unsafe { ffi::scalatrix_mos_s_fr(self.ptr) } }
    /// log2 frequency ratio of the chroma (L - s).
    pub fn chroma_ratio(&self) -> f64 { unsafe { ffi::scalatrix_mos_chroma_fr(self.ptr) } }
    /// Lattice vector for the large interval.
    pub fn large_vec(&self) -> Vec2i { unsafe { ffi::scalatrix_mos_L_vec(self.ptr) }.into() }
    /// Lattice vector for the small interval.
    pub fn small_vec(&self) -> Vec2i { unsafe { ffi::scalatrix_mos_s_vec(self.ptr) }.into() }
    /// Lattice vector for the chroma.
    pub fn chroma_vec(&self) -> Vec2i { unsafe { ffi::scalatrix_mos_chroma_vec(self.ptr) }.into() }
    /// Generator vector in lattice coordinates.
    pub fn gen_vec(&self) -> Vec2i { unsafe { ffi::scalatrix_mos_v_gen(self.ptr) }.into() }

    // ── Mutation ───────────────────────────────────────────────────

    /// Change both structure and tuning parameters.
    pub fn adjust_params(&mut self, a: i32, b: i32, mode: i32, equave: f64, generator: f64, repetitions: i32) {
        unsafe {
            ffi::scalatrix_mos_adjust_params(self.ptr, a, b, mode, equave, generator, repetitions);
        }
    }


    /// Like `adjust_g`, but only changes the tuning generator.
    /// The structure generator stays frozen, so the Stern-Brocot tree walk
    /// uses the original generator to determine (a, b).
    pub fn adjust_tuning_g(&mut self, depth: i32, mode: i32, generator: f64, equave: f64, repetitions: i32) {
        unsafe { ffi::scalatrix_mos_adjust_tuning_g(self.ptr, depth, mode, generator, equave, repetitions) }
    }

    // ── Queries ────────────────────────────────────────────────────

    /// Check if a lattice coordinate is within the current scale.
    pub fn node_in_scale(&self, v: Vec2i) -> bool {
        unsafe { ffi::scalatrix_mos_node_in_scale(self.ptr, v.into()) != 0 }
    }

    /// Get the scale degree (0..n-1) for a lattice coordinate.
    pub fn node_scale_degree(&self, v: Vec2i) -> i32 {
        unsafe { ffi::scalatrix_mos_node_scale_degree(self.ptr, v.into()) }
    }

    /// Get the equave number for a lattice coordinate.
    pub fn node_equave_nr(&self, v: Vec2i) -> i32 {
        unsafe { ffi::scalatrix_mos_node_equave_nr(self.ptr, v.into()) }
    }

    /// Get the accidental count (positive=sharp, negative=flat).
    pub fn node_accidental(&self, v: Vec2i) -> i32 {
        unsafe { ffi::scalatrix_mos_node_accidental(self.ptr, v.into()) }
    }

    /// Pitch height in log2 frequency units (x-component of impliedAffine * (x, y)).
    pub fn pitch_height(&mut self, x: f64, y: f64) -> f64 {
        unsafe { ffi::scalatrix_mos_pitch_height(self.ptr, x, y) }
    }

    /// Convert lattice coordinates to frequency.
    pub fn coord_to_freq(&mut self, x: f64, y: f64, base_freq: f64) -> f64 {
        unsafe { ffi::scalatrix_mos_coord_to_freq(self.ptr, x, y, base_freq) }
    }

    // ── Scale generation ───────────────────────────────────────────

    /// Generate a MIDI-mapped scale.
    ///
    /// This is the canonical method for computing MIDI note assignments.
    /// It applies a squeeze transform to map the MOS lattice onto a linear
    /// scale with the given number of steps.
    ///
    /// - `steps`: number of EDO steps (e.g. 12 for 12-TET mapping)
    /// - `offset`: mode offset within the mapping
    /// - `base_freq`: frequency of the root note in Hz
    /// - `n_nodes`: total number of scale nodes (typically 128 for MIDI)
    /// - `root`: index of the root node (typically 60 for middle C)
    pub fn generate_mapped_scale(&self, steps: i32, offset: f64, base_freq: f64, n_nodes: i32, root: i32) -> Scale {
        let ptr = unsafe {
            ffi::scalatrix_mos_generate_mapped_scale(self.ptr, steps, offset, base_freq, n_nodes, root)
        };
        assert!(!ptr.is_null(), "scalatrix_mos_generate_mapped_scale returned null");
        Scale { ptr }
    }

    /// Generate a scale directly from MOS structure.
    pub fn generate_scale(&mut self, base_freq: f64, n_nodes: i32, root: i32) -> Scale {
        let ptr = unsafe {
            ffi::scalatrix_mos_generate_scale(self.ptr, base_freq, n_nodes, root)
        };
        assert!(!ptr.is_null(), "scalatrix_mos_generate_scale returned null");
        Scale { ptr }
    }
}

impl std::fmt::Debug for Mos {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("Mos")
            .field("a", &self.a())
            .field("b", &self.b())
            .field("mode", &self.mode())
            .field("generator", &self.generator())
            .field("equave", &self.equave())
            .finish()
    }
}

impl std::fmt::Display for Mos {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{}L {}s (mode {})", self.n_large(), self.n_small(), self.mode())
    }
}

/// A generated scale: an ordered collection of nodes mapping lattice
/// coordinates to pitches.
pub struct Scale {
    ptr: *mut ffi::scalatrix_scale_t,
}

unsafe impl Send for Scale {}

impl Drop for Scale {
    fn drop(&mut self) {
        unsafe { ffi::scalatrix_scale_free(self.ptr) }
    }
}

impl Scale {
    /// Number of nodes in the scale.
    pub fn len(&self) -> usize {
        unsafe { ffi::scalatrix_scale_node_count(self.ptr) as usize }
    }

    /// Whether the scale is empty.
    pub fn is_empty(&self) -> bool {
        self.len() == 0
    }

    /// Index of the root node.
    pub fn root_idx(&self) -> usize {
        unsafe { ffi::scalatrix_scale_root_idx(self.ptr) as usize }
    }

    /// Base frequency.
    pub fn base_freq(&self) -> f64 {
        unsafe { ffi::scalatrix_scale_base_freq(self.ptr) }
    }

    /// Get a single node by index.
    pub fn node(&self, index: usize) -> Option<Node> {
        let mut raw = ffi::scalatrix_node {
            natural_coord: ffi::scalatrix_vec2i { x: 0, y: 0 },
            tuning_coord: ffi::scalatrix_vec2d { x: 0.0, y: 0.0 },
            pitch: 0.0,
        };
        let ret = unsafe { ffi::scalatrix_scale_get_node(self.ptr, index as i32, &mut raw) };
        if ret != 0 {
            return None;
        }
        Some(Node {
            natural_coord: raw.natural_coord.into(),
            tuning_coord: raw.tuning_coord.into(),
            pitch: raw.pitch,
        })
    }

    /// Collect all nodes into a Vec.
    pub fn nodes(&self) -> Vec<Node> {
        (0..self.len()).filter_map(|i| self.node(i)).collect()
    }

    /// Build a lookup table from natural coordinate to scale index.
    ///
    /// This is the primary data structure downstream apps need for
    /// mapping controller coordinates to MIDI note numbers.
    pub fn coord_to_index(&self) -> std::collections::HashMap<(i32, i32), usize> {
        let mut map = std::collections::HashMap::new();
        for (i, node) in self.nodes().iter().enumerate() {
            map.insert((node.natural_coord.x, node.natural_coord.y), i);
        }
        map
    }
}

impl std::fmt::Debug for Scale {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("Scale")
            .field("len", &self.len())
            .field("root_idx", &self.root_idx())
            .field("base_freq", &self.base_freq())
            .finish()
    }
}

// ── The three levels: strip, pattern, EDO ────────────────────────────

/// Where a node sits in the scale: equave, period, degree in the period,
/// sharps (`alter` > 0) or flats, and in an EDO the steps above (`ups` > 0)
/// or below the spelled note.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct Address {
    pub equave: i32,
    pub period: i32,
    pub degree: i32,
    pub alter: i32,
    pub ups: i32,
    pub in_scale: bool,
}

impl From<ffi::scalatrix_address> for Address {
    fn from(a: ffi::scalatrix_address) -> Self {
        Self { equave: a.equave, period: a.period, degree: a.degree, alter: a.alter, ups: a.ups, in_scale: a.in_scale != 0 }
    }
}

impl From<Address> for ffi::scalatrix_address {
    fn from(a: Address) -> Self {
        Self { equave: a.equave, period: a.period, degree: a.degree, alter: a.alter, ups: a.ups, in_scale: a.in_scale as i32 }
    }
}

/// Log2 size of the equave, and the lattice generator as a fraction of
/// the period.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Tuning {
    pub equave: f64,
    pub generator: f64,
}

impl Tuning {
    fn raw(self) -> ffi::scalatrix_tuning {
        ffi::scalatrix_tuning { equave: self.equave, generator: self.generator }
    }
}

/// A pitch form and a band of the lattice: the notes are the nodes inside
/// the band, ordered by pitch.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Strip(ffi::scalatrix_strip);

impl Strip {
    pub fn contains(&self, v: Vec2i) -> bool {
        unsafe { ffi::scalatrix_strip_contains(self.0, v.into()) != 0 }
    }

    /// Log2 of the frequency ratio of a node.
    pub fn pitch(&self, v: Vec2i) -> f64 {
        unsafe { ffi::scalatrix_strip_pitch(self.0, v.into()) }
    }

    /// The two lattice vectors every step along the strip is made of.
    pub fn steps(&self) -> (Vec2i, Vec2i) {
        let mut first = ffi::scalatrix_vec2i { x: 0, y: 0 };
        let mut second = first;
        unsafe { ffi::scalatrix_strip_steps(self.0, &mut first, &mut second) };
        (first.into(), second.into())
    }

    /// `n` nodes around the origin in pitch order; the origin is at `root`.
    pub fn walk(&self, n: i32, root: i32) -> Vec<Vec2i> {
        let count = unsafe { ffi::scalatrix_strip_walk(self.0, n, root, std::ptr::null_mut(), 0) };
        let mut raw = vec![ffi::scalatrix_vec2i { x: 0, y: 0 }; count.max(0) as usize];
        let written = unsafe { ffi::scalatrix_strip_walk(self.0, n, root, raw.as_mut_ptr(), raw.len() as i32) };
        raw.truncate(written.max(0) as usize);
        raw.into_iter().map(Vec2i::from).collect()
    }

    pub fn scale(&self, base_freq: f64, n: i32, root: i32) -> Scale {
        let ptr = unsafe { ffi::scalatrix_strip_scale(self.0, base_freq, n, root) };
        assert!(!ptr.is_null(), "scalatrix_strip_scale returned null");
        Scale { ptr }
    }
}

/// A MOS pattern in integers: its two step counts per period, how often it
/// repeats per equave, the mode, and how the lattice refines it.
///
/// Lattice nodes are (generator, period) coordinates: `Vec2i::new(i, j)` is
/// `i` lattice generators plus `j` periods.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Pattern(ffi::scalatrix_pattern);

impl Pattern {
    /// `a` and `b` need not be coprime: their gcd goes into the periods.
    /// The lattice generator is (g + shift·P) / division, with g the scale
    /// generator and P the period.
    pub fn make(a: i32, b: i32, mode: i32, periods: i32, division: i32, shift: i32, large_is_a: bool) -> Self {
        Self(unsafe { ffi::scalatrix_pattern_make(a, b, mode, periods, division, shift, large_is_a as i32) })
    }

    /// The scale itself, on its own lattice, once per equave.
    pub fn new(a: i32, b: i32, mode: i32) -> Self {
        Self::make(a, b, mode, 1, 1, 0, true)
    }

    /// The MOS the generator `g` (fraction of the period) has at this depth
    /// of the Stern-Brocot tree.
    pub fn from_generator(g: f64, depth: i32, mode: i32, periods: i32) -> Self {
        Self(unsafe { ffi::scalatrix_pattern_from_generator(g, depth, mode, periods) })
    }

    pub fn from_mos(mos: &Mos) -> Self {
        Self(unsafe { ffi::scalatrix_pattern_from_mos(mos.ptr) })
    }

    pub fn a(&self) -> i32 { self.0.a }
    pub fn b(&self) -> i32 { self.0.b }
    pub fn periods(&self) -> i32 { self.0.periods }
    pub fn mode(&self) -> i32 { self.0.mode }
    pub fn division(&self) -> i32 { self.0.division }
    pub fn shift(&self) -> i32 { self.0.shift }
    pub fn large_is_a(&self) -> bool { self.0.large_is_a != 0 }
    pub fn notes_per_period(&self) -> i32 { self.0.a + self.0.b }
    pub fn notes_per_equave(&self) -> i32 { (self.0.a + self.0.b) * self.0.periods }
    /// The mode whose notes carry no accidental.
    pub fn neutral_mode(&self) -> i32 { unsafe { ffi::scalatrix_pattern_neutral_mode(self.0) } }

    pub fn scale_generator(&self) -> Vec2i { unsafe { ffi::scalatrix_pattern_scale_generator(self.0) }.into() }
    pub fn equave(&self) -> Vec2i { unsafe { ffi::scalatrix_pattern_equave(self.0) }.into() }
    pub fn large_step(&self) -> Vec2i { unsafe { ffi::scalatrix_pattern_large_step(self.0) }.into() }
    pub fn small_step(&self) -> Vec2i { unsafe { ffi::scalatrix_pattern_small_step(self.0) }.into() }
    /// Large step minus small step: one sharp.
    pub fn chroma(&self) -> Vec2i { unsafe { ffi::scalatrix_pattern_chroma(self.0) }.into() }

    /// Whether the node is one of the scale's own lattice. Only those have
    /// step coordinates and an address here.
    pub fn on_scale_lattice(&self, node: Vec2i) -> bool {
        unsafe { ffi::scalatrix_pattern_on_scale_lattice(self.0, node.into()) != 0 }
    }

    pub fn in_scale(&self, node: Vec2i) -> bool {
        unsafe { ffi::scalatrix_pattern_in_scale(self.0, node.into()) != 0 }
    }

    /// Step coordinates (a-steps, b-steps) from the root. `None` for a node
    /// between two of the scale's lattice rows.
    pub fn to_steps(&self, node: Vec2i) -> Option<Vec2i> {
        self.on_scale_lattice(node)
            .then(|| unsafe { ffi::scalatrix_pattern_to_steps(self.0, node.into()) }.into())
    }

    pub fn from_steps(&self, steps: Vec2i) -> Vec2i {
        unsafe { ffi::scalatrix_pattern_from_steps(self.0, steps.into()) }.into()
    }

    /// Scale generators and periods of a scale-lattice node.
    pub fn to_scale_lattice(&self, node: Vec2i) -> Option<Vec2i> {
        self.on_scale_lattice(node)
            .then(|| unsafe { ffi::scalatrix_pattern_to_scale_lattice(self.0, node.into()) }.into())
    }

    pub fn address(&self, node: Vec2i) -> Option<Address> {
        self.on_scale_lattice(node)
            .then(|| unsafe { ffi::scalatrix_pattern_address(self.0, node.into()) }.into())
    }

    /// Inverse of `address`, for `ups == 0`.
    pub fn node(&self, address: Address) -> Vec2i {
        unsafe { ffi::scalatrix_pattern_node(self.0, address.into()) }.into()
    }

    /// The band of the scale. With a division above 1 it also holds the
    /// lattice nodes between two scale generators.
    pub fn strip(&self, tuning: Tuning) -> Strip {
        Strip(unsafe { ffi::scalatrix_pattern_strip(self.0, tuning.raw()) })
    }

    /// A band of `classes` consecutive lattice generators per period, the
    /// lowest `below` generators under the root.
    pub fn strip_of(&self, tuning: Tuning, classes: i32, below: i32) -> Strip {
        Strip(unsafe { ffi::scalatrix_pattern_strip_of(self.0, tuning.raw(), classes, below) })
    }
}

/// Where an EDO step sits relative to the scale.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord)]
pub enum GroupKind {
    OnScale,
    InLarge,
    InSmall,
}

/// Steps with the same kind and the same offset above the scale note below
/// form one group; `size` is how many EDO steps per equave it has.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord)]
pub struct Group {
    pub kind: GroupKind,
    pub offset: i32,
    pub size: i32,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum EdoKind {
    /// L > s > 0
    Regular,
    /// L == s
    Equalized,
    /// s == 0
    Collapsed,
}

/// A MOS in an EDO: `n_large` steps of `large` and `n_small` steps of
/// `small` EDO steps make the `edo`.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct EdoMos(ffi::scalatrix_edo_mos);

impl EdoMos {
    /// `mode`: `None` takes the mode without accidentals. `None` comes back
    /// when the numbers do not make a MOS of this EDO.
    pub fn make(edo: i32, n_large: i32, n_small: i32, large: i32, small: i32, mode: Option<i32>) -> Option<Self> {
        // A negative mode means "the neutral one" in C; here that is None.
        if matches!(mode, Some(m) if m < 0) {
            return None;
        }
        let raw = unsafe { ffi::scalatrix_edo_mos_make(edo, n_large, n_small, large, small, mode.unwrap_or(-1)) };
        (raw.valid != 0).then_some(Self(raw))
    }

    pub fn edo(&self) -> i32 { self.0.N }
    pub fn n_large(&self) -> i32 { self.0.nL }
    pub fn n_small(&self) -> i32 { self.0.ns }
    pub fn large(&self) -> i32 { self.0.L }
    pub fn small(&self) -> i32 { self.0.s }
    pub fn kind(&self) -> EdoKind {
        match self.0.kind {
            ffi::SCALATRIX_EDO_EQUALIZED => EdoKind::Equalized,
            ffi::SCALATRIX_EDO_COLLAPSED => EdoKind::Collapsed,
            _ => EdoKind::Regular,
        }
    }
    /// Stern-Brocot depth of the scale in one period.
    pub fn depth(&self) -> i32 { self.0.depth }
    pub fn pattern(&self) -> Pattern { Pattern(self.0.pattern) }
    pub fn periods(&self) -> i32 { self.0.pattern.periods }
    pub fn division(&self) -> i32 { self.0.pattern.division }
    pub fn shift(&self) -> i32 { self.0.pattern.shift }
    /// The period in EDO steps.
    pub fn period_steps(&self) -> i32 { self.0.period_steps }
    /// The lattice generator in EDO steps.
    pub fn generator_steps(&self) -> i32 { self.0.generator_steps }
    /// The EDO the scale itself lives in.
    pub fn home_edo(&self) -> i32 { self.0.N / self.0.pattern.division }
    pub fn sharp_steps(&self) -> i32 { self.0.L - self.0.s }

    pub fn tuning(&self, equave: f64) -> Tuning {
        let t = unsafe { ffi::scalatrix_edo_mos_tuning(self.0, equave) };
        Tuning { equave: t.equave, generator: t.generator }
    }

    /// EDO steps above the root.
    pub fn pitch(&self, node: Vec2i) -> i32 { unsafe { ffi::scalatrix_edo_mos_pitch(self.0, node.into()) } }
    pub fn pitch_class(&self, node: Vec2i) -> i32 { unsafe { ffi::scalatrix_edo_mos_pitch_class(self.0, node.into()) } }
    /// The lattice vector of pitch 0.
    pub fn comma(&self) -> Vec2i { unsafe { ffi::scalatrix_edo_mos_comma(self.0) }.into() }
    /// The lattice vector of one EDO step with the fewest generators.
    pub fn up(&self) -> Vec2i { unsafe { ffi::scalatrix_edo_mos_up(self.0) }.into() }

    /// The spelling of a node with the fewest signs.
    pub fn address(&self, node: Vec2i) -> Address {
        unsafe { ffi::scalatrix_edo_mos_address(self.0, node.into()) }.into()
    }

    /// Every spelling as short as `address`.
    pub fn spellings(&self, node: Vec2i) -> Vec<Address> {
        let zero = ffi::scalatrix_address { equave: 0, period: 0, degree: 0, alter: 0, ups: 0, in_scale: 0 };
        let count = unsafe { ffi::scalatrix_edo_mos_spellings(self.0, node.into(), std::ptr::null_mut(), 0) };
        let mut raw = vec![zero; count.max(0) as usize];
        let written = unsafe { ffi::scalatrix_edo_mos_spellings(self.0, node.into(), raw.as_mut_ptr(), raw.len() as i32) };
        raw.truncate(written.max(0) as usize);
        raw.into_iter().map(Address::from).collect()
    }

    pub fn node(&self, address: Address) -> Vec2i {
        unsafe { ffi::scalatrix_edo_mos_node(self.0, address.into()) }.into()
    }

    /// "^C♯", "v3♭": arrows, the degree as a letter or a 1-based number,
    /// then the accidentals.
    pub fn label(&self, address: Address, letters: bool) -> String {
        let raw: ffi::scalatrix_address = address.into();
        let needed = unsafe { ffi::scalatrix_edo_mos_label(self.0, raw, letters as i32, std::ptr::null_mut(), 0) };
        let mut buffer = vec![0u8; needed.max(0) as usize + 1];
        unsafe {
            ffi::scalatrix_edo_mos_label(self.0, raw, letters as i32, buffer.as_mut_ptr().cast(), buffer.len() as i32);
        }
        buffer.truncate(needed.max(0) as usize);
        String::from_utf8_lossy(&buffer).into_owned()
    }

    pub fn group(&self, pitch_class: i32) -> Group {
        let g = unsafe { ffi::scalatrix_edo_mos_group(self.0, pitch_class) };
        let kind = match g.kind {
            ffi::SCALATRIX_GROUP_IN_LARGE => GroupKind::InLarge,
            ffi::SCALATRIX_GROUP_IN_SMALL => GroupKind::InSmall,
            _ => GroupKind::OnScale,
        };
        Group { kind, offset: g.offset, size: g.size }
    }

    /// The EDO steps of the scale notes in one equave, from the root.
    pub fn scale_pitches(&self) -> Vec<i32> {
        let count = unsafe { ffi::scalatrix_edo_mos_scale_pitches(self.0, std::ptr::null_mut(), 0) };
        let mut out = vec![0i32; count.max(0) as usize];
        let written = unsafe { ffi::scalatrix_edo_mos_scale_pitches(self.0, out.as_mut_ptr(), out.len() as i32) };
        out.truncate(written.max(0) as usize);
        out
    }

    /// The band that shows every EDO step once, `below` lattice generators
    /// of it under the root.
    pub fn full_strip(&self, below: i32, equave: f64) -> Strip {
        Strip(unsafe { ffi::scalatrix_edo_mos_full_strip(self.0, below, equave) })
    }
}

fn edo_rows(fill: impl Fn(*mut ffi::scalatrix_edo_mos, i32) -> i32) -> Vec<EdoMos> {
    let count = fill(std::ptr::null_mut(), 0).max(0) as usize;
    let mut raw: Vec<ffi::scalatrix_edo_mos> = Vec::with_capacity(count);
    let written = fill(raw.as_mut_ptr(), count as i32).max(0) as usize;
    // SAFETY: the call wrote min(written, count) rows.
    unsafe { raw.set_len(written.min(count)) };
    raw.into_iter().map(EdoMos).collect()
}

/// Every MOS in an EDO with at most `max_notes` notes per equave and a
/// Stern-Brocot depth of at most `max_depth` (the library's defaults are
/// 22 and 7), in the mode without accidentals.
pub fn mos_in_edo(edo: i32, max_notes: i32, max_depth: i32) -> Vec<EdoMos> {
    edo_rows(|out, capacity| unsafe { ffi::scalatrix_mos_in_edo(edo, max_notes, max_depth, out, capacity) })
}

/// Every EDO in `min_edo..=max_edo` that holds `n_large` large and
/// `n_small` small steps.
pub fn edos_for_mos(n_large: i32, n_small: i32, min_edo: i32, max_edo: i32, max_depth: i32) -> Vec<EdoMos> {
    edo_rows(|out, capacity| unsafe {
        ffi::scalatrix_edos_for_mos(n_large, n_small, min_edo, max_edo, max_depth, out, capacity)
    })
}

#[cfg(test)]
mod levels_tests {
    use super::*;

    #[test]
    fn diatonic_in_24_edo_lives_on_half_fifths() {
        let e = EdoMos::make(24, 5, 2, 4, 2, None).expect("5L2s 4:2 is 24EDO");
        assert_eq!((e.periods(), e.division(), e.shift(), e.home_edo(), e.generator_steps()), (1, 2, 0, 12, 7));
        let labels: Vec<String> = (-3..=3).map(|i| e.label(e.address(Vec2i::new(i, 0)), true)).collect();
        assert_eq!(labels, ["vD", "F", "vA", "C", "vE", "G", "vB"]);
        let mut groups: Vec<Group> = (0..24).map(|pc| e.group(pc)).collect();
        groups.sort();
        groups.dedup();
        assert_eq!(
            groups.iter().map(|g| (g.kind, g.offset, g.size)).collect::<Vec<_>>(),
            [
                (GroupKind::OnScale, 0, 7),
                (GroupKind::InLarge, 1, 5),
                (GroupKind::InLarge, 2, 5),
                (GroupKind::InLarge, 3, 5),
                (GroupKind::InSmall, 1, 2),
            ]
        );
        assert_eq!(e.scale_pitches().len(), 7);
        // A node between two scale rows has no address in the pattern.
        assert!(e.pattern().address(Vec2i::new(1, 0)).is_none());
        assert!(e.pattern().address(Vec2i::new(2, 0)).is_some());
        assert_eq!(e.spellings(Vec2i::new(1, 0)).first().copied(), Some(e.address(Vec2i::new(1, 0))));
    }

    #[test]
    fn numbers_that_make_no_mos() {
        assert!(EdoMos::make(17, 5, 2, 3, 2, None).is_none());
        assert!(EdoMos::make(12, 5, 2, 2, 1, Some(7)).is_none());
        assert!(EdoMos::make(12, 5, 2, 2, 1, Some(-1)).is_none());
        assert!(EdoMos::make(12, 5, 2, 2, 1, Some(6)).is_some());
    }

    #[test]
    fn finder_lists() {
        let in_12 = mos_in_edo(12, 22, 7);
        assert!(in_12.iter().all(|e| e.edo() == 12));
        assert!(in_12.iter().any(|e| (e.n_large(), e.n_small(), e.large(), e.small()) == (5, 2, 2, 1)));
        // 4L4s is LsLsLsLs: the pattern Ls four times.
        let four = in_12.iter().find(|e| (e.n_large(), e.n_small()) == (4, 4)).expect("4L4s in 12EDO");
        assert_eq!((four.pattern().a(), four.pattern().b(), four.periods()), (1, 1, 4));
        let edos: Vec<(i32, i32, i32)> = edos_for_mos(5, 2, 5, 24, 7).iter().map(|e| (e.edo(), e.large(), e.small())).collect();
        assert_eq!(edos.first(), Some(&(5, 1, 0)));
        assert_eq!(edos.last(), Some(&(24, 4, 2)));
        assert_eq!(edos.len(), 12);
    }

    #[test]
    fn input_that_asks_for_too_much() {
        let p = Pattern::new(5, 2, 1);
        let strip = p.strip(Tuning { equave: 1.0, generator: 7.0 / 12.0 });
        // A root outside the notes is brought inside; no notes is no notes.
        assert_eq!(strip.walk(5, 4000), strip.walk(5, 4));
        assert_eq!(strip.walk(5, -2), strip.walk(5, 0));
        assert!(strip.walk(0, 0).is_empty());
        assert!(strip.walk(-1, 0).is_empty());
        assert_eq!(strip.scale(440.0, 5, 4000).len(), 5);
        assert_eq!(strip.scale(440.0, -3, 0).len(), 0);
        // A band of no width has no steps and no walk.
        let flat = p.strip(Tuning { equave: 0.0, generator: 7.0 / 12.0 });
        assert_eq!(flat.steps(), (Vec2i::new(0, 0), Vec2i::new(0, 0)));
        assert!(flat.walk(5, 0).is_empty());
        // Far down the tree, and numbers whose products leave an int.
        let deep = Pattern::from_generator(0.618033988749895, 60, 0, 1);
        assert!(deep.a() >= 1 && deep.b() >= 1 && deep.notes_per_period() <= 1 << 16);
        assert!(EdoMos::make(0, 65536, 1, 65536, 0, None).is_none());
        assert!(EdoMos::make(5, 5, 1 << 28, 1, 0, None).is_none());
        assert!(mos_in_edo(400000, 22, 7).is_empty());
    }

    #[test]
    fn pattern_and_strip() {
        let p = Pattern::make(4, 4, 0, 1, 1, 0, true);
        assert_eq!((p.a(), p.b(), p.periods(), p.notes_per_equave()), (1, 1, 4, 8));
        let strip = p.strip(Tuning { equave: 1.0, generator: 0.6 });
        let walk = strip.walk(17, 4);
        assert_eq!(walk.len(), 17);
        assert_eq!(walk[4], Vec2i::new(0, 0));
        assert!(walk.iter().all(|&v| strip.contains(v)));
        assert!(walk.windows(2).all(|w| strip.pitch(w[0]) < strip.pitch(w[1])));
        assert_eq!(strip.scale(440.0, 17, 4).len(), 17);
        let node = Vec2i::new(3, -1);
        let address = p.address(node).expect("division 1: every node has an address");
        assert_eq!(p.node(address), node);
        assert_eq!(p.from_steps(p.to_steps(node).unwrap()), node);
        let mos = Mos::from_params(5, 2, 1, 1.0, 7.0 / 12.0, 1);
        assert_eq!(Pattern::from_mos(&mos), Pattern::new(5, 2, 1));
    }
}
