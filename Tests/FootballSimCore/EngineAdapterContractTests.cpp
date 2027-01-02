#include "FootballSimCore/EngineAdapterContract.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void near(double actual, double expected, double tolerance, const char* message) {
    expect(std::abs(actual - expected) <= tolerance, message);
}

void coordinateMappingRoundTripsPositionAndVelocity() {
    const PresentationCoordinateConfig config{100.0, {1000.0, -250.0, 30.0}};
    const Vec3 position{12.5, -7.25, 1.2};
    const Vec3 enginePosition = toEnginePosition(position, config);
    const Vec3 roundTripPosition = fromEnginePosition(enginePosition, config);
    near(roundTripPosition.x, position.x, 1e-12, "position X round-trips");
    near(roundTripPosition.y, position.y, 1e-12, "position Y round-trips");
    near(roundTripPosition.z, position.z, 1e-12, "position Z round-trips");

    const Vec3 velocity{4.0, -3.0, 0.5};
    const Vec3 roundTripVelocity = fromEngineVelocity(toEngineVelocity(velocity, config), config);
    near(roundTripVelocity.x, velocity.x, 1e-12, "velocity X round-trips");
    near(roundTripVelocity.y, velocity.y, 1e-12, "velocity Y round-trips");
    near(roundTripVelocity.z, velocity.z, 1e-12, "velocity Z round-trips");
    near(fromEngineHeadingRadians(toEngineHeadingRadians(-2.4)), -2.4, 1e-12,
         "identity-axis heading convention round-trips");
}

void approvedUnrealConventionUsesExactlyOneHundredCentimetersPerCoreMeter() {
    const Vec3 origin{-5250.0, -3400.0, 0.0};
    const auto config = makeUnrealPresentationCoordinateConfig(origin);
    near(config.engineUnitsPerCoreUnit, 100.0, 0.0,
         "approved Unreal adapter scale is exactly 100 centimetres per Core metre");

    const Vec3 mappedOrigin = toEnginePosition({0.0, 0.0, 0.0}, config);
    near(mappedOrigin.x, origin.x, 0.0, "Core origin maps to caller-supplied Unreal origin X");
    near(mappedOrigin.y, origin.y, 0.0, "Core origin maps to caller-supplied Unreal origin Y");
    near(mappedOrigin.z, origin.z, 0.0, "Core origin maps to caller-supplied Unreal origin Z");

    const Vec3 oneMetreX = toEnginePosition({1.0, 0.0, 0.0}, config);
    near(oneMetreX.x - origin.x, 100.0, 0.0,
         "one Core metre along +X maps to exactly 100 Unreal centimetres");
    const Vec3 oneMetreYVelocity = toEngineVelocity({0.0, 1.0, 0.0}, config);
    near(oneMetreYVelocity.y, 100.0, 0.0,
         "one Core metre per second along +Y maps to 100 Unreal centimetres per second");

    bool rejectedOrigin = false;
    try {
        (void)makeUnrealPresentationCoordinateConfig(
            {std::numeric_limits<double>::infinity(), 0.0, 0.0});
    } catch (const std::invalid_argument&) {
        rejectedOrigin = true;
    }
    expect(rejectedOrigin, "non-finite Unreal world origin is rejected by the convention factory");
}

