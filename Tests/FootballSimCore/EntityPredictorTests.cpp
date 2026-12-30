#include "FootballSimCore/EntityPredictor.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>
#include <type_traits>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}

template <typename F>
void throws(F&& function, std::string_view message) {
    try {
        function();
        expect(false, message);
    } catch (const std::exception&) {
    }
}

DifficultyProfile makeProfile(double horizon) {
    DifficultyProfileDefinition definition{};
    definition.profileId = "test.prediction";
    definition.schemaVersion = 1U;
    definition.revision = 1U;
    definition.level = DifficultyLevel::Level3;
    definition.policy = {
        0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5,
        0.25, horizon, 4U, 0U, 0U
    };
    return DifficultyProfile::create(definition);
}

EntityBelief makeBelief() {
    return {42U, 2U, {10.0, 20.0}, {11.0, 21.0}, {2.0, -1.0}, 3.0, 0.8, false};
}

void profileCapsRequestedHorizon() {
    const auto profile = makeProfile(0.5);
    const EntityPredictor predictor(profile);
    const auto result = predictor.predict(makeBelief(), 2.0);
    near(result.horizonSeconds, 0.5, "profile caps requested prediction horizon");
    near(result.beliefAgeSeconds, 0.0, "legacy prediction overload reports observation-time age");
    near(result.position.x, 12.0, "prediction uses belief position and velocity");
    near(result.position.y, 20.5, "prediction preserves both velocity axes");
    near(result.sourceConfidence, 0.8, "source confidence is not inflated");
    expect(result.entityId == 42U && result.teamId == 2U, "entity identity is preserved");
    expect(!result.sourceCurrentlyObserved, "unobserved belief remains marked unobserved");
}

void callerMayRequestShorterHorizon() {
    const auto profile = makeProfile(1.0);
    const EntityPredictor predictor(profile);
    const auto result = predictor.predict(makeBelief(), 0.1);
    near(result.horizonSeconds, 0.1, "shorter caller horizon is respected");
    near(result.position.x, 11.2, "shorter horizon limits displacement");
}

void zeroHorizonDoesNotMoveEntity() {
    const auto profile = makeProfile(0.0);
    const EntityPredictor predictor(profile);
    const auto result = predictor.predict(makeBelief(), 3.0);
    near(result.horizonSeconds, 0.0, "zero profile horizon disables extrapolation");
    near(result.position.x, 11.0, "zero horizon retains current belief position");
    near(result.position.y, 21.0, "zero horizon retains current belief position on y");
}

void timeAwarePredictionExposesBeliefAgeWithoutInflatingConfidence() {
    const auto profile = makeProfile(0.5);
    const EntityPredictor predictor(profile);
    const auto result = predictor.predict(makeBelief(), 3.25, 0.5);
    near(result.beliefAgeSeconds, 0.25, "time-aware prediction reports belief age");
    near(result.sourceConfidence, 0.8, "time-aware prediction preserves source confidence");
    near(result.position.x, 12.0, "future estimate remains bounded by profile horizon");
    expect(!result.sourceCurrentlyObserved, "stale belief is not relabelled as currently observed");
}

void invalidInputsAreRejected() {
    const auto profile = makeProfile(0.5);
    const EntityPredictor predictor(profile);
    throws([&] { (void)predictor.predict(makeBelief(), -0.1); },
           "negative requested horizon is rejected");
    throws([&] {
        (void)predictor.predict(makeBelief(), std::numeric_limits<double>::infinity());
    }, "infinite requested horizon is rejected");
    auto belief = makeBelief();
    throws([&] { (void)predictor.predict(belief, 2.99, 0.1); },
           "prediction time before last observation is rejected");
    throws([&] { (void)predictor.predict(belief, std::numeric_limits<double>::infinity(), 0.1); },
           "non-finite current time is rejected");
    belief.confidence = 1.1;
    throws([&] { (void)predictor.predict(belief, 0.1); },
           "out-of-range belief confidence is rejected");
    belief = makeBelief();
    belief.estimatedVelocity.x = std::numeric_limits<double>::quiet_NaN();
    throws([&] { (void)predictor.predict(belief, 0.1); },
           "non-finite belief velocity is rejected");
    belief = makeBelief();
    belief.estimatedPosition.x = std::numeric_limits<double>::max();
    belief.estimatedVelocity.x = std::numeric_limits<double>::max();
    throws([&] { (void)predictor.predict(belief, 0.5); },
           "non-finite predicted position is rejected");
}
}  // namespace

int main() {
    static_assert(!std::is_default_constructible_v<EntityPredictor>);
    profileCapsRequestedHorizon();
    callerMayRequestShorterHorizon();
    timeAwarePredictionExposesBeliefAgeWithoutInflatingConfidence();
    zeroHorizonDoesNotMoveEntity();
    invalidInputsAreRejected();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "FootballSimCore entity predictor tests passed\n";
    return 0;
}
