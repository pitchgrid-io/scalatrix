// TypeScript bindings for emscripten-generated code.  Automatically generated at compile time.
declare var RuntimeExports: {
    /**
     * @param {string|null=} returnType
     * @param {Array=} argTypes
     * @param {Array=} args
     * @param {Object=} opts
     */
    ccall: (ident: any, returnType?: (string | null) | undefined, argTypes?: any[] | undefined, args?: any[] | undefined, opts?: Object | undefined) => any;
    /**
     * @param {string=} returnType
     * @param {Array=} argTypes
     * @param {Object=} opts
     */
    cwrap: (ident: any, returnType?: string | undefined, argTypes?: any[] | undefined, opts?: Object | undefined) => any;
};
interface WasmModule {
  _main(_0: number, _1: number): number;
}

type EmbindString = ArrayBuffer|Uint8Array|Uint8ClampedArray|Int8Array|string;
export interface ClassHandle {
  isAliasOf(other: ClassHandle): boolean;
  delete(): void;
  deleteLater(): this;
  isDeleted(): boolean;
  // @ts-ignore - If targeting lower than ESNext, this symbol might not exist.
  [Symbol.dispose](): void;
  clone(): this;
}
export interface IntegerAffineTransform extends ClassHandle {
  a: number;
  b: number;
  c: number;
  d: number;
  tx: number;
  ty: number;
  applyAffine(_0: IntegerAffineTransform): IntegerAffineTransform;
  inverse(): IntegerAffineTransform;
  apply(_0: Vector2i): Vector2i;
}

export interface AffineTransform extends ClassHandle {
  a: number;
  b: number;
  c: number;
  d: number;
  tx: number;
  ty: number;
  applyAffine(_0: AffineTransform): AffineTransform;
  inverse(): AffineTransform;
  apply(_0: Vector2d): Vector2d;
}

export interface Scale extends ClassHandle {
  recalcWithAffine(_0: AffineTransform, _1: number, _2: number): void;
  retuneWithAffine(_0: AffineTransform): void;
  print(_0: number, _1: number): void;
  getNodes(): VectorNode;
}

export interface MOS extends ClassHandle {
  L_fr: number;
  s_fr: number;
  chroma_fr: number;
  a: number;
  b: number;
  n: number;
  a0: number;
  b0: number;
  n0: number;
  mode: number;
  repetitions: number;
  depth: number;
  equave: number;
  period: number;
  generator: number;
  structure_generator: number;
  impliedAffine: AffineTransform;
  structureImpliedAffine: AffineTransform;
  mosTransform: IntegerAffineTransform;
  base_scale: Scale;
  L_vec: Vector2i;
  s_vec: Vector2i;
  chroma_vec: Vector2i;
  structure_L_vec: Vector2i;
  structure_s_vec: Vector2i;
  structure_chroma_vec: Vector2i;
  v_gen: Vector2i;
  adjustG(_0: number, _1: number, _2: number, _3: number, _4: number): void;
  adjustTuningG(_0: number, _1: number, _2: number, _3: number, _4: number): void;
  adjustParams(_0: number, _1: number, _2: number, _3: number, _4: number, _5: number): void;
  coordToFreq(_0: number, _1: number, _2: number): number;
  angle(): number;
  angleStd(): number;
  gFromAngle(_0: number): number;
  retuneZeroPoint(): void;
  generateScaleFromMOS(_0: number, _1: number, _2: number): Scale;
  generateMappedScale(_0: number, _1: number, _2: number, _3: number, _4: number): Scale;
  retuneScaleWithMOS(_0: Scale, _1: number): void;
  nodeLabelDigit(_0: Vector2i): string;
  nodeLabelLetter(_0: Vector2i): string;
  nodeLabelLetterWithOctaveNumber(_0: Vector2i, _1: number): string;
  retuneOnePoint(_0: Vector2i, _1: number): void;
  retuneTwoPoints(_0: Vector2i, _1: Vector2i, _2: number): void;
  retuneThreePoints(_0: Vector2i, _1: Vector2i, _2: Vector2i, _3: number): void;
  nodeInScale(_0: Vector2i): boolean;
  nodeEquaveNr(_0: Vector2i): number;
  nodeScaleDegree(_0: Vector2i): number;
  nodeAccidental(_0: Vector2i): number;
  mosCoordFromNotation(_0: number, _1: number, _2: number): Vector2i;
  mapFromMOS(_0: MOS, _1: Vector2i): Vector2i;
  toRootCoord(_0: Vector2i): Vector2i;
  fromRootCoord(_0: Vector2i): Vector2i;
}