void coordinateMappingRejectsInvalidInputs() {
    bool rejectedScale = false;
    try {
        (void)toEnginePosition({1.0, 2.0, 3.0}, {0.0, {}});
    } catch (const std::invalid_argument&) {
        rejectedScale = true;
    }
    expect(rejectedScale, "zero coordinate scale is rejected");

    bool rejectedPosition = false;
    try {
        (void)fromEnginePosition(
            {std::numeric_limits<double>::infinity(), 0.0, 0.0}, {100.0, {}});
    } catch (const std::invalid_argument&) {
        rejectedPosition = true;
    }
    expect(rejectedPosition, "non-finite engine position is rejected");

    bool rejectedNegativeScale = false;
    try {
        (void)toEngineVelocity({1.0, 0.0, 0.0}, {-100.0, {}});
    } catch (const std::invalid_argument&) {
        rejectedNegativeScale = true;
    }
    expect(rejectedNegativeScale, "negative coordinate scale is rejected");

    bool rejectedMappedOverflow = false;
    try {
        (void)toEnginePosition(
            {std::numeric_limits<double>::max(), 0.0, 0.0}, {2.0, {}});
    } catch (const std::invalid_argument&) {
        rejectedMappedOverflow = true;
    }
    expect(rejectedMappedOverflow, "finite Core coordinates that overflow after mapping are rejected");

    bool rejectedHeading = false;
    try {
        (void)toEngineHeadingRadians(std::numeric_limits<double>::quiet_NaN());
    } catch (const std::invalid_argument&) {
        rejectedHeading = true;
    }
    expect(rejectedHeading, "non-finite Core heading is rejected");
}

void coordinateMappingRejectsInverseAndVelocityOverflow() {
    const double largest = std::numeric_limits<double>::max();

    bool rejectedPositionAdd = false;
    try {
        (void)toEnginePosition({largest, 0.0, 0.0}, {1.0, {largest, 0.0, 0.0}});
    } catch (const std::invalid_argument&) {
        rejectedPositionAdd = true;
    }
    expect(rejectedPositionAdd,
           "finite position and origin whose addition overflows are rejected");

    bool rejectedPositionSubtract = false;
    try {
        (void)fromEnginePosition({largest, 0.0, 0.0}, {1.0, {-largest, 0.0, 0.0}});
    } catch (const std::invalid_argument&) {
        rejectedPositionSubtract = true;
    }
    expect(rejectedPositionSubtract,
           "finite engine position and origin whose subtraction overflows are rejected");

    bool rejectedVelocityScale = false;
    try {
        (void)toEngineVelocity({largest, 0.0, 0.0}, {2.0, {}});
    } catch (const std::invalid_argument&) {
        rejectedVelocityScale = true;
    }
    expect(rejectedVelocityScale,
           "finite Core velocity whose engine-unit scaling overflows is rejected");

    bool rejectedInverseVelocityScale = false;
    try {
        (void)fromEngineVelocity({largest, 0.0, 0.0}, {0.5, {}});
    } catch (const std::invalid_argument&) {
        rejectedInverseVelocityScale = true;
    }
    expect(rejectedInverseVelocityScale,
           "finite engine velocity whose inverse scaling overflows is rejected");
}

void commandEnvelopePreservesTickIdentityAndOwnership() {
    TickBoundPlayerCommand envelope{};
    envelope.commandId = 7U;
    envelope.targetTick = 12U;
    envelope.playerId = 42U;
    envelope.owner = CommandOwner::Human;
    envelope.command.playerId = 42U;
    expect(validateCommandEnvelope(envelope, 12U) == CommandEnvelopeStatus::Accepted,
           "well-formed human command is accepted for its target tick");

    envelope.owner = CommandOwner::ArtificialIntelligence;
    expect(validateCommandEnvelope(envelope, 12U) == CommandEnvelopeStatus::Accepted,
           "well-formed AI command is accepted for its target tick");

    envelope.targetTick = 13U;
    expect(validateCommandEnvelope(envelope, 12U) == CommandEnvelopeStatus::WrongTargetTick,
           "command for another tick is explicitly rejected");

    envelope.targetTick = 12U;
    envelope.command.playerId = 99U;
    expect(validateCommandEnvelope(envelope, 12U) == CommandEnvelopeStatus::PlayerIdentityMismatch,
           "payload and envelope player identities must agree");

    envelope.command.playerId = 42U;
    envelope.commandId = 0U;
    expect(validateCommandEnvelope(envelope, 12U) == CommandEnvelopeStatus::InvalidIdentity,
           "zero command identity is rejected");
}

