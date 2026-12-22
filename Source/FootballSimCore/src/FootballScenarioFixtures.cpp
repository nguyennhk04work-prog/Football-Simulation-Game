#include "FootballSimCore/FootballScenarioFixtures.h"

namespace footballsim::validation {
namespace {

ScenarioPlayerState player(
    std::uint64_t id,
    Vec3 a,
    Vec3 b,
    double radius,
    Vec3 velocity,
    Vec3 acceleration,
    double inverseMass
) {
    return {id, {a, b, radius}, velocity, acceleration, inverseMass};
}

ScenarioFixture base(
    const char* id,
    const char* description,
    ScenarioKind kind,
    std::uint64_t seed,
    double duration
) {
    ScenarioFixture fixture;
    fixture.fixtureId = id;
    fixture.description = description;
    fixture.scenario = kind;
    fixture.provenance = FixtureProvenance::Synthetic;
    fixture.calibration = CalibrationStatus::NotGameplayCalibrated;
    fixture.deterministicSeed = seed;
    fixture.durationSeconds = duration;
    fixture.ball = {{0.0, 0.0, 0.0}, 0.1};
    fixture.ballInverseMass = 1.0;
    return fixture;
}

}  // namespace

std::vector<ScenarioFixture> makeCoreFootballScenarioFixtures() {
    std::vector<ScenarioFixture> fixtures;
    fixtures.reserve(5);

    auto approach = base(
        "synthetic.ball-player.approach.001",
        "Player accelerates toward a stationary ball along the contact normal",
        ScenarioKind::AcceleratingPlayerApproachesStationaryBall, 101U, 1.0);
    approach.players.push_back(player(
        7U, {0.8, -0.2, 0.0}, {0.8, 0.2, 0.0}, 0.2,
        {-0.5, 0.0, 0.0}, {-0.25, 0.0, 0.0}, 1.0));
    fixtures.push_back(approach);

    auto movingBall = base(
        "synthetic.ball-player.moving-ball.001",
        "Moving ball meets a player whose target capsule accelerates",
        ScenarioKind::MovingBallMeetsAcceleratingPlayer, 102U, 1.5);
    movingBall.ball.center = {-0.8, 0.0, 0.0};
    movingBall.ballVelocity = {0.7, 0.0, 0.0};
    movingBall.players.push_back(player(
        11U, {0.8, -0.25, 0.0}, {0.8, 0.25, 0.0}, 0.2,
        {-0.1, 0.0, 0.0}, {-0.2, 0.0, 0.0}, 1.0));
    fixtures.push_back(movingBall);

    auto oblique = base(
        "synthetic.ball-player.oblique.001",
        "Oblique ball path approaches a capsule with lateral offset",
        ScenarioKind::ObliqueImpact, 103U, 1.0);
    oblique.ball.center = {-0.7, 0.25, 0.0};
    oblique.ballVelocity = {0.8, -0.2, 0.0};
    oblique.players.push_back(player(
        13U, {0.5, -0.25, 0.0}, {0.5, 0.25, 0.0}, 0.2,
        {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, 1.0));
    fixtures.push_back(oblique);

    auto multi = base(
        "synthetic.ball-player.multi-contact.001",
        "Two distinct player capsules approach the ball in a shared contact window",
        ScenarioKind::MultiPlayerContact, 104U, 0.75);
    multi.players.push_back(player(
        21U, {-0.45, -0.2, 0.0}, {-0.45, 0.2, 0.0}, 0.2,
        {0.3, 0.0, 0.0}, {0.1, 0.0, 0.0}, 1.0));
    multi.players.push_back(player(
        22U, {0.45, -0.2, 0.0}, {0.45, 0.2, 0.0}, 0.2,
        {-0.3, 0.0, 0.0}, {-0.1, 0.0, 0.0}, 1.0));
    fixtures.push_back(multi);

    auto transition = base(
        "synthetic.ball-player.support-reimpact.001",
        "Initially touching pair separates before acceleration may cause reimpact",
        ScenarioKind::SupportSeparationReimpact, 105U, 1.5);
    transition.players.push_back(player(
        31U, {0.3, -0.2, 0.0}, {0.3, 0.2, 0.0}, 0.2,
        {0.2, 0.0, 0.0}, {-0.4, 0.0, 0.0}, 1.0));
    fixtures.push_back(transition);

    return fixtures;
}

}  // namespace footballsim::validation