export type Vector2d = {
  x: number,
  y: number
};

export type Vector2i = {
  x: number,
  y: number
};

export type Node = {
  natural_coord: Vector2i,
  tuning_coord: Vector2d,
  pitch: number
};

export interface VectorNode extends ClassHandle, Iterable<Node> {
  push_back(_0: Node): void;
  resize(_0: number, _1: Node): void;
  size(): number;
  get(_0: number): Node | undefined;
  set(_0: number, _1: Node): boolean;
}

export type PseudoPrimeInt = {
  label: EmbindString,
  number: number,
  log2fr: number
};

export interface PrimeList extends ClassHandle, Iterable<PseudoPrimeInt> {
  push_back(_0: PseudoPrimeInt): void;
  resize(_0: number, _1: PseudoPrimeInt): void;
  size(): number;
  get(_0: number): PseudoPrimeInt | undefined;
  set(_0: number, _1: PseudoPrimeInt): boolean;
}

export type PitchSetPitch = {
  label: EmbindString,
  log2fr: number
};

export interface PitchSet extends ClassHandle, Iterable<PitchSetPitch> {
  push_back(_0: PitchSetPitch): void;
  resize(_0: number, _1: PitchSetPitch): void;
  size(): number;
  get(_0: number): PitchSetPitch | undefined;
  set(_0: number, _1: PitchSetPitch): boolean;
}

export interface VectorVector2i extends ClassHandle, Iterable<Vector2i> {
  push_back(_0: Vector2i): void;
  resize(_0: number, _1: Vector2i): void;
  size(): number;
  get(_0: number): Vector2i | undefined;
  set(_0: number, _1: Vector2i): boolean;
}

export interface VectorInt extends ClassHandle, Iterable<number> {
  push_back(_0: number): void;
  resize(_0: number, _1: number): void;
  size(): number;
  get(_0: number): number | undefined;
  set(_0: number, _1: number): boolean;
}

export type Address = {
  equave: number,
  period: number,
  degree: number,
  alter: number,
  ups: number,
  inScale: boolean
};

export interface VectorAddress extends ClassHandle, Iterable<Address> {
  push_back(_0: Address): void;
  resize(_0: number, _1: Address): void;
  size(): number;
  get(_0: number): Address | undefined;
  set(_0: number, _1: Address): boolean;
}

export type Tuning = {
  equave: number,
  generator: number
};

export interface Strip extends ClassHandle {
  A: AffineTransform;
  contains(_0: Vector2i): boolean;
  pitch(_0: Vector2i): number;
  steps(): VectorVector2i;
  walk(_0: number, _1: number): VectorVector2i;
  scale(_0: number, _1: number, _2: number): Scale;
}

export interface Pattern extends ClassHandle {
  a: number;
  b: number;
  periods: number;
  mode: number;
  division: number;
  shift: number;
  largeIsA: boolean;
  ga: number;
  gb: number;
  notesPerPeriod(): number;
  notesPerEquave(): number;
  neutralMode(): number;
  generator(): Vector2i;
  period(): Vector2i;
  equave(): Vector2i;
  scaleGenerator(): Vector2i;
  largeStep(): Vector2i;
  smallStep(): Vector2i;
  chroma(): Vector2i;
  onScaleLattice(_0: Vector2i): boolean;
  inScale(_0: Vector2i): boolean;
  toSteps(_0: Vector2i): Vector2i;
  fromSteps(_0: Vector2i): Vector2i;
  toScaleLattice(_0: Vector2i): Vector2i;
  address(_0: Vector2i): Address;
  node(_0: Address): Vector2i;
  strip(_0: Tuning): Strip;
  stripOf(_0: Tuning, _1: number, _2: number): Strip;
}

export interface GroupKindValue<T extends number> {
  value: T;
}
export type GroupKind = GroupKindValue<0>|GroupKindValue<1>|GroupKindValue<2>;

export type Group = {
  kind: GroupKind,
  offset: number,
  size: number
};

export interface EdoMosKindValue<T extends number> {
  value: T;
}
export type EdoMosKind = EdoMosKindValue<0>|EdoMosKindValue<1>|EdoMosKindValue<2>;