void commandEnvelopeRejectsInvalidOwnerAndMissingTickIdentity() {
    TickBoundPlayerCommand envelope{};
    envelope.commandId = 1U;
    envelope.targetTick = 4U;
    envelope.playerId = 7U;
    envelope.command.playerId = 7U;
    envelope.owner = static_cast<CommandOwner>(255U);
    expect(validateCommandEnvelope(envelope, 4U) == CommandEnvelopeStatus::InvalidOwner,
           "unknown command owner enum values are rejected");

    envelope.owner = CommandOwner::Human;
    envelope.targetTick = 0U;
    expect(validateCommandEnvelope(envelope, 0U) == CommandEnvelopeStatus::InvalidIdentity,
           "zero target tick is rejected even when it matches expected tick");

    envelope.targetTick = 4U;
    envelope.playerId = 0U;
    expect(validateCommandEnvelope(envelope, 4U) == CommandEnvelopeStatus::InvalidIdentity,
           "zero envelope player identity is rejected");
}

void fixedStepPlanningPreservesTotalTimeAcrossJitteredRenderDeltas() {
    constexpr double fixedStep = 0.125;
    constexpr std::size_t maxSubsteps = 4U;
    constexpr double deltas[] = {0.0625, 0.1875, 0.25, 0.125};
    double backlog = 0.0;
    double totalElapsed = 0.0;
    std::size_t executedTicks = 0U;

    for (std::size_t cycle = 0U; cycle < 8U; ++cycle) {
        for (const double delta : deltas) {
            const auto plan = planFixedStepFrame(
                backlog, delta, fixedStep, maxSubsteps);
            backlog = plan.retainedBacklogSeconds;
            totalElapsed += delta;
            executedTicks += plan.substepsToExecute;
        }
    }

    expect(executedTicks == 40U,
           "jittered render deltas preserve exactly 40 fixed simulation ticks");
    near(totalElapsed, 5.0, 1e-12,
         "jitter sequence represents exactly five seconds of render time");
    near(static_cast<double>(executedTicks) * fixedStep + backlog,
         totalElapsed, 1e-12,
         "executed fixed time plus retained backlog equals elapsed render time");
    near(backlog, 0.0, 1e-12,
         "jittered sequence drains without silently dropping accumulated time");
}

void fixedStepPlanningHandlesNonBinaryDecimalStepRatios() {
    const auto exactDecimal = planFixedStepFrame(0.0, 0.3, 0.1, 3U);
    expect(exactDecimal.substepsToExecute == 3U,
           "decimal 0.3 seconds executes three 0.1-second fixed steps");
    near(exactDecimal.retainedBacklogSeconds, 0.0, 1e-15,
         "decimal fixed-step remainder is normalized to zero within floating tolerance");

    const auto justBelow = planFixedStepFrame(0.0, 0.299999999, 0.1, 3U);
    expect(justBelow.substepsToExecute == 2U,
           "a meaningful interval below three steps is not rounded up");
    near(justBelow.retainedBacklogSeconds, 0.099999999, 1e-12,
         "sub-step remainder remains available for the next frame");

    const auto bounded = planFixedStepFrame(0.0, 0.3, 0.1, 2U);
    expect(bounded.substepsToExecute == 2U,
           "maximum substep bound remains authoritative for decimal ratios");
    const auto drained = planFixedStepFrame(
        bounded.retainedBacklogSeconds, 0.0, 0.1, 2U);
    expect(drained.substepsToExecute == 1U,
           "retained decimal backlog drains on a later frame");
}

void fixedStepPlanningRetainsOverloadBacklogWithoutChangingStep() {
    const auto first = planFixedStepFrame(0.0, 0.050, 1.0 / 60.0, 2U);
    expect(first.substepsToExecute == 2U, "catch-up is bounded by the configured substep count");
    near(first.retainedBacklogSeconds, 0.050 - 2.0 / 60.0, 1e-12,
         "unprocessed frame time is retained rather than discarded");

    const auto second = planFixedStepFrame(first.retainedBacklogSeconds, 0.0, 1.0 / 60.0, 2U);
    expect(second.substepsToExecute == 1U, "subsequent frame drains retained backlog");
    near(second.retainedBacklogSeconds, 0.0, 1e-12,
         "retained backlog is consumed on a later frame");

    const auto jittered = planFixedStepFrame(0.0, 1.0 / 120.0, 1.0 / 60.0, 4U);
    expect(jittered.substepsToExecute == 0U, "sub-step render delta does not advance Core");
    near(jittered.retainedBacklogSeconds, 1.0 / 120.0, 1e-12,
         "sub-step render delta accumulates without altering fixed dt");
}

