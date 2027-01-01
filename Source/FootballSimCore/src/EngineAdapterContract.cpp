#include "FootballSimCore/EngineAdapterContract.h"

#include <cmath>
#include <limits>
#include <stdexcept>

namespace footballsim {
namespace {

void validateCoordinateConfig(const PresentationCoordinateConfig& config) {
    if (!std::isfinite(config.engineUnitsPerCoreUnit) ||
        config.engineUnitsPerCoreUnit <= 0.0 ||
        !config.engineOrigin.isFinite()) {
        throw std::invalid_argument("presentation coordinate mapping is invalid");
    }
}

void validateFinite(const Vec3& value, const char* message) {
    if (!value.isFinite()) throw std::invalid_argument(message);
}

}  // namespace

PresentationCoordinateConfig makeUnrealPresentationCoordinateConfig(
    const Vec3& engineOrigin) {
    if (!engineOrigin.isFinite()) {
        throw std::invalid_argument("Unreal world origin must be finite");
    }
    return {kUnrealCentimetersPerCoreMeter, engineOrigin};
}

Vec3 toEnginePosition(
    const Vec3& corePosition,
    const PresentationCoordinateConfig& config) {
    validateCoordinateConfig(config);
    validateFinite(corePosition, "Core position must be finite");
    const Vec3 result{
        config.engineOrigin.x + corePosition.x * config.engineUnitsPerCoreUnit,
        config.engineOrigin.y + corePosition.y * config.engineUnitsPerCoreUnit,
        config.engineOrigin.z + corePosition.z * config.engineUnitsPerCoreUnit
    };
    validateFinite(result, "mapped engine position overflowed");
    return result;
}

Vec3 fromEnginePosition(
    const Vec3& enginePosition,
    const PresentationCoordinateConfig& config) {
    validateCoordinateConfig(config);
    validateFinite(enginePosition, "engine position must be finite");
    const Vec3 result{
        (enginePosition.x - config.engineOrigin.x) / config.engineUnitsPerCoreUnit,
        (enginePosition.y - config.engineOrigin.y) / config.engineUnitsPerCoreUnit,
        (enginePosition.z - config.engineOrigin.z) / config.engineUnitsPerCoreUnit
    };
    validateFinite(result, "inverse-mapped Core position overflowed");
    return result;
}

Vec3 toEngineVelocity(
    const Vec3& coreVelocity,
    const PresentationCoordinateConfig& config) {
    validateCoordinateConfig(config);
    validateFinite(coreVelocity, "Core velocity must be finite");
    const Vec3 result{
        coreVelocity.x * config.engineUnitsPerCoreUnit,
        coreVelocity.y * config.engineUnitsPerCoreUnit,
        coreVelocity.z * config.engineUnitsPerCoreUnit
    };
    validateFinite(result, "mapped engine velocity overflowed");
    return result;
}

Vec3 fromEngineVelocity(
    const Vec3& engineVelocity,
    const PresentationCoordinateConfig& config) {
    validateCoordinateConfig(config);
    validateFinite(engineVelocity, "engine velocity must be finite");
    const Vec3 result{
        engineVelocity.x / config.engineUnitsPerCoreUnit,
        engineVelocity.y / config.engineUnitsPerCoreUnit,
        engineVelocity.z / config.engineUnitsPerCoreUnit
    };
    validateFinite(result, "inverse-mapped Core velocity overflowed");
    return result;
}

double toEngineHeadingRadians(const double coreHeadingRadians) {
    if (!std::isfinite(coreHeadingRadians)) {
        throw std::invalid_argument("Core heading must be finite");
    }
    return coreHeadingRadians;
}

double fromEngineHeadingRadians(const double engineHeadingRadians) {
    if (!std::isfinite(engineHeadingRadians)) {
        throw std::invalid_argument("engine heading must be finite");
    }
    return engineHeadingRadians;
}

CommandEnvelopeStatus validateCommandEnvelope(
    const TickBoundPlayerCommand& envelope,
    const std::uint64_t expectedTick) {
    if (envelope.commandId == 0U || envelope.playerId == 0U ||
        envelope.targetTick == 0U || envelope.command.playerId == 0U) {
        return CommandEnvelopeStatus::InvalidIdentity;
    }
    if (envelope.command.playerId != envelope.playerId) {
        return CommandEnvelopeStatus::PlayerIdentityMismatch;
    }
    if (envelope.targetTick != expectedTick) {
        return CommandEnvelopeStatus::WrongTargetTick;
    }
    if (envelope.owner != CommandOwner::Human &&
        envelope.owner != CommandOwner::ArtificialIntelligence) {
        return CommandEnvelopeStatus::InvalidOwner;
    }
    return CommandEnvelopeStatus::Accepted;
}

FixedStepFramePlan planFixedStepFrame(
    const double accumulatedSeconds,
    const double renderDeltaSeconds,
    const double fixedStepSeconds,
    const std::size_t maxSubsteps) {
    if (!std::isfinite(accumulatedSeconds) || accumulatedSeconds < 0.0 ||
        !std::isfinite(renderDeltaSeconds) || renderDeltaSeconds < 0.0 ||
        !std::isfinite(fixedStepSeconds) || fixedStepSeconds <= 0.0 ||
        maxSubsteps == 0U) {
        throw std::invalid_argument("fixed-step frame planning input is invalid");
    }
    double backlog = accumulatedSeconds + renderDeltaSeconds;
    if (!std::isfinite(backlog)) {
        throw std::overflow_error("fixed-step frame backlog overflowed");
    }
    if (renderDeltaSeconds > 0.0 && backlog == accumulatedSeconds) {
        // A positive render delta can disappear when the retained backlog is
        // too large for double to represent that increment.
        throw std::overflow_error("render delta is below the backlog's representable precision");
    }

    FixedStepFramePlan plan{};
    // Repeated binary floating-point subtraction can leave a remainder a few
    // ULPs below the next fixed step (for example 0.3 / 0.1), delaying a tick.
    // Use extended intermediate precision where available and a tolerance
    // bounded to a few ULPs of the fixed step, never of the accumulated backlog.
    long double remaining = static_cast<long double>(backlog);
    const long double fixedStep = static_cast<long double>(fixedStepSeconds);
    const long double stepTolerance =
        4.0L * static_cast<long double>(std::numeric_limits<double>::epsilon()) *
        fixedStep;
    while (remaining + stepTolerance >= fixedStep &&
           plan.substepsToExecute < maxSubsteps) {
        const long double nextRemaining = remaining - fixedStep;
        if (remaining >= fixedStep &&
            static_cast<double>(nextRemaining) == static_cast<double>(remaining)) {
            // The presentation contract retains backlog as double. If a
            // fixed-step subtraction cannot change that stored value, claiming
            // a substep would replay the same backlog on the next frame.
            throw std::overflow_error("fixed-step frame backlog cannot represent a fixed-step subtraction");
        }
        remaining = nextRemaining;
        if (remaining < 0.0L) {
            if (remaining >= -stepTolerance) {
                remaining = 0.0L;
            } else {
                throw std::overflow_error("fixed-step frame remainder became negative");
            }
        }
        ++plan.substepsToExecute;
    }
    plan.retainedBacklogSeconds = static_cast<double>(remaining);
    return plan;
}

}  // namespace footballsim