export interface EdoMos extends ClassHandle {
  valid: boolean;
  N: number;
  nL: number;
  ns: number;
  L: number;
  s: number;
  kind: EdoMosKind;
  depth: number;
  pattern: Pattern;
  periodSteps: number;
  generatorSteps: number;
  periods(): number;
  division(): number;
  shift(): number;
  homeEdo(): number;
  sharpSteps(): number;
  tuning(): Tuning;
  tuning(_0: number): Tuning;
  pitch(_0: Vector2i): number;
  pitchClass(_0: Vector2i): number;
  comma(): Vector2i;
  up(): Vector2i;
  address(_0: Vector2i): Address;
  spellings(_0: Vector2i): VectorAddress;
  node(_0: Address): Vector2i;
  label(_0: Address, _1: boolean): string;
  group(_0: number): Group;
  scalePitches(): VectorInt;
  fullStrip(_0: number): Strip;
  fullStrip(_0: number, _1: number): Strip;
}

export interface VectorEdoMos extends ClassHandle, Iterable<EdoMos> {
  push_back(_0: EdoMos): void;
  resize(_0: number, _1: EdoMos): void;
  size(): number;
  get(_0: number): EdoMos | undefined;
  set(_0: number, _1: EdoMos): boolean;
}

interface EmbindModule {
  IntegerAffineTransform: {
    new(_0: number, _1: number, _2: number, _3: number, _4: number, _5: number): IntegerAffineTransform;
    linearFromTwoDots(_0: Vector2i, _1: Vector2i, _2: Vector2i, _3: Vector2i): IntegerAffineTransform;
  };
  AffineTransform: {
    new(_0: number, _1: number, _2: number, _3: number, _4: number, _5: number): AffineTransform;
  };
  Scale: {
    new(_0: number, _1: number): Scale;
    fromAffine(_0: AffineTransform, _1: number, _2: number, _3: number): Scale;
  };
  MOS: {
    fromG(_0: number, _1: number, _2: number, _3: number, _4: number): MOS;
    fromParams(_0: number, _1: number, _2: number, _3: number, _4: number, _5: number): MOS;
  };
  VectorNode: {
    new(): VectorNode;
  };
  affineFromThreeDots(_0: Vector2d, _1: Vector2d, _2: Vector2d, _3: Vector2d, _4: Vector2d, _5: Vector2d): AffineTransform;
  pseudoPrimeFromIndexNumber(_0: number): PseudoPrimeInt;
  PrimeList: {
    new(): PrimeList;
  };
  generateDefaultPrimeList(_0: number): PrimeList;
  PitchSet: {
    new(): PitchSet;
  };
  generateHarmonicSeriesPitchSet(_0: PrimeList, _1: number, _2: number, _3: number): PitchSet;
  generateETPitchSet(_0: number, _1: number, _2: number, _3: number): PitchSet;
  generateJIPitchSet(_0: PrimeList, _1: number, _2: number, _3: number): PitchSet;
  VectorVector2i: {
    new(): VectorVector2i;
  };
  VectorInt: {
    new(): VectorInt;
  };
  VectorAddress: {
    new(): VectorAddress;
  };
  Strip: {
    new(): Strip;
  };
  Pattern: {
    new(): Pattern;
    make(_0: number, _1: number): Pattern;
    make(_0: number, _1: number, _2: number): Pattern;
    make(_0: number, _1: number, _2: number, _3: number): Pattern;
    make(_0: number, _1: number, _2: number, _3: number, _4: number, _5: number, _6: boolean): Pattern;
    fromGenerator(_0: number, _1: number): Pattern;
    fromGenerator(_0: number, _1: number, _2: number): Pattern;
    fromGenerator(_0: number, _1: number, _2: number, _3: number): Pattern;
    fromMOS(_0: MOS): Pattern;
  };
  GroupKind: {OnScale: GroupKindValue<0>, InLarge: GroupKindValue<1>, InSmall: GroupKindValue<2>};
  EdoMosKind: {Regular: EdoMosKindValue<0>, Equalized: EdoMosKindValue<1>, Collapsed: EdoMosKindValue<2>};
  EdoMos: {
    new(): EdoMos;
    make(_0: number, _1: number, _2: number, _3: number, _4: number): EdoMos;
    make(_0: number, _1: number, _2: number, _3: number, _4: number, _5: number): EdoMos;
  };
  VectorEdoMos: {
    new(): VectorEdoMos;
  };
  mosInEdo(_0: number): VectorEdoMos;
  mosInEdo(_0: number, _1: number, _2: number): VectorEdoMos;
  edosForMos(_0: number, _1: number): VectorEdoMos;
  edosForMos(_0: number, _1: number, _2: number, _3: number): VectorEdoMos;
  edosForMos(_0: number, _1: number, _2: number, _3: number, _4: number): VectorEdoMos;
}

export type MainModule = WasmModule & typeof RuntimeExports & EmbindModule;
export default function MainModuleFactory (options?: unknown): Promise<MainModule>;
