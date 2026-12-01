#include <scalatrix.hpp>
using namespace scalatrix;

#if defined(EMSCRIPTEN) || defined(__EMSCRIPTEN__)   // Emscripten 7.0.0 defines only the second
#include <emscripten/bind.h>

EMSCRIPTEN_BINDINGS(scalatrix) {
    emscripten::class_<IntegerAffineTransform>("IntegerAffineTransform")
        .constructor<int, int, int, int, int, int>()  // Full constructor with tx, ty
        .property("a", &IntegerAffineTransform::a)
        .property("b", &IntegerAffineTransform::b)
        .property("c", &IntegerAffineTransform::c)
        .property("d", &IntegerAffineTransform::d)
        .property("tx", &IntegerAffineTransform::tx)
        .property("ty", &IntegerAffineTransform::ty)
        .function("apply", &IntegerAffineTransform::apply)
        .function("applyAffine", &IntegerAffineTransform::applyAffine)
        .function("inverse", &IntegerAffineTransform::inverse)
        .class_function("linearFromTwoDots", &IntegerAffineTransform::linearFromTwoDots);

    emscripten::class_<AffineTransform>("AffineTransform")
        .constructor<double, double, double, double, double, double>()  // Full constructor with tx, ty
        .property("a", &AffineTransform::a)
        .property("b", &AffineTransform::b)
        .property("c", &AffineTransform::c)
        .property("d", &AffineTransform::d)
        .property("tx", &AffineTransform::tx)
        .property("ty", &AffineTransform::ty)
        .function("apply", &AffineTransform::apply)
        .function("applyAffine", &AffineTransform::applyAffine)
        .function("inverse", &AffineTransform::inverse);

    emscripten::class_<Scale>("Scale")
        .constructor<double, int>()
        .class_function("fromAffine", &Scale::fromAffine)
        .function("recalcWithAffine", &Scale::recalcWithAffine)
        .function("retuneWithAffine", &Scale::retuneWithAffine)
        .function("getNodes", static_cast<std::vector<Node>& (Scale::*)()>(&Scale::getNodes))
        .function("print", &Scale::print);
    
    //emscripten::register_vector<bool>("mosPath");
    
    emscripten::class_<MOS>("MOS")
        .class_function("fromG", &MOS::fromG)
        .class_function("fromParams", &MOS::fromParams)
        .function("adjustG", &MOS::adjustG)
        .function("adjustTuningG", &MOS::adjustTuningG)
        .function("adjustParams", &MOS::adjustParams)

        .function("coordToFreq", &MOS::coordToFreq)
        .function("angle", &MOS::angle)
        .function("angleStd", &MOS::angleStd)
        .function("gFromAngle", &MOS::gFromAngle)
        .function("nodeLabelDigit", &MOS::nodeLabelDigit)
        .function("nodeLabelLetter", &MOS::nodeLabelLetter)
        .function("nodeLabelLetterWithOctaveNumber", &MOS::nodeLabelLetterWithOctaveNumber)
        .function("retuneZeroPoint", &MOS::retuneZeroPoint)
        .function("retuneOnePoint", &MOS::retuneOnePoint)
        .function("retuneTwoPoints", &MOS::retuneTwoPoints)
        .function("retuneThreePoints", &MOS::retuneThreePoints)
        .function("generateScaleFromMOS", &MOS::generateScaleFromMOS)
        .function("generateMappedScale", &MOS::generateMappedScale)
        .function("retuneScaleWithMOS", &MOS::retuneScaleWithMOS)
        .function("nodeInScale", &MOS::nodeInScale)
        .function("nodeEquaveNr", &MOS::nodeEquaveNr)
        .function("nodeScaleDegree", &MOS::nodeScaleDegree)
        .function("nodeAccidental", &MOS::nodeAccidental)
        .function("mosCoordFromNotation", &MOS::mosCoordFromNotation)
        .function("mapFromMOS", &MOS::mapFromMOS)
        .function("toRootCoord", &MOS::toRootCoord)
        .function("fromRootCoord", &MOS::fromRootCoord)
        .property("L_vec", &MOS::L_vec)
        .property("s_vec", &MOS::s_vec)
        .property("chroma_vec", &MOS::chroma_vec)
        .property("L_fr", &MOS::L_fr)
        .property("s_fr", &MOS::s_fr)
        .property("chroma_fr", &MOS::chroma_fr)
        .property("structure_L_vec", &MOS::structure_L_vec)
        .property("structure_s_vec", &MOS::structure_s_vec)
        .property("structure_chroma_vec", &MOS::structure_chroma_vec)
        .property("a", &MOS::a)
        .property("b", &MOS::b)
        .property("n", &MOS::n)
        .property("a0", &MOS::a0)
        .property("b0", &MOS::b0)
        .property("n0", &MOS::n0)
        .property("mode", &MOS::mode)
        .property("repetitions", &MOS::repetitions)
        .property("depth", &MOS::depth)
        .property("equave", &MOS::equave)
        .property("period", &MOS::period)
        .property("generator", &MOS::generator)
        .property("structure_generator", &MOS::structure_generator)
        //.property("path", &MOS::path)
        .property("impliedAffine", &MOS::impliedAffine)
        .property("structureImpliedAffine", &MOS::structureImpliedAffine)
        .property("mosTransform", &MOS::mosTransform)
        .property("v_gen", &MOS::v_gen)
        .property("base_scale", &MOS::base_scale)
    ;

    //emscripten::value_object<PitchSetPitch>("PitchSetPitch")
    //    .field("label", &PitchSetPitch::label)
    //    .field("log2fr", &PitchSetPitch::log2fr);
    //
    //emscripten::register_vector<PitchSetPitch>("PitchSet");
    //emscripten::function("generateETPitchSet", &scalatrix::generateETPitchSet);
    //emscripten::function("generateJIPitchSet", &scalatrix::generateJIPitchSet);
    //emscripten::function("generateHarmonicSeriesPitchSet", &scalatrix::generateHarmonicSeriesPitchSet);
    //
    //emscripten::value_object<PseudoPrimeInt>("PseudoPrimeInt")
    //    .field("label", &PseudoPrimeInt::label)
    //    .field("number", &PseudoPrimeInt::number)
    //    .field("log2fr", &PseudoPrimeInt::log2fr);
    //emscripten::function("pseudoPrimeFromIndexNumber", &scalatrix::pseudoPrimeFromIndexNumber);
    //
    //emscripten::register_vector<PseudoPrimeInt>("PrimeList");
    //emscripten::function("generateDefaultPrimeList", &scalatrix::generateDefaultPrimeList);

    emscripten::value_object<Vector2d>("Vector2d")
        .field("x", &Vector2d::x)
        .field("y", &Vector2d::y);

    emscripten::value_object<Vector2i>("Vector2i")
        .field("x", &Vector2i::x)
        .field("y", &Vector2i::y);

    emscripten::value_object<Node>("Node")
        .field("natural_coord", &Node::natural_coord)
        .field("tuning_coord", &Node::tuning_coord)
        .field("pitch", &Node::pitch);

    emscripten::register_vector<Node>("VectorNode");

    emscripten::function("affineFromThreeDots", &scalatrix::affineFromThreeDots);


    emscripten::value_object<PseudoPrimeInt>("PseudoPrimeInt")
        .field("label", &PseudoPrimeInt::label)
        .field("number", &PseudoPrimeInt::number)
        .field("log2fr", &PseudoPrimeInt::log2fr);
    emscripten::function("pseudoPrimeFromIndexNumber", &scalatrix::pseudoPrimeFromIndexNumber);
    emscripten::register_vector<PseudoPrimeInt>("PrimeList");
    emscripten::function("generateDefaultPrimeList", &scalatrix::generateDefaultPrimeList);

    emscripten::value_object<PitchSetPitch>("PitchSetPitch")
        .field("label", &PitchSetPitch::label)
        .field("log2fr", &PitchSetPitch::log2fr);
    emscripten::register_vector<PitchSetPitch>("PitchSet");
    emscripten::function("generateHarmonicSeriesPitchSet", &scalatrix::generateHarmonicSeriesPitchSet);
    emscripten::function("generateETPitchSet", &scalatrix::generateETPitchSet);
    emscripten::function("generateJIPitchSet", &scalatrix::generateJIPitchSet);

    // pattern.hpp, edo.hpp: the three levels. embind has no default
    // arguments, and a missing argument would arrive as 0. So a function
    // with defaults is bound once per number of arguments, and any other
    // number throws.

    emscripten::register_vector<Vector2i>("VectorVector2i");
    emscripten::register_vector<int>("VectorInt");

    emscripten::value_object<Address>("Address")
        .field("equave", &Address::equave)
        .field("period", &Address::period)
        .field("degree", &Address::degree)
        .field("alter", &Address::alter)
        .field("ups", &Address::ups)
        .field("inScale", &Address::inScale);
    emscripten::register_vector<Address>("VectorAddress");

    emscripten::value_object<Tuning>("Tuning")
        .field("equave", &Tuning::equave)
        .field("generator", &Tuning::generator);

    emscripten::class_<Strip>("Strip")
        .constructor<>()
        .property("A", &Strip::A)
        .function("contains", &Strip::contains)
        .function("pitch", &Strip::pitch)
        // The two step vectors, as a vector of two.
        .function("steps", emscripten::optional_override([](const Strip& s) {
            const auto steps = s.steps();
            return std::vector<Vector2i>{steps.first, steps.second};
        }))
        .function("walk", &Strip::walk)
        .function("scale", &Strip::scale);

    emscripten::class_<Pattern>("Pattern")
        .constructor<>()
        .class_function("make", emscripten::optional_override([](int a, int b) { return Pattern::make(a, b); }))
        .class_function("make", emscripten::optional_override([](int a, int b, int mode) { return Pattern::make(a, b, mode); }))
        .class_function("make", emscripten::optional_override([](int a, int b, int mode, int periods) {
            return Pattern::make(a, b, mode, periods);
        }))
        .class_function("make", &Pattern::make)
        .class_function("fromGenerator", emscripten::optional_override([](double g, int depth) {
            return Pattern::fromGenerator(g, depth);
        }))
        .class_function("fromGenerator", emscripten::optional_override([](double g, int depth, int mode) {
            return Pattern::fromGenerator(g, depth, mode);
        }))
        .class_function("fromGenerator", &Pattern::fromGenerator)
        .class_function("fromMOS", &Pattern::fromMOS)
        .property("a", &Pattern::a)
        .property("b", &Pattern::b)
        .property("periods", &Pattern::periods)
        .property("mode", &Pattern::mode)
        .property("division", &Pattern::division)
        .property("shift", &Pattern::shift)
        .property("largeIsA", &Pattern::largeIsA)
        .property("ga", &Pattern::ga)
        .property("gb", &Pattern::gb)
        .function("notesPerPeriod", &Pattern::notesPerPeriod)
        .function("notesPerEquave", &Pattern::notesPerEquave)
        .function("neutralMode", &Pattern::neutralMode)
        .function("generator", &Pattern::generator)
        .function("period", &Pattern::period)
        .function("equave", &Pattern::equave)
        .function("scaleGenerator", &Pattern::scaleGenerator)
        .function("largeStep", &Pattern::largeStep)
        .function("smallStep", &Pattern::smallStep)
        .function("chroma", &Pattern::chroma)
        .function("onScaleLattice", &Pattern::onScaleLattice)
        .function("inScale", &Pattern::inScale)
        .function("toSteps", &Pattern::toSteps)
        .function("fromSteps", &Pattern::fromSteps)
        .function("toScaleLattice", &Pattern::toScaleLattice)
        .function("address", &Pattern::address)
        .function("node", &Pattern::node)
        .function("strip", emscripten::select_overload<Strip(const Tuning&) const>(&Pattern::strip))
        .function("stripOf", emscripten::select_overload<Strip(const Tuning&, int, int) const>(&Pattern::strip));

    emscripten::enum_<Group::Kind>("GroupKind")
        .value("OnScale", Group::OnScale)
        .value("InLarge", Group::InLarge)
        .value("InSmall", Group::InSmall);
    emscripten::value_object<Group>("Group")
        .field("kind", &Group::kind)
        .field("offset", &Group::offset)
        .field("size", &Group::size);

    emscripten::enum_<EdoMos::Kind>("EdoMosKind")
        .value("Regular", EdoMos::Regular)
        .value("Equalized", EdoMos::Equalized)
        .value("Collapsed", EdoMos::Collapsed);
    emscripten::class_<EdoMos>("EdoMos")
        .constructor<>()
        .class_function("make", emscripten::optional_override([](int N, int nL, int ns, int L, int s) {
            return EdoMos::make(N, nL, ns, L, s);
        }))
        .class_function("make", &EdoMos::make)
        .property("valid", &EdoMos::valid)
        .property("N", &EdoMos::N)
        .property("nL", &EdoMos::nL)
        .property("ns", &EdoMos::ns)
        .property("L", &EdoMos::L)
        .property("s", &EdoMos::s)
        .property("kind", &EdoMos::kind)
        .property("depth", &EdoMos::depth)
        .property("pattern", &EdoMos::pattern)
        .property("periodSteps", &EdoMos::periodSteps)
        .property("generatorSteps", &EdoMos::generatorSteps)
        .function("periods", &EdoMos::periods)
        .function("division", &EdoMos::division)
        .function("shift", &EdoMos::shift)
        .function("homeEdo", &EdoMos::homeEdo)
        .function("sharpSteps", &EdoMos::sharpSteps)
        .function("tuning", emscripten::optional_override([](const EdoMos& e) { return e.tuning(); }))
        .function("tuning", &EdoMos::tuning)
        .function("pitch", &EdoMos::pitch)
        .function("pitchClass", &EdoMos::pitchClass)
        .function("comma", &EdoMos::comma)
        .function("up", &EdoMos::up)
        .function("address", &EdoMos::address)
        .function("spellings", &EdoMos::spellings)
        .function("node", &EdoMos::node)
        .function("label", &EdoMos::label)
        .function("group", &EdoMos::group)
        .function("scalePitches", &EdoMos::scalePitches)
        .function("fullStrip", emscripten::optional_override([](const EdoMos& e, int below) { return e.fullStrip(below); }))
        .function("fullStrip", &EdoMos::fullStrip);
    emscripten::register_vector<EdoMos>("VectorEdoMos");

    emscripten::function("mosInEdo", emscripten::optional_override([](int N) { return mosInEdo(N); }));
    emscripten::function("mosInEdo", &scalatrix::mosInEdo);
    emscripten::function("edosForMos", emscripten::optional_override([](int nL, int ns) { return edosForMos(nL, ns); }));
    emscripten::function("edosForMos", emscripten::optional_override([](int nL, int ns, int minEdo, int maxEdo) {
        return edosForMos(nL, ns, minEdo, maxEdo);
    }));
    emscripten::function("edosForMos", &scalatrix::edosForMos);
}
#endif


int main() {
    return 0;
}