void fixedStepPlanningRejectsUnrepresentableBacklogUpdates() {
    bool rejectedLostRenderDelta = false;
    try {
        (void)planFixedStepFrame(1.0e16, 0.1, 0.1, 4U);
    } catch (const std::overflow_error&) {
        rejectedLostRenderDelta = true;
    }
    expect(rejectedLostRenderDelta,
           "positive render delta is not silently rounded away by a large backlog");

    bool rejectedUnrepresentableDrain = false;
    try {
        (void)planFixedStepFrame(1.0e16, 0.0, 0.1, 4U);
    } catch (const std::overflow_error&) {
        rejectedUnrepresentableDrain = true;
    }
    expect(rejectedUnrepresentableDrain,
           "fixed-step planning rejects a subtraction that cannot change retained double backlog");
}

void invalidFramePlanInputsAreRejected() {
    bool rejected = false;
    try {
        (void)planFixedStepFrame(0.0, 0.016, 0.0, 4U);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    expect(rejected, "zero fixed timestep is rejected");

    bool rejectedBacklogOverflow = false;
    try {
        (void)planFixedStepFrame(
            std::numeric_limits<double>::max(),
            std::numeric_limits<double>::max(), 1.0 / 60.0, 4U);
    } catch (const std::overflow_error&) {
        rejectedBacklogOverflow = true;
    }
    expect(rejectedBacklogOverflow, "accumulated render backlog overflow is rejected");
}

void coordinateRoundTripPreservesSignedAxesAcrossScalesAndOrigins() {
    const Vec3 positions[] = {
        {-120.5, 0.0, 3.25}, {0.0, -47.125, -1.0},
        {250000.0, -175000.0, 0.0}
    };
    const Vec3 origins[] = {
        {0.0, 0.0, 0.0}, {-5250.0, 3400.0, 125.0},
        {1.0e6, -1.0e6, 500.0}
    };
    const double scales[] = {100.0, 1.0, 0.01};
    for (const double scale : scales) {
        for (const auto& origin : origins) {
            const PresentationCoordinateConfig config{scale, origin};
            for (const auto& position : positions) {
                const auto restored = fromEnginePosition(
                    toEnginePosition(position, config), config);
                near(restored.x, position.x, 1e-8, "signed X round-trips");
                near(restored.y, position.y, 1e-8, "signed Y round-trips");
                near(restored.z, position.z, 1e-8, "signed Z round-trips");
            }
        }
    }
}

}  // namespace

int main() {
    coordinateMappingRoundTripsPositionAndVelocity();
    coordinateRoundTripPreservesSignedAxesAcrossScalesAndOrigins();
    approvedUnrealConventionUsesExactlyOneHundredCentimetersPerCoreMeter();
    coordinateMappingRejectsInvalidInputs();
    coordinateMappingRejectsInverseAndVelocityOverflow();
    commandEnvelopePreservesTickIdentityAndOwnership();
    commandEnvelopeRejectsInvalidOwnerAndMissingTickIdentity();
    fixedStepPlanningPreservesTotalTimeAcrossJitteredRenderDeltas();
    fixedStepPlanningHandlesNonBinaryDecimalStepRatios();
    fixedStepPlanningRejectsUnrepresentableBacklogUpdates();
    fixedStepPlanningRetainsOverloadBacklogWithoutChangingStep();
    invalidFramePlanInputsAreRejected();
    if (failures != 0) {
        std::cerr << failures << " engine adapter contract assertion(s) failed\n";
        return 1;
    }
    std::cout << "Engine adapter contract tests: all tests passed\n";
    return 0;
}
