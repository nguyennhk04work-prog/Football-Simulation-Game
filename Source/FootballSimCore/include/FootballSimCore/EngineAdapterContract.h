#pragma once

#include "FootballSimCore/MatchRuntime.h"

#include <cstddef>
#include <cstdint>

namespace footballsim {

// Explicit identity-axis mapping: Core X/Y are the pitch plane, Core +Z is up.
// The caller must provide the engine's units-per-Core-unit and world origin.
// No engine headers or engine-owned state cross this boundary.
inline constexpr double kUnrealCentimetersPerCoreMeter = 100.0;

struct PresentationCoordinateConfig {
    double engineUnitsPerCoreUnit{};
    Vec3 engineOrigin{};
};

// Creates the approved Pitch's Legends Core-metre to Unreal-centimetre mapping.
// The world origin remains caller-supplied; no pitch dimensions are hardcoded.
[[nodiscard]] PresentationCoordinateConfig makeUnrealPresentationCoordinateConfig(
    const Vec3& engineOrigin
);

[[nodiscard]] Vec3 toEnginePosition(
    const Vec3& corePosition,
    const PresentationCoordinateConfig& config
);

[[nodiscard]] Vec3 fromEnginePosition(
    const Vec3& enginePosition,
    const PresentationCoordinateConfig& config
);

[[nodiscard]] Vec3 toEngineVelocity(
    const Vec3& coreVelocity,
    const PresentationCoordinateConfig& config
);

[[nodiscard]] Vec3 fromEngineVelocity(
    const Vec3& engineVelocity,
    const PresentationCoordinateConfig& config
);

// Core heading is atan2(+Y, +X) in radians. Identity XY axis mapping preserves
// its sign; an engine adapter must convert radians/degrees at its own API edge.
[[nodiscard]] double toEngineHeadingRadians(double coreHeadingRadians);
[[nodiscard]] double fromEngineHeadingRadians(double engineHeadingRadians);

enum class CommandOwner : std::uint8_t {
    Human = 0U,
    ArtificialIntelligence = 1U
};

// Transport envelope only. MatchRuntime continues to consume MatchPlayerCommand;
// the host adapter is responsible for queueing this envelope for targetTick.
struct TickBoundPlayerCommand {
    std::uint64_t commandId{};
    std::uint64_t targetTick{};
    std::uint64_t playerId{};
    CommandOwner owner{CommandOwner::Human};
    MatchPlayerCommand command{};
};

enum class CommandEnvelopeStatus : std::uint8_t {
    Accepted,
    InvalidIdentity,
    PlayerIdentityMismatch,
    WrongTargetTick,
    InvalidOwner
};

[[nodiscard]] CommandEnvelopeStatus validateCommandEnvelope(
    const TickBoundPlayerCommand& envelope,
    std::uint64_t expectedTick
);

struct FixedStepFramePlan {
    std::size_t substepsToExecute{};
    double retainedBacklogSeconds{};
};

// Pure planning helper for a variable-rate presentation host. It predicts the
// same bounded fixed-step schedule used by MatchRuntime without advancing state,
// changing fixedStepSeconds, or discarding overload backlog.
[[nodiscard]] FixedStepFramePlan planFixedStepFrame(
    double accumulatedSeconds,
    double renderDeltaSeconds,
    double fixedStepSeconds,
    std::size_t maxSubsteps
);

}  // namespace footballsim
