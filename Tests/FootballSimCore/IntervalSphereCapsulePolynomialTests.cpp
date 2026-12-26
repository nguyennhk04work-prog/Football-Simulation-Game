#include "FootballSimCore/IntervalSphereCapsulePolynomial.h"

#include <iostream>
#include <string_view>

using namespace footballsim::detail;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
IntervalVector3 point(long double x, long double y, long double z) {
    return {{x, x}, {y, y}, {z, z}};
}
IntervalAuthoritativeBodyState sphere() {
    return {{point(2.0L, 0.0L, 0.0L), point(-2.0L, 0.0L, 0.0L)},
            point(0.0L, 0.0L, 0.0L), {1.0L, 1.0L}, {0.25L, 0.25L}};
}
void testFeaturePolynomialConstruction() {
    const auto result = buildIntervalSphereCapsuleFeaturePolynomials(
        sphere(), point(0.0L, -1.0L, 0.0L), point(0.0L, 1.0L, 0.0L),
        point(0.0L, 0.0L, 0.0L), {0.25L, 0.25L}, {1.0L, 1.0L});
    expect(result.has_value(), "point-valued inputs construct all feature polynomials");
    if (!result) return;
    expect(result->segmentLengthSquared.contains(4.0L),
           "segment squared length is enclosed");
    expect(result->capA[0].contains(4.75L) && result->capA[1].contains(-8.0L) &&
           result->capA[2].contains(4.0L),
           "cap A polynomial matches analytic relative trajectory");
    expect(result->body[0].contains(15.0L) && result->body[1].contains(-32.0L) &&
           result->body[2].contains(16.0L),
           "body polynomial uses division-free feature clearance");
    expect(result->projection[0].contains(2.0L) &&
           result->projectionMinusSegmentLengthSquared[0].contains(-2.0L),
           "projection boundary polynomials encode cap/body feature regions");
    expect(result->capB[0].contains(3.75L) && result->capB[1].contains(-8.0L) &&
           result->capB[2].contains(4.0L),
           "cap B polynomial is built from the second endpoint");
}
void testIntervalInputsRemainEnclosures() {
    auto uncertainSphere = sphere();
    uncertainSphere.motion.position.x = {1.9L, 2.1L};
    const auto result = buildIntervalSphereCapsuleFeaturePolynomials(
        uncertainSphere, point(0.0L, -1.0L, 0.0L), point(0.0L, 1.0L, 0.0L),
        point(0.0L, 0.0L, 0.0L), {0.24L, 0.26L}, {0.9L, 1.1L});
    expect(result.has_value(), "non-point input enclosures remain supported");
    if (!result) return;
    expect(result->capA[0].contains(3.75L),
           "initial cap clearance contains the nominal exact value");
    expect(result->capA[1].isValid() && result->capA[2].isValid(),
           "uncertain velocity and duration propagate to valid coefficients");
}
}
int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testFeaturePolynomialConstruction();
    testIntervalInputsRemainEnclosures();
    if (failures != 0) return 1;
    std::cout << "All interval sphere-capsule polynomial tests passed\n";
    return 0;
}
