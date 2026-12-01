#include <pybind11/pybind11.h>
#include <pybind11/stl.h>  // For std::vector, std::pair
#include <scalatrix.hpp>

namespace py = pybind11;
using namespace scalatrix;

PYBIND11_MODULE(scalatrix, m) {
    py::class_<Vector2d>(m, "Vector2d")
        .def(py::init<double, double>())
        .def_readwrite("x", &Vector2d::x)
        .def_readwrite("y", &Vector2d::y)
        .def("__add__", [](Vector2d a, const Vector2d& b) { return a + b; })
        .def("__sub__", [](Vector2d a, const Vector2d& b) { return a - b; })
        .def("__mul__", [](Vector2d a, double s) { return a * s; })
        .def("__rmul__", [](double s, const Vector2d& a) { return s * a; })
        .def("__repr__", [](const Vector2d &v) {
            return "(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ")";
        });
        

    py::class_<Vector2i>(m, "Vector2i")
        .def(py::init<int, int>())
        .def_readwrite("x", &Vector2i::x)
        .def_readwrite("y", &Vector2i::y)
        .def("__eq__", [](const Vector2i& a, const Vector2i& b) { return a == b; })
        .def("__add__", [](Vector2i a, const Vector2i& b) { return a + b; })
        .def("__sub__", [](Vector2i a, const Vector2i& b) { return a - b; })
        .def("__mul__", [](Vector2i a, int s) { return a * s; })
        .def("__rmul__", [](int s, const Vector2i& a) { return s * a; })
        .def("__repr__", [](const Vector2i &v) {
            return "(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ")";
        });

    py::class_<Node>(m, "Node")
        .def(py::init<>())
        .def_readwrite("natural_coord", &Node::natural_coord)
        .def_readwrite("tuning_coord", &Node::tuning_coord)
        .def_readwrite("pitch", &Node::pitch)
        .def_readwrite("isTempered", &Node::isTempered)
        .def_readwrite("temperedPitch", &Node::temperedPitch)
        .def("__repr__", [](const Node &n) {
            return "Node(natural_coord=(" + std::to_string(n.natural_coord.x)
             + ", " + std::to_string(n.natural_coord.y) +
                   "), tuning_coord=(" + std::to_string(n.tuning_coord.x) + ", " + std::to_string(n.tuning_coord.y) +
                   "), pitch=" + std::to_string(n.pitch) +
                   ", isTempered=" + std::to_string(n.isTempered);// +
                  //", temperedPitch=" + std::to_string(n.temperedPitch) + ")";
        });


    py::class_<IntegerAffineTransform>(m, "IntegerAffineTransform")
        .def(py::init<int, int, int, int, int, int>())
        .def_readwrite("a", &IntegerAffineTransform::a)
        .def_readwrite("b", &IntegerAffineTransform::b)
        .def_readwrite("c", &IntegerAffineTransform::c)
        .def_readwrite("d", &IntegerAffineTransform::d)
        .def_readwrite("tx", &IntegerAffineTransform::tx)
        .def_readwrite("ty", &IntegerAffineTransform::ty)
        .def("apply", &IntegerAffineTransform::apply)
        .def("applyAffine", &IntegerAffineTransform::applyAffine)
        .def("inverse", &IntegerAffineTransform::inverse)
        .def("__mul__", [](const IntegerAffineTransform &a, const Vector2i &b) {
            return a.apply(b);
        }, py::is_operator())
        .def("__repr__", [](const IntegerAffineTransform &t) {
            return "IntegerAffineTransform(a=" + std::to_string(t.a) + ", b=" + std::to_string(t.b) +
                   ", c=" + std::to_string(t.c) + ", d=" + std::to_string(t.d) +
                   ", tx=" + std::to_string(t.tx) + ", ty=" + std::to_string(t.ty) + ")";
        })
        .def_static("linearFromTwoDots", &IntegerAffineTransform::linearFromTwoDots);

    py::class_<AffineTransform>(m, "AffineTransform")
        .def(py::init<double, double, double, double, double, double>())
        .def_readwrite("a", &AffineTransform::a)
        .def_readwrite("b", &AffineTransform::b)
        .def_readwrite("c", &AffineTransform::c)
        .def_readwrite("d", &AffineTransform::d)
        .def_readwrite("tx", &AffineTransform::tx)
        .def_readwrite("ty", &AffineTransform::ty)
        .def("apply", &AffineTransform::apply)
        .def("inverse", &AffineTransform::inverse)
        .def("__mul__", [](const AffineTransform &a, const Vector2d &b) {
            return a.apply(b);
        }, py::is_operator())
        .def("applyToVector2i", [](const AffineTransform &a, const Vector2i &b) {
            return a * b;
        })
        .def("__repr__", [](const AffineTransform &t) {
            return "AffineTransform(a=" + std::to_string(t.a) + ", b=" + std::to_string(t.b) +
                   ", c=" + std::to_string(t.c) + ", d=" + std::to_string(t.d) +
                   ", tx=" + std::to_string(t.tx) + ", ty=" + std::to_string(t.ty) + ")";
        });

    py::class_<Scale>(m, "Scale")
        .def(py::init<double>())
        .def("fromAffine", &Scale::fromAffine)
        .def("recalcWithAffine", &Scale::recalcWithAffine)
        .def("retuneWithAffine", &Scale::retuneWithAffine)
        .def("getNodes", static_cast<std::vector<Node>& (Scale::*)()>(&Scale::getNodes), py::return_value_policy::reference)
        .def("getRootIdx", &Scale::getRootIdx)
        .def("temperToPitchSet", &Scale::temperToPitchSet)
        .def("print", &Scale::print);

    py::class_<MOS>(m, "MOS")
        .def(py::init<int, int, int, double, double>())
        .def_readwrite("L_vec", &MOS::L_vec)
        .def_readwrite("s_vec", &MOS::s_vec)
        .def_readwrite("chroma_vec", &MOS::chroma_vec)
        .def_readwrite("L_fr", &MOS::L_fr)
        .def_readwrite("s_fr", &MOS::s_fr)
        .def_readwrite("chroma_fr", &MOS::chroma_fr)
        .def_readwrite("a", &MOS::a)
        .def_readwrite("b", &MOS::b)
        .def_readwrite("n", &MOS::n)
        .def_readwrite("a0", &MOS::a0)
        .def_readwrite("b0", &MOS::b0)
        .def_readwrite("n0", &MOS::n0)
        .def_readwrite("nL", &MOS::nL)
        .def_readwrite("nS", &MOS::nS)
        .def_readwrite("mode", &MOS::mode)
        .def_readwrite("repetitions", &MOS::repetitions)
        .def_readwrite("depth", &MOS::depth)
        .def_readwrite("equave", &MOS::equave)
        .def_readwrite("period", &MOS::period)
        .def_readwrite("generator", &MOS::generator)
        .def_readwrite("structure_generator", &MOS::structure_generator)
        .def_readwrite("path", &MOS::path)
        .def_readwrite("impliedAffine", &MOS::impliedAffine)
        .def_readwrite("mosTransform", &MOS::mosTransform)
        .def_readwrite("v_gen", &MOS::v_gen)
        .def_readwrite("base_scale", &MOS::base_scale)
        .def_static("fromParams", &MOS::fromParams,
            py::arg("a"), py::arg("b"), py::arg("m"), py::arg("e"), py::arg("g"), py::arg("repetitions") = 1)
        .def_static("fromG", &MOS::fromG,
            py::arg("depth"), py::arg("m"), py::arg("g"), py::arg("e"), py::arg("repetitions") = 1)
        .def("adjustG", &MOS::adjustG)
        .def("adjustTuningG", &MOS::adjustTuningG)
        .def("adjustParams", &MOS::adjustParams)

        .def("pitchHeight", &MOS::pitchHeight)
        .def("coordToFreq", &MOS::coordToFreq)
        .def("angle", &MOS::angle)
        .def("angleStd", &MOS::angleStd)
        .def("calcImpliedAffine", &MOS::calcImpliedAffine)
        .def("gFromAngle", &MOS::gFromAngle)
        .def("nodeLabelDigit", &MOS::nodeLabelDigit)
        .def("nodeLabelLetter", &MOS::nodeLabelLetter)
        .def("nodeLabelLetterWithOctaveNumber", &MOS::nodeLabelLetterWithOctaveNumber)
        .def("retuneZeroPoint", &MOS::retuneZeroPoint)
        .def("retuneOnePoint", &MOS::retuneOnePoint)
        .def("retuneTwoPoints", &MOS::retuneTwoPoints)
        .def("retuneThreePoints", &MOS::retuneThreePoints)
        .def("generateScaleFromMOS", &MOS::generateScaleFromMOS)
        .def("generateMappedScale", &MOS::generateMappedScale)
        .def("retuneScaleWithMOS", &MOS::retuneScaleWithMOS)
        .def("mapFromMOS", &MOS::mapFromMOS)
        .def("toRootCoord", &MOS::toRootCoord)
        .def("fromRootCoord", &MOS::fromRootCoord)
        .def("nodeInScale", &MOS::nodeInScale)
        .def("nodeEquaveNr", &MOS::nodeEquaveNr)
        .def("nodeScaleDegree", &MOS::nodeScaleDegree)
        .def("nodeAccidental", &MOS::nodeAccidental)
        .def("mosCoordFromNotation", &MOS::mosCoordFromNotation);

    // pitchset.hpp

    py::class_<PitchSetPitch>(m, "PitchSetPitch")
        .def(py::init<>())
        .def_readwrite("label", &PitchSetPitch::label)
        .def_readwrite("log2fr", &PitchSetPitch::log2fr);
    
    py::class_<PitchSet>(m, "PitchSet")
        .def(py::init<>())
        .def_static("generateETPitchSet", &generateETPitchSet)
        .def_static("generateJIPitchSet", &generateJIPitchSet)
        .def_static("generateHarmonicSeriesPitchSet", &generateHarmonicSeriesPitchSet);
    
    py::class_<PseudoPrimeInt>(m, "PseudoPrimeInt")
        .def(py::init<>())
        .def_readwrite("label", &PseudoPrimeInt::label)
        .def_readwrite("number", &PseudoPrimeInt::number)
        .def_readwrite("log2fr", &PseudoPrimeInt::log2fr);
    
    py::class_<PrimeList>(m, "PrimeList")
        .def(py::init<>())
        .def_static("generateDefaultPrimeList", &generateDefaultPrimeList)
        .def_static("pseudoPrimeFromIndexNumber", &pseudoPrimeFromIndexNumber);



    m.def("affineFromThreeDots", &scalatrix::affineFromThreeDots);

    // Spectrum bindings
    py::class_<Partial>(m, "Partial")
        .def(py::init<>())
        .def(py::init([](double r, double a) { return Partial{r, a}; }))
        .def_readwrite("ratio", &Partial::ratio)
        .def_readwrite("amplitude", &Partial::amplitude);

    py::class_<Spectrum>(m, "Spectrum")
        .def(py::init<>())
        .def_readwrite("partials", &Spectrum::partials)
        .def_static("harmonic", &Spectrum::harmonic,
            py::arg("n_partials"), py::arg("decay") = 0.88)
        .def_static("oddHarmonic", &Spectrum::oddHarmonic,
            py::arg("max_harmonic"), py::arg("decay") = 0.88)
        .def_static("pseudoharmonic", &Spectrum::pseudoharmonic,
            py::arg("n_partials"), py::arg("decay") = 0.88,
            py::arg("prime_cents") = std::map<int, double>{{2, 1200.0}, {3, 1900.0}, {5, 2800.0}});

    // Consonance bindings
    py::class_<PLCurve>(m, "PLCurve")
        .def_readwrite("cents", &PLCurve::cents)
        .def_readwrite("pl", &PLCurve::pl);

    py::class_<ConsonanceCurve>(m, "ConsonanceCurve")
        .def_readwrite("cents", &ConsonanceCurve::cents)
        .def_readwrite("pl", &ConsonanceCurve::pl)
        .def_readwrite("hull", &ConsonanceCurve::hull)
        .def_readwrite("spiky", &ConsonanceCurve::spiky)
        .def_readwrite("consonance", &ConsonanceCurve::consonance)
        .def_readwrite("peak", &ConsonanceCurve::peak)
        .def_readwrite("logBaseline", &ConsonanceCurve::logBaseline);

    py::class_<IntervalConsonance>(m, "IntervalConsonance")
        .def_readwrite("name", &IntervalConsonance::name)
        .def_readwrite("cents", &IntervalConsonance::cents)
        .def_readwrite("consonance", &IntervalConsonance::consonance);

    py::class_<ConsonanceResult>(m, "ConsonanceResult")
        .def_readwrite("intervals", &ConsonanceResult::intervals)
        .def_readwrite("mean_consonance", &ConsonanceResult::mean_consonance)
        .def_readwrite("total_consonance", &ConsonanceResult::total_consonance);

    m.def("computePLCurve", &computePLCurve,
        py::arg("spectrum"), py::arg("f0"),
        py::arg("cents_min"), py::arg("cents_max"), py::arg("resolution") = 0.5);
    m.def("computeConsonanceCurve", &computeConsonanceCurve,
        py::arg("spectrum"), py::arg("f0"),
        py::arg("cents_min"), py::arg("cents_max"),
        py::arg("resolution") = 0.5, py::arg("logBaseline") = 0.5);
    m.def("analyzeScale", &analyzeScale,
        py::arg("spectrum"), py::arg("f0"), py::arg("intervals"),
        py::arg("max_cents") = 2000.0, py::arg("max_interval_cents") = 1950.0,
        py::arg("logBaseline") = 0.5);

    // pattern.hpp, edo.hpp: the three levels

    py::class_<Strip>(m, "Strip")
        .def(py::init<>())
        .def_readwrite("A", &Strip::A)
        .def("contains", &Strip::contains)
        .def("pitch", &Strip::pitch)
        .def("steps", &Strip::steps)
        .def("walk", &Strip::walk, py::arg("N"), py::arg("root"))
        .def("scale", &Strip::scale, py::arg("base_freq"), py::arg("N"), py::arg("root"));

    py::class_<Address>(m, "Address")
        .def(py::init<>())
        .def_readwrite("equave", &Address::equave)
        .def_readwrite("period", &Address::period)
        .def_readwrite("degree", &Address::degree)
        .def_readwrite("alter", &Address::alter)
        .def_readwrite("ups", &Address::ups)
        .def_readwrite("inScale", &Address::inScale)
        .def("__eq__", [](const Address& a, const Address& b) { return a == b; }, py::is_operator())
        .def("__repr__", [](const Address& a) {
            return "<Address equave=" + std::to_string(a.equave) + " period=" + std::to_string(a.period)
                + " degree=" + std::to_string(a.degree) + " alter=" + std::to_string(a.alter)
                + " ups=" + std::to_string(a.ups) + (a.inScale ? " inScale>" : ">");
        });

    py::class_<Tuning>(m, "Tuning")
        .def(py::init<>())
        .def(py::init([](double equave, double generator) { return Tuning{equave, generator}; }),
            py::arg("equave"), py::arg("generator"))
        .def_readwrite("equave", &Tuning::equave)
        .def_readwrite("generator", &Tuning::generator);

    py::class_<Pattern>(m, "Pattern")
        .def(py::init<>())
        .def_readonly("a", &Pattern::a)
        .def_readonly("b", &Pattern::b)
        .def_readonly("periods", &Pattern::periods)
        .def_readonly("mode", &Pattern::mode)
        .def_readonly("division", &Pattern::division)
        .def_readonly("shift", &Pattern::shift)
        .def_readonly("largeIsA", &Pattern::largeIsA)
        .def_readonly("ga", &Pattern::ga)
        .def_readonly("gb", &Pattern::gb)
        .def_static("make", &Pattern::make,
            py::arg("a"), py::arg("b"), py::arg("mode") = 0, py::arg("periods") = 1,
            py::arg("division") = 1, py::arg("shift") = 0, py::arg("largeIsA") = true)
        .def_static("fromGenerator", &Pattern::fromGenerator,
            py::arg("g"), py::arg("depth"), py::arg("mode") = 0, py::arg("periods") = 1)
        .def_static("fromMOS", &Pattern::fromMOS)
        .def("notesPerPeriod", &Pattern::notesPerPeriod)
        .def("notesPerEquave", &Pattern::notesPerEquave)
        .def("neutralMode", &Pattern::neutralMode)
        .def("generator", &Pattern::generator)
        .def("period", &Pattern::period)
        .def("equave", &Pattern::equave)
        .def("scaleGenerator", &Pattern::scaleGenerator)
        .def("largeStep", &Pattern::largeStep)
        .def("smallStep", &Pattern::smallStep)
        .def("chroma", &Pattern::chroma)
        .def("onScaleLattice", &Pattern::onScaleLattice)
        .def("inScale", &Pattern::inScale)
        .def("toSteps", &Pattern::toSteps)
        .def("fromSteps", &Pattern::fromSteps)
        .def("toScaleLattice", &Pattern::toScaleLattice)
        .def("address", &Pattern::address)
        .def("node", &Pattern::node)
        .def("strip", static_cast<Strip (Pattern::*)(const Tuning&) const>(&Pattern::strip), py::arg("tuning"))
        .def("strip", static_cast<Strip (Pattern::*)(const Tuning&, int, int) const>(&Pattern::strip),
            py::arg("tuning"), py::arg("classes"), py::arg("below"));

    py::class_<Group> group(m, "Group");
    py::enum_<Group::Kind>(group, "Kind")
        .value("OnScale", Group::OnScale)
        .value("InLarge", Group::InLarge)
        .value("InSmall", Group::InSmall);
    group
        .def(py::init<>())
        .def_readwrite("kind", &Group::kind)
        .def_readwrite("offset", &Group::offset)
        .def_readwrite("size", &Group::size)
        .def("__eq__", [](const Group& a, const Group& b) { return a == b; }, py::is_operator())
        .def("__lt__", [](const Group& a, const Group& b) { return a < b; }, py::is_operator())
        .def("__hash__", [](const Group& g) { return static_cast<int>(g.kind) * 4096 + g.offset; });

    py::class_<EdoMos> edoMos(m, "EdoMos");
    py::enum_<EdoMos::Kind>(edoMos, "Kind")
        .value("Regular", EdoMos::Regular)
        .value("Equalized", EdoMos::Equalized)
        .value("Collapsed", EdoMos::Collapsed);
    edoMos
        .def(py::init<>())
        .def_readonly("valid", &EdoMos::valid)
        .def_readonly("N", &EdoMos::N)
        .def_readonly("nL", &EdoMos::nL)
        .def_readonly("ns", &EdoMos::ns)
        .def_readonly("L", &EdoMos::L)
        .def_readonly("s", &EdoMos::s)
        .def_readonly("kind", &EdoMos::kind)
        .def_readonly("depth", &EdoMos::depth)
        .def_readonly("pattern", &EdoMos::pattern)
        .def_readonly("periodSteps", &EdoMos::periodSteps)
        .def_readonly("generatorSteps", &EdoMos::generatorSteps)
        .def_static("make", &EdoMos::make,
            py::arg("N"), py::arg("nL"), py::arg("ns"), py::arg("L"), py::arg("s"), py::arg("mode") = -1)
        .def("periods", &EdoMos::periods)
        .def("division", &EdoMos::division)
        .def("shift", &EdoMos::shift)
        .def("homeEdo", &EdoMos::homeEdo)
        .def("sharpSteps", &EdoMos::sharpSteps)
        .def("tuning", &EdoMos::tuning, py::arg("equave") = 1.0)
        .def("pitch", &EdoMos::pitch)
        .def("pitchClass", &EdoMos::pitchClass)
        .def("comma", &EdoMos::comma)
        .def("up", &EdoMos::up)
        .def("address", &EdoMos::address)
        .def("spellings", &EdoMos::spellings)
        .def("node", &EdoMos::node)
        .def("label", &EdoMos::label, py::arg("address"), py::arg("letters"))
        .def("group", &EdoMos::group)
        .def("scalePitches", &EdoMos::scalePitches)
        .def("fullStrip", &EdoMos::fullStrip, py::arg("below"), py::arg("equave") = 1.0);

    m.def("mosInEdo", &mosInEdo, py::arg("N"), py::arg("maxNotes") = 22, py::arg("maxDepth") = 7);
    m.def("edosForMos", &edosForMos,
        py::arg("nL"), py::arg("ns"), py::arg("minEdo") = 5, py::arg("maxEdo") = 53, py::arg("maxDepth") = 7);
}
